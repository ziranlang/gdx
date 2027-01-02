#ifndef GDX_NETWORK_HTTP_H
#define GDX_NETWORK_HTTP_H
#include "network_socket.h"

/* HTTP requests through ziran/http. A request goes out at the start of the next frame,
 * and the frame waits for its reply. Without a running application it goes out at once.
 */
#define HTTP_CLIENT_NAME "com.badlogic.gdx.net.NetJavaImpl"

enum { HTTP_LONGEST = 120000, HTTP_LARGEST = 33554448, HTTP_HOPS = 20 };

static zx_value http_lower(zx_value text) {
  return zxv_method0(zxv_to_string(text), "toLowerCase");
}

enum {
  REPLY_BYTES,
  REPLY_TEXT,
  REPLY_STREAM,
  REPLY_STATUS,
  REPLY_HEADER,
  REPLY_HEADERS
};

static zx_value reply_header(zx_value reply, zx_value name) {
  zx_value headers = u_get(reply, "headers"), found = zxv_null(),
           wanted = http_lower(name);
  for (int i = 0; i < zxv_length(headers); i++) {
    if (zxv_equal(http_lower(u_get(u_at(headers, i), "name")), wanted)) {
      found = u_get(u_at(headers, i), "value");
    }
  }
  return found;
}

/* A java.util.Map from each name to its values. */
static zx_value reply_headers(zx_value reply) {
  zx_value headers = u_get(reply, "headers"),
           type = zxv_import("./records.c", "HttpRequest"),
           map = zxv_method0(zxv_construct(type, zxv_array(), type), "getHeaders");
  for (int i = 0; i < zxv_length(headers); i++) {
    zx_value name = u_get(u_at(headers, i), "name"), values = zxv_undefined();
    if (zxv_truth(zxv_method1(map, "containsKey", name))) {
      values = zxv_method1(map, "get", name);
    } else {
      values = zxv_array();
      zxv_method2(map, "put", name, values);
    }
    u_push(values, u_get(u_at(headers, i), "value"));
  }
  return map;
}

static zx_value reply_call(zx_value binding, zx_value args) {
  zx_value reply = u_at(binding, 0), stream = u_get(reply, "stream");
  switch (u_int(binding, 1)) {
  case REPLY_BYTES:
    return zxv_method0(stream, "readAllBytes");
  case REPLY_TEXT: {
    zx_value bytes = zxv_method0(stream, "readAllBytes"), text = zxv_string("");
    int size = zxv_length(bytes);
    unsigned short *units = file_units(size);
    for (int i = 0; i < size; i++) {
      units[i] = (unsigned short)(u_int(bytes, i) & 255);
    }
    text = file_take_units(units, size);
    return file_decode(text, CHARSET_UTF8);
  }
  case REPLY_STREAM:
    return stream;
  case REPLY_STATUS:
    return u_get(reply, "status");
  case REPLY_HEADER:
    return reply_header(reply, u_at(args, 0));
  default:
    return reply_headers(reply);
  }
}

static zx_value reply_new(zx_value done) {
  static const char *const names[] = {"getResult",         "getResultAsString",
                                      "getResultAsStream", "getStatus",
                                      "getHeader",         "getHeaders"};
  zx_value bytes = u_get(done, "bytes"),
           code = zxv_import("./contracts.c", "HttpStatus");
  int size = zxv_length(bytes);
  unsigned short *units = file_units(size);
  for (int i = 0; i < size; i++) {
    units[i] = (unsigned short)(u_int(bytes, i) & 255);
  }
  zx_value reply =
      zxv_record("headers", u_get(done, "headers"), "stream",
                 file_input(file_take_units(units, size), 0, 0), "status",
                 zxv_construct(code, zxv_list(u_get(done, "status")), code));
  zx_value self = zxv_object();
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(reply_call, reply, i, 0));
  }
  gdx_implement(self, "com.badlogic.gdx.Net.HttpResponse");
  return self;
}

/* The address that a reply sends the program to, or null. Java stays with one scheme.
 */
static zx_value http_next(zx_value url, zx_value done) {
  int status = u_num(done, "status");
  if (status < 300 || status > 308 || status == 304 || status == 306) {
    return zxv_null();
  }
  zx_value to = reply_header(done, zxv_string("Location"));
  if (u_is_null(to) || !zxv_length(to)) {
    return zxv_null();
  }
  int start = zxv_as_number(zxv_method1(url, "indexOf", zxv_string("://"))) + 3;
  zx_value scheme = zxv_units(url, 0, start);
  if (zxv_as_number(zxv_method1(to, "indexOf", zxv_string("://"))) >= 0) {
    return zxv_truth(zxv_method1(to, "startsWith", scheme)) ? to : zxv_null();
  }
  int end = start, last = start, size = zxv_length(url);
  while (end < size && zxv_char_code(url, end) != '/' &&
         zxv_char_code(url, end) != '?') {
    end++;
  }
  if (zxv_char_code(to, 0) == '/') {
    return zxv_concat(zxv_units(url, 0, end), to);
  }
  for (last = end; start < size && zxv_char_code(url, start) != '?'; start++) {
    last = zxv_char_code(url, start) == '/' && start >= end ? start : last;
  }
  return zxv_concat(zxv_concat(zxv_units(url, 0, last), zxv_string("/")), to);
}

static void http_put(zx_value list, zx_value name, zx_value value) {
  u_push(list, zxv_record("name", name, "value", value));
}

/* The body of a request as bytes; null when it has none. */
static zx_value http_body(zx_value request) {
  zx_value content = zxv_method0(request, "getContent"),
           stream = zxv_method0(request, "getContentStream");
  if (!file_absent(content)) {
    zx_value packed = file_encode(content, CHARSET_UTF8, 1), bytes = zxv_array();
    for (int i = 0, n = zxv_length(packed); i < n; i++) {
      u_push(bytes, zxv_number(zxv_char_code(packed, i)));
    }
    return bytes;
  }
  if (file_absent(stream)) {
    return zxv_null();
  }
  zx_value bytes = zxv_array();
  for (;;) {
    int byte = zxv_as_number(gdx_invoke(stream, "read", zxv_array()));
    if (byte < 0) {
      break;
    }
    u_push(bytes, zxv_number(byte));
  }
  gdx_invoke(stream, "close", zxv_array());
  return bytes;
}

static int http_is(zx_value method, const char *name) {
  return u_is(zxv_method0(method, "toUpperCase"), name);
}

/* Sends what ASKED describes, follows redirects if it "follows" them, and returns the
 * last reply with its "url". */
static zx_value http_fetch(zx_value asked) {
  zx_value method = u_get(asked, "method"), url = u_get(asked, "url"),
           headers = u_get(asked, "headers"), body = u_get(asked, "body");
  double wait = u_num(asked, "wait");
  /* Java names the type of a posted body, and forgets it with the body. */
  zx_value plain = headers;
  if (!u_is_null(body) && http_is(method, "POST") &&
      u_is_null(
          reply_header(zxv_record("headers", headers), zxv_string("Content-Type")))) {
    headers = zxv_method0(headers, "slice");
    http_put(headers, zxv_string("Content-Type"),
             zxv_string("application/x-www-form-urlencoded"));
  }
  for (int hop = 0; hop < HTTP_HOPS; hop++) {
    zx_value done = zxv_call1(
        zxv_import("ziran/http/text", "executeBinary"),
        zxv_record("url", url, "method", method, "headers", headers, "body",
                   u_is_null(body) ? zxv_array() : body, "timeout",
                   zxv_number(wait > 0 && wait < HTTP_LONGEST ? wait : HTTP_LONGEST),
                   "maxBytes", zxv_number(HTTP_LARGEST)));
    if (!u_is(u_get(done, "state"), "done")) {
      zx_value error = u_get(done, "error");
      file_fail(u_is(error, "timeout")   ? "SocketTimeoutException"
                : u_is(error, "request") ? "MalformedURLException"
                                         : "ConnectException",
                error, zxv_null());
    }
    zx_value next =
        zxv_truth(u_get(asked, "follows")) ? http_next(url, done) : zxv_null();
    if (u_is_null(next)) {
      u_set(done, "url", url);
      return done;
    }
    url = next;
    if (http_is(method, "POST") && u_num(done, "status") != 307) {
      method = zxv_string("GET");
      body = zxv_null();
      headers = plain;
    }
  }
  file_fail("ProtocolException", zxv_string("Server redirected too many times (20)"),
            zxv_null());
  return zxv_null();
}

static zx_value http_exchange(zx_value request, zx_value args) {
  zx_value method = zxv_method0(zxv_method0(request, "getMethod"), "toUpperCase"),
           url = zxv_method0(request, "getUrl"), headers = zxv_array(),
           content = zxv_method0(request, "getContent"), body = zxv_null();
  int sends =
          http_is(method, "POST") || http_is(method, "PUT") || http_is(method, "PATCH"),
      asks = http_is(method, "GET") || http_is(method, "HEAD");
  double wait = zxv_as_number(zxv_method0(request, "getTimeOut"));
  if (asks && !file_absent(content) && zxv_length(content)) {
    url = net_text(url, "?", content);
  }
  zx_value own = zxv_method0(request, "getHeaders"),
           names = zxv_method0(u_get(own, "__map"), "keys");
  while (zxv_truth(zxv_method0(names, "hasNext"))) {
    zx_value name = zxv_method0(names, "next");
    http_put(headers, name, zxv_to_string(zxv_method1(own, "get", name)));
  }
  if (sends) {
    body = http_body(request);
  }
  return reply_new(http_fetch(zxv_record(
      "method", method, "url", url, "headers", headers, "body", body, "wait",
      zxv_number(wait), "follows", zxv_method0(request, "getFollowRedirects"))));
}

/* Where REQUEST waits in this client, or -1. */
static int http_waiting(zx_value self, zx_value request) {
  zx_value waiting = u_get(self, "_waiting");
  for (int i = 0; i < zxv_length(waiting); i++) {
    if (zxv_equal(u_get(u_at(waiting, i), "request"), request)) {
      return i;
    }
  }
  return -1;
}

static void http_forget(zx_value self, zx_value request) {
  zx_value waiting = u_get(self, "_waiting"), left = zxv_array();
  for (int i = 0; i < zxv_length(waiting); i++) {
    if (!zxv_equal(u_get(u_at(waiting, i), "request"), request)) {
      u_push(left, u_at(waiting, i));
    }
  }
  u_set(self, "_waiting", left);
}

static void http_tell(zx_value listener, const char *name, zx_value args) {
  if (!file_absent(listener)) {
    gdx_invoke(listener, name, args);
  }
}

static zx_value http_deliver(zx_value binding, zx_value args) {
  http_tell(u_get(u_at(binding, 0), "listener"), "handleHttpResponse",
            zxv_list(u_at(binding, 1)));
  return zxv_undefined();
}

static zx_value http_report(zx_value binding, zx_value args) {
  zx_value entry = u_at(binding, 0);
  zxv_method1(u_get(entry, "listener"), "failed", u_at(binding, 1));
  return zxv_undefined();
}

/* Run one request, unless it was cancelled before its turn. */
static zx_value http_run(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), entry = u_at(binding, 1),
           request = u_get(entry, "request"), waiting = u_get(self, "_waiting");
  int at = http_waiting(self, request);
  if (at < 0 || !zxv_equal(u_at(waiting, at), entry)) {
    return zxv_undefined();
  }
  zx_value tried = zxv_protect(zxv_bind(http_exchange, request));
  if (zxv_truth(u_at(tried, 0))) {
    tried = zxv_protect(zxv_bind(http_deliver, zxv_list(entry, u_at(tried, 1))));
  }
  zx_value told = zxv_null();
  if (!zxv_truth(u_at(tried, 0)) && !file_absent(u_get(entry, "listener"))) {
    told = zxv_protect(zxv_bind(http_report, zxv_list(entry, u_at(tried, 1))));
  }
  http_forget(self, request);
  if (!u_is_null(told) && !zxv_truth(u_at(told, 0))) {
    zxv_throw(u_at(told, 1));
  }
  return zxv_undefined();
}

enum { CLIENT_SEND, CLIENT_CANCEL, CLIENT_PENDING };

static zx_value http_client_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), request = u_at(args, 0), listener = u_at(args, 1);
  int op = u_int(binding, 1), at = http_waiting(self, request);
  if (op == CLIENT_PENDING) {
    return zxv_boolean(
        at >= 0 && !file_absent(u_get(u_at(u_get(self, "_waiting"), at), "listener")));
  }
  if (op == CLIENT_CANCEL) {
    zx_value heard =
        at < 0 ? zxv_null() : u_get(u_at(u_get(self, "_waiting"), at), "listener");
    if (!file_absent(heard)) {
      http_tell(heard, "cancelled", zxv_array());
      http_forget(self, request);
    }
    return zxv_undefined();
  }
  zx_value url = zxv_method0(request, "getUrl"),
           app = u_get(zxv_import("./services.c", "services"), "app");
  if (file_absent(url)) {
    http_tell(
        listener, "failed",
        zxv_list(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                            zxv_string("can't process a HTTP request without URL set"),
                            "cause", zxv_null())));
    return zxv_undefined();
  }
  if (file_absent(zxv_method0(request, "getMethod"))) {
    http_tell(listener, "failed",
              zxv_list(zxv_record("name", zxv_string("NullPointerException"), "message",
                                  zxv_null(), "cause", zxv_null())));
    return zxv_undefined();
  }
  if (zxv_as_number(zxv_method1(url, "indexOf", zxv_string("://"))) < 0) {
    http_tell(listener, "failed",
              zxv_list(zxv_record(
                  "name", zxv_string("MalformedURLException"), "message",
                  zxv_concat(zxv_string("no protocol: "), url), "cause", zxv_null())));
    return zxv_undefined();
  }
  zx_value entry = zxv_record("request", request, "listener", listener);
  http_forget(self, request);
  u_push(u_get(self, "_waiting"), entry);
  zx_value task = zxv_bind(http_run, zxv_list(self, entry));
  if (file_absent(app)) {
    zxv_call0(task);
  } else {
    gdx_invoke(app, "postRunnable", zxv_list(task));
  }
  return zxv_undefined();
}

static const char *const http_client_names[] = {"sendHttpRequest", "cancelHttpRequest",
                                                "isHttpRequestPending"};

/* The number of threads is accepted; one thread runs every request here. */
static zx_value http_client_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("_waiting", zxv_array());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(http_client_names); i++) {
      gdx_share(methods, http_client_names[i], http_client_call, i, 0);
    }
    gdx_identify(methods, HTTP_CLIENT_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
