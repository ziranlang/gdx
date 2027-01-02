#ifndef GDX_NETWORK_SOCKET_H
#define GDX_NETWORK_SOCKET_H
#include "file_streams.h"

/* Sockets on the program's own TCP stack. No host connects that stack to a network, so
 * a program reaches the servers it opened itself. One thread runs everything: a call
 * that would wait for another part of the program ends as a timeout. */
#define SOCKET_NAME "com.badlogic.gdx.net.NetJavaSocketImpl"
#define SERVER_NAME "com.badlogic.gdx.net.NetJavaServerSocketImpl"

enum { NET_PART = 1200, NET_TURNS = 60 };

static void net_fail(const char *text, const char *kind, const char *reason) {
  file_fail("GdxRuntimeException", zxv_string(text),
            zxv_record("name", zxv_string(kind), "message", zxv_string(reason), "cause",
                       zxv_null()));
}

static zx_value tcp_import(const char *name) {
  if (!strcmp(name, "receive")) {
    return zxv_import("ziran/tcpip/tcpip", "receive");
  }
  return zxv_import("ziran/tcpip/tcpip", "poll");
}

/* The stack counts its own milliseconds, from the time that passed since the last turn.
 */
static void net_turn(int wait) {
  zx_value held = u_get(zxv_import("./services.c", "services"), "tcp");
  double now = zxv_now(), gone = now - u_num(held, "at");
  u_number(held, "at", now);
  gone = gone < wait ? wait : gone > 60000 ? 60000 : floor(gone);
  zxv_call1(tcp_import("poll"), zxv_number(gone));
}

static void net_start(void) {
  zx_value services = zxv_import("./services.c", "services");
  if (u_is_object(u_get(services, "tcp"))) {
    return;
  }
  zxv_call2(zxv_import("ziran/tcpip/tcpip", "start"), zxv_string("10.0.0.1"),
            zxv_string("fd00::1"));
  u_set(services, "tcp", zxv_record("at", zxv_number(zxv_now()), "open", zxv_array()));
}

static int net_digit(int unit) {
  return unit <= '9' ? unit - '0' : (unit | 32) - 'a' + 10;
}

/* Take what has arrived for one connection. */
static void link_pull(zx_value link) {
  zx_value queue = u_get(link, "queue");
  while (!zxv_truth(u_get(link, "ended"))) {
    zx_value hex = zxv_call1(tcp_import("receive"), u_get(link, "id"));
    int size = zxv_length(hex);
    if (u_is(hex, "error")) {
      u_set(link, "ended", zxv_boolean(1));
    }
    if (u_is(hex, "error") || !size) {
      return;
    }
    for (int i = 0; i < size; i += 2) {
      int byte =
          net_digit(zxv_char_code(hex, i)) * 16 + net_digit(zxv_char_code(hex, i + 1));
      u_push(queue, zxv_number(byte));
    }
  }
}

/* A full connection moves on once its other end, in the same program, takes bytes. */
static void net_drain(int wait) {
  net_turn(wait);
  zx_value open = u_get(u_get(zxv_import("./services.c", "services"), "tcp"), "open");
  for (int i = 0; i < zxv_length(open); i++) {
    link_pull(u_at(open, i));
  }
}

static zx_value link_new(zx_value id) {
  zx_value link = zxv_record("id", id, "queue", zxv_array(), "at", zxv_number(0),
                             "ended", zxv_boolean(0), "closed", zxv_boolean(0));
  u_push(u_get(u_get(zxv_import("./services.c", "services"), "tcp"), "open"), link);
  return link;
}

static int link_ready(zx_value link) {
  return (int)zxv_length(u_get(link, "queue")) - (int)u_num(link, "at");
}

static int link_byte(zx_value link) {
  zx_value queue = u_get(link, "queue");
  int at = u_num(link, "at"), byte = u_int(queue, at);
  if (++at == zxv_length(queue)) {
    u_set(link, "queue", zxv_array());
    at = 0;
  }
  u_number(link, "at", at);
  return byte;
}

static void link_close(zx_value link) {
  if (zxv_truth(u_get(link, "closed"))) {
    return;
  }
  u_set(link, "closed", zxv_boolean(1));
  zx_value tcp = u_get(zxv_import("./services.c", "services"), "tcp"),
           open = u_get(tcp, "open"), left = zxv_array();
  for (int i = 0; i < zxv_length(open); i++) {
    if (!zxv_equal(u_at(open, i), link)) {
      u_push(left, u_at(open, i));
    }
  }
  u_set(tcp, "open", left);
  zxv_call1(zxv_import("ziran/tcpip/tcpip", "closeEndpoint"), u_get(link, "id"));
  net_drain(0);
}

static void link_send(zx_value link, zx_value bytes, int from, int count) {
  static const char digits[] = "0123456789abcdef";
  char hex[NET_PART * 2 + 1];
  int waited = 0;
  if (zxv_truth(u_get(link, "closed"))) {
    file_fail("SocketException", zxv_string("Socket closed"), zxv_null());
  }
  while (count) {
    int part = count < NET_PART ? count : NET_PART;
    for (int i = 0; i < part; i++) {
      int byte = u_int(bytes, from + i) & 255;
      hex[i * 2] = digits[byte >> 4];
      hex[i * 2 + 1] = digits[byte & 15];
    }
    hex[part * 2] = 0;
    double sent = -1;
    link_pull(link);
    if (zxv_truth(u_get(link, "ended"))) {
      file_fail("SocketException", zxv_string("Broken pipe"), zxv_null());
    }
    sent = zxv_as_number(zxv_call2(zxv_import("ziran/tcpip/tcpip", "tcpWrite"),
                                   u_get(link, "id"), zxv_string(hex)));
    if (sent < 0) {
      /* Out of room until the other end answers. */
      if (++waited > NET_TURNS) {
        file_fail("SocketException", zxv_string("The connection takes no more bytes"),
                  zxv_null());
      }
      net_drain(5);
      continue;
    }
    waited = 0;
    from += part;
    count -= part;
    net_drain(0);
  }
}

/* Let the stack run until bytes arrive. It holds small writes back until the ones
 * before them are acknowledged, which takes a quarter of a second of its own time. */
static void link_settle(zx_value link) {
  net_drain(0);
  link_pull(link);
  for (int i = 0; i < 8 && !link_ready(link) && !zxv_truth(u_get(link, "ended")); i++) {
    net_drain(100);
    link_pull(link);
  }
}

/* Whether a byte is there. An open connection that stays silent is a timeout. */
static int link_wait(zx_value link) {
  if (zxv_truth(u_get(link, "closed"))) {
    file_fail("SocketException", zxv_string("Socket closed"), zxv_null());
  }
  if (!link_ready(link)) {
    link_settle(link);
  }
  if (!link_ready(link) && !zxv_truth(u_get(link, "ended"))) {
    file_fail("SocketTimeoutException", zxv_string("Read timed out"), zxv_null());
  }
  return link_ready(link);
}

enum {
  LINK_READ,
  LINK_AVAILABLE,
  LINK_SKIP,
  LINK_MARKS,
  LINK_ALL,
  LINK_WRITE,
  LINK_FLUSH,
  LINK_CLOSE
};

static zx_value link_call(zx_value binding, zx_value args) {
  zx_value link = u_at(binding, 0), into = u_at(args, 0);
  int op = u_int(binding, 1), whole = u_is_undefined(u_at(args, 1)),
      from = whole ? 0 : u_int(args, 1);
  switch (op) {
  case LINK_READ: {
    if (u_is_undefined(into)) {
      return zxv_number(link_wait(link) ? link_byte(link) : -1);
    }
    int count = whole ? (int)zxv_length(into) : u_int(args, 2);
    file_range(into, from, count);
    if (!count) {
      return zxv_number(0);
    }
    int ready = link_wait(link);
    count = count < ready ? count : ready;
    for (int i = 0; i < count; i++) {
      zxv_set(into, zxv_number(from + i),
              zxv_number((signed char)(unsigned char)link_byte(link)));
    }
    return zxv_number(count ? count : -1);
  }
  case LINK_AVAILABLE:
    link_settle(link);
    return zxv_number(link_ready(link));
  case LINK_SKIP: {
    int count = u_int(args, 0), done = 0;
    while (done < count && link_wait(link)) {
      link_byte(link);
      done++;
    }
    return zxv_number(done);
  }
  case LINK_MARKS:
    return zxv_boolean(0);
  case LINK_ALL: {
    zx_value bytes = zxv_array();
    while (link_wait(link)) {
      u_push(bytes, zxv_number((signed char)(unsigned char)link_byte(link)));
    }
    return bytes;
  }
  case LINK_WRITE:
    if (zxv_is_number(into)) {
      link_send(link, zxv_list(into), 0, 1);
    } else {
      int count = whole ? (int)zxv_length(into) : u_int(args, 2);
      file_range(into, from, count);
      link_send(link, into, from, count);
    }
    break;
  case LINK_CLOSE:
    link_close(link);
  }
  return zxv_undefined();
}

static zx_value link_stream(zx_value link, int output) {
  static const char *const names[] = {"read",          "available",    "skip",
                                      "markSupported", "readAllBytes", "write",
                                      "flush",         "close"};
  zx_value stream = zxv_object();
  int from = output ? LINK_WRITE : LINK_READ, to = output ? LINK_FLUSH : LINK_ALL;
  for (int i = from; i <= to; i++) {
    u_set(stream, names[i], u_bind(link_call, link, i, 0));
  }
  u_set(stream, "close", u_bind(link_call, link, LINK_CLOSE, 0));
  return stream;
}

/* The address of this program for HOST, or null: only 127.x.x.x leads somewhere. */
static zx_value net_address(zx_value host) {
  if (u_is(host, "localhost")) {
    return zxv_string("127.0.0.1");
  }
  if (!zxv_is_string(host) || zxv_length(host) < 5) {
    return zxv_null();
  }
  const char *own = "127.";
  for (int i = 0; i < 4; i++) {
    if (zxv_char_code(host, i) != own[i]) {
      return zxv_null();
    }
  }
  return host;
}

static zx_value net_listen(zx_value host, zx_value port) {
  net_start();
  /* A closed connection holds its port for two minutes. Nothing outside the program
   * sees the stack's clock, so it skips them. */
  for (int i = 0; i < 4; i++) {
    zx_value id = zxv_call2(zxv_import("ziran/tcpip/tcpip", "tcpListen"), host, port);
    if (zxv_as_number(id) > 0) {
      return id;
    }
    net_drain(60000);
  }
  return zxv_null();
}

/* Null when nobody listens there. */
static zx_value net_connect(zx_value address, zx_value port) {
  net_start();
  zx_value id = zxv_call2(zxv_import("ziran/tcpip/tcpip", "tcpConnect"), address, port);
  if (zxv_as_number(id) <= 0) {
    return zxv_null();
  }
  zx_value link = link_new(id);
  for (int i = 0; i < 8; i++) {
    net_drain(0);
    link_pull(link);
  }
  if (zxv_truth(u_get(link, "ended")) && !link_ready(link)) {
    link_close(link);
    return zxv_null();
  }
  return link;
}

/* The next connection, or null when none waits. */
static zx_value net_accept(zx_value id) {
  zx_value accept = zxv_import("ziran/tcpip/tcpip", "tcpAccept");
  for (int i = 0; i < 4; i++) {
    net_drain(0);
    zx_value next = zxv_call1(accept, id);
    if (zxv_as_number(next) > 0) {
      return link_new(next);
    }
  }
  return zxv_null();
}

enum { SOCKET_CONNECTED, SOCKET_INPUT, SOCKET_OUTPUT, SOCKET_ADDRESS, SOCKET_DISPOSE };

static zx_value socket_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), link = u_get(self, "_link");
  int op = u_int(binding, 1), gone = u_is_null(link);
  switch (op) {
  case SOCKET_CONNECTED:
    return zxv_boolean(!gone);
  case SOCKET_INPUT:
  case SOCKET_OUTPUT:
    if (gone || zxv_truth(u_get(link, "closed"))) {
      net_fail(op == SOCKET_INPUT ? "Error getting input stream from socket."
                                  : "Error getting output stream from socket.",
               gone ? "NullPointerException" : "SocketException", "Socket is closed");
    }
    return u_get(self, op == SOCKET_INPUT ? "_input" : "_output");
  case SOCKET_ADDRESS:
    if (gone) {
      file_fail("NullPointerException", zxv_null(), zxv_null());
    }
    return u_get(self, "_address");
  default:
    if (!gone) {
      link_close(link);
      u_set(self, "_link", zxv_null());
    }
  }
  return zxv_undefined();
}

static zx_value socket_of(zx_value link, zx_value address) {
  zx_value self = zxv_record("_link", link, "_address", address, "_input",
                             link_stream(link, 0), "_output", link_stream(link, 1));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"isConnected", "getInputStream",
                                        "getOutputStream", "getRemoteAddress",
                                        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], socket_call, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.net.Socket");
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, SOCKET_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value net_text(zx_value first, const char *second, zx_value third) {
  return zxv_concat(zxv_concat(first, zxv_string(second)), zxv_to_string(third));
}

/* (protocol, host, port, hints), or an endpoint of ziran/tcpip and its hints. */
static zx_value socket_new(zx_value unused, zx_value args) {
  zx_value first = u_at(args, 0), host = u_at(args, 1), port = u_at(args, 2);
  if (zxv_is_number(first)) {
    net_start();
    return socket_of(link_new(first), zxv_string("/127.0.0.1:0"));
  }
  zx_value address = net_address(host), link = zxv_null();
  if (!u_is_null(address)) {
    link = net_connect(address, port);
  }
  if (u_is_null(link)) {
    int known = !u_is_null(address);
    file_fail(
        "GdxRuntimeException",
        net_text(zxv_concat(zxv_string("Error making a socket connection to "),
                            zxv_to_string(host)),
                 ":", port),
        zxv_record("name", zxv_string(known ? "ConnectException" : "SocketException"),
                   "message",
                   zxv_string(known ? "Connection refused" : "Network is unreachable"),
                   "cause", zxv_null()));
  }
  zx_value named = u_is(host, "localhost") ? zxv_string("localhost/") : zxv_string("/");
  return socket_of(link, net_text(zxv_concat(named, address), ":", port));
}

enum { SERVER_PROTOCOL, SERVER_ACCEPT, SERVER_DISPOSE };

static zx_value server_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), id = u_get(self, "_id");
  int op = u_int(binding, 1);
  if (op == SERVER_PROTOCOL) {
    return u_get(self, "_protocol");
  }
  if (op == SERVER_ACCEPT) {
    if (u_is_null(id)) {
      net_fail("Error accepting socket.", "NullPointerException", "Socket is closed");
    }
    zx_value link = net_accept(id);
    if (u_is_null(link)) {
      net_fail("Error accepting socket.", "SocketTimeoutException", "Accept timed out");
    }
    /* The stack does not tell the other end's port. */
    return socket_of(link, zxv_string("/127.0.0.1:0"));
  }
  if (!u_is_null(id)) {
    zxv_call1(zxv_import("ziran/tcpip/tcpip", "closeEndpoint"), id);
    net_drain(0);
    u_set(self, "_id", zxv_null());
  }
  return zxv_undefined();
}

/* (protocol, port, hints) or (protocol, host, port, hints) */
static zx_value server_new(zx_value unused, zx_value args) {
  int named = !zxv_is_number(u_at(args, 1));
  zx_value port = u_at(args, named ? 2 : 1),
           host = named ? net_address(u_at(args, 1)) : zxv_string("0.0.0.0"),
           id = u_is_null(host) ? zxv_null() : net_listen(host, port);
  if (u_is_null(id)) {
    zx_value text =
        net_text(zxv_string("Cannot create a server socket at port "), "", port);
    file_fail("GdxRuntimeException", zxv_concat(text, zxv_string(".")),
              zxv_record("name", zxv_string("BindException"), "message",
                         zxv_string("Address already in use"), "cause", zxv_null()));
  }
  zx_value self = zxv_record("_id", id, "_protocol", u_at(args, 0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getProtocol", "accept", "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], server_call, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.net.ServerSocket");
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, SERVER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
