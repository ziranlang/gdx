#ifndef GDX_HTTP_REQUEST_H
#define GDX_HTTP_REQUEST_H
#include "base64_coder.h"
#include "charset_text.h"
#include "http_parameters.h"

/* The headers are a live java.util.Map. Keep its identity when resetting. */
static zx_value http_size(zx_value map, zx_value args) {
  return u_get(map, "size");
}

static zx_value http_headers(void) {
  zx_value map = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  zx_value headers = zxv_object();
  static const char *const ops[] = {"get", "put", "containsKey", "remove", "clear"};
  for (int i = 0; i < u_count(ops); i++) {
    u_set(headers, ops[i], u_get(map, ops[i]));
  }
  u_set(headers, "size", zxv_bind(http_size, map));
  u_set(headers, "__map", map);
  return headers;
}

static void http_reset(zx_value self) {
  u_set(self, "method", zxv_null());
  u_set(self, "url", zxv_null());
  u_set(self, "content", zxv_null());
  u_set(self, "stream", zxv_null());
  u_number(self, "length", 0);
  u_number(self, "timeout", 0);
  u_set(self, "redirects", zxv_boolean(1));
  /* Upstream reset preserves includeCredentials. */
  zxv_method0(u_get(self, "headers"), "clear");
}

enum {
  HTTP_METHOD,
  HTTP_URL,
  HTTP_CONTENT,
  HTTP_TIMEOUT,
  HTTP_REDIRECTS,
  HTTP_CREDENTIALS,
  HTTP_HEADERS,
  HTTP_STREAM,
  HTTP_LENGTH,
  HTTP_RESET
};

static zx_value http_access(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0);
  int op = u_int(binding, 1);
  static const char *const fields[] = {"method",  "url",       "content",
                                       "timeout", "redirects", "credentials",
                                       "headers", "stream",    "length"};
  if (op == HTTP_RESET) {
    http_reset(self);
  } else if (!u_int(binding, 2)) {
    return u_get(self, fields[op]);
  } else if (op == HTTP_HEADERS) {
    zxv_method2(u_get(self, "headers"), "put", a, u_at(args, 1));
  } else if (op == HTTP_CONTENT && zxv_length(args) == 2) {
    u_set(self, "stream", a);
    u_set(self, "length", u_at(args, 1));
  } else if (op == HTTP_REDIRECTS && !zxv_truth(a)) {
    /* A browser always follows redirects. Upstream asks Gdx.app, so a request
     * without an app fails instead. */
    zx_value app = u_get(zxv_import("./services.c", "services"), "app");
    if (u_is_undefined(app) || u_is_null(app)) {
      record_null();
    }
    if (zxv_equal(gdx_invoke(app, "getType", zxv_array()),
                  u_get(zxv_import("./contracts.c", "ApplicationType"), "WebGL"))) {
      zxv_throw(zxv_record(
          "name", zxv_string("IllegalArgumentException"), "message",
          zxv_string("Following redirects can't be disabled using the GWT/WebGL "
                     "backend!")));
    }
    u_set(self, fields[op], a);
  } else {
    u_set(self, fields[op], a);
  }
  return zxv_undefined();
}

static const char *http_setters[] = {"setMethod",          "setUrl",
                                     "setContent",         "setTimeOut",
                                     "setFollowRedirects", "setIncludeCredentials",
                                     "setHeader"};

static zx_value http_request_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("headers", http_headers(), "credentials", zxv_boolean(0));
  http_reset(self);
  if (!u_is_undefined(u_at(args, 0))) {
    u_set(self, "method", u_at(args, 0));
  }

  zx_value methods;
  if (gdx_class(self, "http_request", 0, &methods)) {
    static const char *const getters[] = {"getMethod",          "getUrl",
                                          "getContent",         "getTimeOut",
                                          "getFollowRedirects", "getIncludeCredentials",
                                          "getHeaders",         "getContentStream",
                                          "getContentLength",   "reset"};
    for (int i = 0; i < u_count(getters); i++) {
      gdx_share(methods, getters[i], http_access, i, 0);
    }
    for (int i = 0; i < u_count(http_setters); i++) {
      gdx_share(methods, http_setters[i], http_access, i, 1);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Pool.Poolable");
    gdx_identify(methods, "com.badlogic.gdx.Net.HttpRequest");
  }

  return self;
}

enum { HTTP_NEW = HTTP_HEADERS + 1, HTTP_BUILD, HTTP_FORM, HTTP_BASIC, HTTP_JSON };

static void http_header(zx_value request, const char *name, zx_value value) {
  zxv_method2(request, "setHeader", zxv_string(name), value);
}

static zx_value http_builder_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), ctor = u_get(self, "_builder"),
           req = u_get(self, "_request");
  int op = u_int(binding, 1);
  if ((op == HTTP_NEW) != u_is_null(req)) {
    const char *message = op == HTTP_NEW
                              ? "A new request has already been started. Call "
                                "HttpRequestBuilder.build() first."
                              : "A new request has not been started yet. Call "
                                "HttpRequestBuilder.newRequest() first.";
    zxv_throw(zxv_record("name", zxv_string("IllegalStateException"), "message",
                         zxv_string(message)));
    return zxv_undefined();
  }
  if (op == HTTP_NEW) {
    req = http_request_new(zxv_null(), zxv_array());
    u_set(req, "timeout", u_get(ctor, "defaultTimeout"));
    u_set(self, "_request", req);
  } else if (op == HTTP_BUILD) {
    u_set(self, "_request", zxv_null());
    return req;
  } else if (op == HTTP_URL) {
    zxv_method1(req, "setUrl", zxv_concat(u_get(ctor, "baseUrl"), u_at(args, 0)));
  } else if (op == HTTP_FORM) {
    http_header(req, "Content-Type", zxv_string("application/x-www-form-urlencoded"));
    zxv_method1(req, "setContent",
                http_parameters(u_get(ctor, "_parameters"), u_at(args, 0)));
  } else if (op == HTTP_JSON) {
    zx_value json = u_get(ctor, "json");
    if (!u_is_object(json)) {
      zxv_throw(zxv_string("Import ziran/gdx/json to send objects"));
    }
    http_header(req, "Content-Type", zxv_string("application/json"));
    zxv_method1(req, "setContent", gdx_invoke(json, "toJson", zxv_list(u_at(args, 0))));
  } else if (op == HTTP_BASIC) {
    zx_value user = zxv_concat(http_text(u_at(args, 0)), zxv_string(":"));
    zx_value login = zxv_method1(u_get(ctor, "_coder"), "encodeString",
                                 zxv_concat(user, http_text(u_at(args, 1))));
    http_header(req, "Authorization", zxv_concat(zxv_string("Basic "), login));
  } else {
    gdx_invoke(req, http_setters[op], args);
  }
  return self;
}

static zx_value http_builder_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_builder", u_at(context, 0), "_request", zxv_null());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const ops[] = {"method",
                                      "url",
                                      "content",
                                      "timeout",
                                      "followRedirects",
                                      "includeCredentials",
                                      "header",
                                      "newRequest",
                                      "build",
                                      "formEncodedContent",
                                      "basicAuthentication",
                                      "jsonContent"};
    for (int i = 0; i < u_count(ops); i++) {
      gdx_share(methods, ops[i], http_builder_call, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.net.HttpRequestBuilder");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value http_builder_type(zx_value parameters, zx_value coder) {
  zx_value holder = zxv_array(), ctor = zxv_bind(http_builder_new, holder);
  u_push(holder, ctor);
  u_set(ctor, "baseUrl", zxv_string(""));
  u_number(ctor, "defaultTimeout", 1000);
  u_set(ctor, "_parameters", parameters);
  u_set(ctor, "_coder", coder);
  return ctor;
}
#endif
