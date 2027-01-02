#ifndef GDX_NETWORK_URL_H
#define GDX_NETWORK_URL_H
#include "network_http.h"

/* java.net.HttpURLConnection, which programs use beside Gdx.net. It sends its request
 * when something asks for the reply, and waits for it. */
#define URL_CONNECTION_NAME "java.net.URLConnection"
#define HTTP_CONNECTION_NAME "java.net.HttpURLConnection"

/* The address of a connection, without the part after # unless WHOLE. */
static zx_value url_text(zx_value url, int whole) {
  zx_value text = zxv_to_string(url);
  int mark = (int)zxv_as_number(zxv_method1(text, "indexOf", zxv_string("#")));
  return whole || mark < 0 ? text : zxv_units(text, 0, mark);
}

static const struct {
  int status;
  const char *name, *message;
} http_codes[] = {{200, "OK", "OK"},
                  {201, "CREATED", "Created"},
                  {202, "ACCEPTED", "Accepted"},
                  {203, "NOT_AUTHORITATIVE", "Non-Authoritative Information"},
                  {204, "NO_CONTENT", "No Content"},
                  {205, "RESET", "Reset Content"},
                  {206, "PARTIAL", "Partial Content"},
                  {300, "MULT_CHOICE", "Multiple Choices"},
                  {301, "MOVED_PERM", "Moved Permanently"},
                  {302, "MOVED_TEMP", "Found"},
                  {303, "SEE_OTHER", "See Other"},
                  {304, "NOT_MODIFIED", "Not Modified"},
                  {305, "USE_PROXY", "Use Proxy"},
                  {400, "BAD_REQUEST", "Bad Request"},
                  {401, "UNAUTHORIZED", "Unauthorized"},
                  {402, "PAYMENT_REQUIRED", "Payment Required"},
                  {403, "FORBIDDEN", "Forbidden"},
                  {404, "NOT_FOUND", "Not Found"},
                  {405, "BAD_METHOD", "Method Not Allowed"},
                  {406, "NOT_ACCEPTABLE", "Not Acceptable"},
                  {407, "PROXY_AUTH", "Proxy Authentication Required"},
                  {408, "CLIENT_TIMEOUT", "Request Timeout"},
                  {409, "CONFLICT", "Conflict"},
                  {410, "GONE", "Gone"},
                  {411, "LENGTH_REQUIRED", "Length Required"},
                  {412, "PRECON_FAILED", "Precondition Failed"},
                  {413, "ENTITY_TOO_LARGE", "Content Too Large"},
                  {414, "REQ_TOO_LONG", "URI Too Long"},
                  {415, "UNSUPPORTED_TYPE", "Unsupported Media Type"},
                  {500, "INTERNAL_ERROR", "Internal Server Error"},
                  {501, "NOT_IMPLEMENTED", "Not Implemented"},
                  {502, "BAD_GATEWAY", "Bad Gateway"},
                  {503, "UNAVAILABLE", "Service Unavailable"},
                  {504, "GATEWAY_TIMEOUT", "Gateway Timeout"},
                  {505, "VERSION", "HTTP Version Not Supported"}};

static void connection_fresh(zx_value self) {
  if (!u_is_null(u_get(self, "_done"))) {
    file_fail("IllegalStateException", zxv_string("Already connected"), zxv_null());
  }
}

/* Sends the request once. */
static zx_value connection_reply(zx_value self) {
  zx_value done = u_get(self, "_done");
  if (!u_is_null(done)) {
    return done;
  }
  zx_value out = u_get(self, "_output"), body = zxv_null();
  if (!u_is_null(out)) {
    zx_value text = zxv_method0(out, "_take");
    body = zxv_array();
    for (int i = 0, n = zxv_length(text); i < n; i++) {
      u_push(body, zxv_number(zxv_char_code(text, i)));
    }
    if (u_is(u_get(self, "requestMethod"), "GET")) {
      u_set(self, "requestMethod", zxv_string("POST"));
    }
  }
  double connect = u_num(self, "connectTimeout"), read = u_num(self, "readTimeout");
  done = http_fetch(zxv_record("url", url_text(u_get(self, "URL"), 0), "method",
                               u_get(self, "requestMethod"), "headers",
                               zxv_method0(u_get(self, "_headers"), "slice"), "body",
                               body, "wait", zxv_number(read > 0 ? read : connect),
                               "follows", u_get(self, "instanceFollowRedirects")));
  u_set(self, "_done", done);
  u_set(self, "connected", zxv_boolean(1));
  if (!zxv_equal(u_get(done, "url"), url_text(u_get(self, "URL"), 0))) {
    zx_value make = u_get(self, "_make"), url = u_get(done, "url");
    u_set(self, "URL", u_is_undefined(make) ? url : zxv_call1(make, url));
  }
  return done;
}

static zx_value connection_message(int status) {
  for (int i = 0; i < u_count(http_codes); i++) {
    if (http_codes[i].status == status) {
      return zxv_string(http_codes[i].message);
    }
  }
  return zxv_null();
}

static zx_value connection_stream(zx_value done) {
  zx_value bytes = u_get(done, "bytes");
  int size = zxv_length(bytes);
  unsigned short *units = file_units(size);
  for (int i = 0; i < size; i++) {
    units[i] = (unsigned short)(u_int(bytes, i) & 255);
  }
  return file_input(file_take_units(units, size), 0, 0);
}

/* The reply's body. A missing page is a missing file for Java. */
static zx_value connection_input(zx_value self) {
  if (!zxv_truth(u_get(self, "doInput"))) {
    file_fail("ProtocolException",
              zxv_string("Cannot read from URLConnection if doInput=false (call "
                         "setDoInput(true))"),
              zxv_null());
  }
  zx_value input = u_get(self, "_input"), done = connection_reply(self);
  int status = (int)u_num(done, "status");
  if (status >= 400) {
    zx_value url = url_text(u_get(self, "URL"), 1);
    if (status == 404 || status == 410) {
      file_fail("FileNotFoundException", url, zxv_null());
    }
    zx_value text = zxv_concat(zxv_string("Server returned HTTP response code: "),
                               zxv_to_string(zxv_number(status)));
    file_fail("IOException",
              zxv_concat(zxv_concat(text, zxv_string(" for URL: ")), url), zxv_null());
  }
  if (u_is_null(input)) {
    input = connection_stream(done);
    u_set(self, "_input", input);
  }
  return input;
}

static zx_value url_nothing(zx_value unused, zx_value args) {
  return zxv_undefined();
}

static zx_value connection_take(zx_value out, zx_value args) {
  return u_get(out, "data");
}

static zx_value connection_write(zx_value out, zx_value args) {
  u_set(out, "data", zxv_concat(u_get(out, "data"), file_output_data(args, 0)));
  return zxv_undefined();
}

static zx_value connection_output(zx_value self) {
  if (!zxv_truth(u_get(self, "doOutput"))) {
    file_fail("ProtocolException",
              zxv_string("cannot write to a URLConnection if doOutput=false - call "
                         "setDoOutput(true)"),
              zxv_null());
  }
  if (!u_is_null(u_get(self, "_done"))) {
    file_fail("ProtocolException",
              zxv_string("Cannot write output after reading input."), zxv_null());
  }
  zx_value out = u_get(self, "_output");
  if (u_is_null(out)) {
    out = zxv_record("data", zxv_string(""));
    u_set(out, "write", zxv_bind(connection_write, out));
    u_set(out, "_take", zxv_bind(connection_take, out));
    u_set(out, "flush", u_bind(url_nothing, out, 0, 0));
    u_set(out, "close", u_bind(url_nothing, out, 0, 0));
    gdx_identify(out, "java.io.OutputStream");
    u_set(self, "_output", out);
  }
  return out;
}

/* Header N of the reply. The status line comes first and has no name. */
static zx_value connection_header(zx_value self, int n, const char *part) {
  zx_value done = connection_reply(self), headers = u_get(done, "headers");
  if (n > 0) {
    zx_value entry = u_at(headers, n - 1);
    return u_is_undefined(entry) ? zxv_null() : u_get(entry, part);
  }
  int status = (int)u_num(done, "status");
  zx_value line =
      zxv_concat(zxv_string("HTTP/1.1 "), zxv_to_string(zxv_number(status)));
  return n < 0 || part[0] == 'n' ? zxv_null()
                                 : zxv_concat(zxv_concat(line, zxv_string(" ")),
                                              connection_message(status));
}

enum {
  CONNECTION_CONNECT,
  CONNECTION_DISCONNECT,
  CONNECTION_INPUT,
  CONNECTION_OUTPUT,
  CONNECTION_ERROR,
  CONNECTION_CODE,
  CONNECTION_MESSAGE,
  CONNECTION_FIELD,
  CONNECTION_KEY,
  CONNECTION_FIELDS,
  CONNECTION_FIELD_INT,
  CONNECTION_LENGTH,
  CONNECTION_TYPE,
  CONNECTION_ENCODING,
  CONNECTION_SET,
  CONNECTION_ADD,
  CONNECTION_GET,
  CONNECTION_METHOD,
  CONNECTION_STRING
};

static zx_value connection_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1);
  switch (op) {
  case CONNECTION_CONNECT:
    connection_reply(self);
    return zxv_undefined();
  case CONNECTION_INPUT:
    return connection_input(self);
  case CONNECTION_OUTPUT:
    return connection_output(self);
  case CONNECTION_ERROR: {
    zx_value done = u_get(self, "_done");
    return u_is_null(done) || u_num(done, "status") < 400 ? zxv_null()
                                                          : connection_stream(done);
  }
  case CONNECTION_CODE:
    return u_get(connection_reply(self), "status");
  case CONNECTION_MESSAGE:
    return connection_message((int)u_num(connection_reply(self), "status"));
  case CONNECTION_FIELD:
    return zxv_is_number(first)
               ? connection_header(self, (int)zxv_as_number(first), "value")
           : u_is_null(first) ? connection_header(self, 0, "value")
                              : reply_header(connection_reply(self), first);
  case CONNECTION_KEY:
    return connection_header(self, (int)zxv_as_number(first), "name");
  case CONNECTION_FIELDS: /* Without the status line, whose key is null in Java. */
    return reply_headers(connection_reply(self));
  case CONNECTION_DISCONNECT:
    u_set(self, "connected", zxv_boolean(0));
    return zxv_undefined();
  case CONNECTION_FIELD_INT:
  case CONNECTION_LENGTH: {
    zx_value text =
        reply_header(connection_reply(self),
                     op == CONNECTION_LENGTH ? zxv_string("Content-Length") : first);
    int size = u_is_null(text) ? 0 : (int)zxv_length(text), at = 0;
    double value = 0;
    while (at < size && zxv_char_code(text, at) >= '0' &&
           zxv_char_code(text, at) <= '9') {
      value = value * 10 + zxv_char_code(text, at++) - '0';
    }
    return size && at == size && value <= INT32_MAX ? zxv_number(value)
           : op == CONNECTION_LENGTH                ? zxv_number(-1)
                                                    : second;
  }
  case CONNECTION_TYPE:
    return reply_header(connection_reply(self), zxv_string("Content-Type"));
  case CONNECTION_ENCODING:
    return reply_header(connection_reply(self), zxv_string("Content-Encoding"));
  case CONNECTION_SET:
  case CONNECTION_ADD: {
    zx_value headers = u_get(self, "_headers"), name = http_lower(first);
    connection_fresh(self);
    for (int i = 0; op == CONNECTION_SET && i < zxv_length(headers); i++) {
      if (zxv_equal(http_lower(u_get(u_at(headers, i), "name")), name)) {
        u_set(u_at(headers, i), "value", second);
        return zxv_undefined();
      }
    }
    http_put(headers, first, second);
    return zxv_undefined();
  }
  case CONNECTION_GET:
    return reply_header(zxv_record("headers", u_get(self, "_headers")), first);
  case CONNECTION_METHOD: {
    static const char *const known[] = {"GET", "POST",   "HEAD", "OPTIONS",
                                        "PUT", "DELETE", "TRACE"};
    connection_fresh(self);
    for (int i = 0; i < u_count(known); i++) {
      if (u_is(first, known[i])) {
        u_set(self, "requestMethod", first);
        return zxv_undefined();
      }
    }
    file_fail("ProtocolException",
              zxv_concat(zxv_string("Invalid HTTP method: "), first), zxv_null());
  }
  case CONNECTION_STRING:
    return zxv_concat(zxv_string("sun.net.www.protocol.http.HttpURLConnection:"),
                      url_text(u_get(self, "URL"), 1));
  default:
    return zxv_undefined();
  }
}

/* The settings that a connection only keeps or reads at its request. The first ones
 * are fixed from then on. */
enum { CONNECTION_FIXED = 5 };

static const char *const connection_settings[][3] = {
    {"doInput", "getDoInput", "setDoInput"},
    {"doOutput", "getDoOutput", "setDoOutput"},
    {"useCaches", "getUseCaches", "setUseCaches"},
    {"allowUserInteraction", "getAllowUserInteraction", "setAllowUserInteraction"},
    {"ifModifiedSince", "getIfModifiedSince", "setIfModifiedSince"},
    {"connectTimeout", "getConnectTimeout", "setConnectTimeout"},
    {"readTimeout", "getReadTimeout", "setReadTimeout"},
    {"instanceFollowRedirects", "getInstanceFollowRedirects",
     "setInstanceFollowRedirects"},
    {"requestMethod", "getRequestMethod", NULL},
    {"URL", "getURL", NULL}};

static zx_value url_follows;

static zx_value connection_setting(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  const char *field = connection_settings[u_int(binding, 1)][0];
  if (!u_int(binding, 2)) {
    return u_get(self, field);
  }
  /* The times and the redirects may still change, as in the JDK. */
  if (u_int(binding, 1) < CONNECTION_FIXED && zxv_truth(u_get(self, "connected"))) {
    connection_fresh(self);
  }
  u_set(self, field, u_at(args, 0));
  return zxv_undefined();
}

/* HttpURLConnection(url, make): MAKE turns the address of a redirect into a URL. */
static zx_value connection_new(zx_value unused, zx_value args) {
  zx_value url = u_at(args, 0), text = http_lower(url_text(url, 0));
  if (!zxv_truth(zxv_method1(text, "startsWith", zxv_string("http://"))) &&
      !zxv_truth(zxv_method1(text, "startsWith", zxv_string("https://")))) {
    file_fail("IOException", zxv_concat(zxv_string("no HTTP address: "), text),
              zxv_null());
  }
  zx_value no = zxv_boolean(0), yes = zxv_boolean(1), none = zxv_number(0),
           self = zxv_record("URL", url, "_headers", zxv_array(), "_done", zxv_null(),
                             "_input", zxv_null(), "_output", zxv_null(), "connected",
                             no, "requestMethod", zxv_string("GET"));
  u_set(self, "_make", u_at(args, 1));
  u_set(self, "doInput", yes);
  u_set(self, "doOutput", no);
  u_set(self, "useCaches", yes);
  u_set(self, "allowUserInteraction", no);
  u_set(self, "ifModifiedSince", none);
  u_set(self, "connectTimeout", none);
  u_set(self, "readTimeout", none);
  u_set(self, "instanceFollowRedirects", url_follows);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"connect",
                                        "disconnect",
                                        "getInputStream",
                                        "getOutputStream",
                                        "getErrorStream",
                                        "getResponseCode",
                                        "getResponseMessage",
                                        "getHeaderField",
                                        "getHeaderFieldKey",
                                        "getHeaderFields",
                                        "getHeaderFieldInt",
                                        "getContentLength",
                                        "getContentType",
                                        "getContentEncoding",
                                        "setRequestProperty",
                                        "addRequestProperty",
                                        "getRequestProperty",
                                        "setRequestMethod",
                                        "toString"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], connection_call, i, 0);
    }
    gdx_share(methods, "getContentLengthLong", connection_call, CONNECTION_LENGTH, 0);
    for (int i = 0; i < u_count(connection_settings); i++) {
      gdx_share(methods, connection_settings[i][1], connection_setting, i, 0);
      if (connection_settings[i][2]) {
        gdx_share(methods, connection_settings[i][2], connection_setting, i, 1);
      }
    }
    gdx_identify(methods, HTTP_CONNECTION_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* HttpURLConnection.setFollowRedirects and getFollowRedirects. */
static zx_value url_following(zx_value binding, zx_value args) {
  if (u_int(binding, 1)) {
    url_follows = u_at(args, 0);
    return zxv_undefined();
  }
  return url_follows;
}

static zx_value connection_type(void) {
  zx_value type = zxv_bind(connection_new, zxv_null());
  for (int i = 0; i < u_count(http_codes); i++) {
    zxv_set(type, zxv_concat(zxv_string("HTTP_"), zxv_string(http_codes[i].name)),
            zxv_number(http_codes[i].status));
  }
  u_set(type, "getFollowRedirects", u_bind(url_following, type, 0, 0));
  u_set(type, "setFollowRedirects", u_bind(url_following, type, 1, 0));
  url_follows = zxv_boolean(1);
  return gdx_register(type, HTTP_CONNECTION_NAME, 0, URL_CONNECTION_NAME);
}
#endif
