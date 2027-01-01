#include "value.h"
#include "type_registry.h"
#include "network_remote.h"
#include "network_url.h"

/* The network classes of libGDX 1.14.2 (Apache-2.0). Importing this module gives the
 * application its Gdx.net; without it a program links no TCP stack and no HTTP. */
static zx_value service_server(zx_value unused, zx_value args) {
  return server_new(unused, args);
}

static zx_value service_socket(zx_value unused, zx_value args) {
  return socket_new(unused, args);
}

/* No host opens another program for an address. */
static zx_value service_open(zx_value unused, zx_value args) {
  zx_value app = remote_service("app");
  if (!file_absent(app)) {
    gdx_invoke(app, "error",
               zxv_list(zxv_string("HeadlessNet"),
                        zxv_string("Opening URIs on this environment is not supported. "
                                   "Ignoring.")));
  }
  return zxv_boolean(0);
}

static zx_value network_service(void) {
  zx_value net = http_client_new(zxv_null(), zxv_array()), service = zxv_object();
  for (int i = 0; i < u_count(http_client_names); i++) {
    u_set(service, http_client_names[i], u_get(net, http_client_names[i]));
  }
  u_set(service, "newServerSocket", zxv_bind(service_server, zxv_null()));
  u_set(service, "newClientSocket", zxv_bind(service_socket, zxv_null()));
  u_set(service, "openURI", zxv_bind(service_open, zxv_null()));
  gdx_implement(service, "com.badlogic.gdx.Net");
  return service;
}

static zx_value interface_type(const char *name, int flags) {
  return gdx_register(zxv_object(), name, flags, NULL);
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { Input } from \"./game.c\";\n"
      "import type { HttpRequest, SocketHints, ServerSocketHints } from "
      "\"./records.c\";\n"
      "import type { HttpStatus } from \"./contracts.c\";\n"
      "import type { FileInput, FileOutput } from \"./files.c\";\n"
      "export interface HttpResponse { getResult(): number[]; getResultAsString(): "
      "string; getResultAsStream(): FileInput; getStatus(): HttpStatus; "
      "getHeader(name: string): any; getHeaders(): any; }\n"
      "export interface HttpResponseListener { handleHttpResponse(response: "
      "HttpResponse): void; failed(error: any): void; cancelled(): void; }\n"
      "export interface NetJavaImpl { sendHttpRequest(request: HttpRequest, listener: "
      "HttpResponseListener | null): void; cancelHttpRequest(request: HttpRequest): "
      "void; isHttpRequestPending(request: HttpRequest): boolean; }\n"
      "/** Requests run between frames, and the frame waits for the reply. */\n"
      "export declare const NetJavaImpl: { new (maxThreads?: number): NetJavaImpl; "
      "};\n"
      "export interface Socket { isConnected(): boolean; getInputStream(): FileInput; "
      "getOutputStream(): FileOutput; getRemoteAddress(): string; dispose(): void; }\n"
      "export interface ServerSocket { getProtocol(): any; accept(hints: SocketHints | "
      "null): Socket; dispose(): void; }\n"
      "/** Reaches the servers of the same program, at localhost. The second form "
      "takes "
      "an endpoint of ziran/tcpip. */\n"
      "export type NetJavaSocketImpl = Socket;\n"
      "export type NetJavaServerSocketImpl = ServerSocket;\n"
      "export declare const NetJavaSocketImpl: { new (protocol: any, host: string, "
      "port: number, hints: SocketHints | null): Socket; new (endpoint: number, hints: "
      "SocketHints | null): Socket; };\n"
      "export declare const NetJavaServerSocketImpl: { new (protocol: any, port: "
      "number, hints: ServerSocketHints | null): ServerSocket; new (protocol: any, "
      "host: string, port: number, hints: ServerSocketHints | null): ServerSocket; "
      "};\n"
      "export interface Net extends NetJavaImpl { newServerSocket(protocol: any, port: "
      "number, hints: ServerSocketHints | null): ServerSocket; "
      "newServerSocket(protocol: any, host: string, port: number, hints: "
      "ServerSocketHints | null): ServerSocket; newClientSocket(protocol: any, host: "
      "string, port: number, hints: SocketHints | null): Socket; openURI(uri: string): "
      "boolean; }\n"
      "export declare const Net: object;\n"
      "/** The network of the application, also Gdx.net. */\n"
      "export declare const net: Net;\n"
      "export declare const HttpResponse: object;\n"
      "export declare const HttpResponseListener: object;\n"
      "export declare const Socket: object;\n"
      "export declare const ServerSocket: object;\n"
      "export interface RemoteInputListener { onConnected(): void; onDisconnected(): "
      "void; }\n"
      "export declare const RemoteInputListener: object;\n"
      "export interface RemoteInput extends Input { readonly ips: string[]; getIPs(): "
      "string[]; isConnected(): boolean; run(): void; }\n"
      "export declare const RemoteInput: { DEFAULT_PORT: number; new (): RemoteInput; "
      "new (port: number, listener?: RemoteInputListener | null): RemoteInput; new "
      "(listener: RemoteInputListener): RemoteInput; };\n"
      "export interface RemoteSender { sendUpdate(): void; isConnected(): boolean; "
      "keyDown(key: number): boolean; keyUp(key: number): boolean; keyTyped(character: "
      "any): boolean; touchDown(x: number, y: number, pointer: number, button: "
      "number): boolean; touchUp(x: number, y: number, pointer: number, button: "
      "number): boolean; touchCancelled(x: number, y: number, pointer: number, button: "
      "number): boolean; touchDragged(x: number, y: number, pointer: number): boolean; "
      "mouseMoved(x: number, y: number): boolean; scrolled(x: number, y: number): "
      "boolean; }\n"
      "export declare const RemoteSender: { readonly KEY_DOWN: number; readonly "
      "KEY_UP: number; readonly KEY_TYPED: number; readonly TOUCH_DOWN: number; "
      "readonly TOUCH_UP: number; readonly TOUCH_DRAGGED: number; readonly ACCEL: "
      "number; readonly COMPASS: number; readonly SIZE: number; readonly GYRO: number; "
      "new (ip: string, port: number): RemoteSender; };\n"
      "export interface URLConnection { connect(): void; getURL(): any; "
      "getInputStream(): FileInput; getOutputStream(): FileOutput; getHeaderField("
      "which: string | number | null): string | null; getHeaderFieldKey(index: "
      "number): string | null; getHeaderFields(): any; getHeaderFieldInt(name: "
      "string, other: number): number; getContentLength(): number; "
      "getContentLengthLong(): number; getContentType(): string | null; "
      "getContentEncoding(): string | null; getRequestProperty(name: string): string "
      "| null; setRequestProperty(name: string, value: string): void; "
      "addRequestProperty(name: string, value: string): void; getDoInput(): boolean; "
      "setDoInput(on: boolean): void; getDoOutput(): boolean; setDoOutput(on: "
      "boolean): void; getUseCaches(): boolean; setUseCaches(on: boolean): void; "
      "getAllowUserInteraction(): boolean; setAllowUserInteraction(on: boolean): "
      "void; getIfModifiedSince(): number; setIfModifiedSince(time: number): void; "
      "getConnectTimeout(): number; setConnectTimeout(milliseconds: number): void; "
      "getReadTimeout(): number; setReadTimeout(milliseconds: number): void; }\n"
      "export declare const URLConnection: object;\n"
      "/** Sends its request when something asks for the reply, and waits for it. */\n"
      "export interface HttpURLConnection extends URLConnection { disconnect(): void; "
      "getRequestMethod(): string; setRequestMethod(method: string): void; "
      "getResponseCode(): number; getResponseMessage(): string | null; "
      "getErrorStream(): FileInput | null; getInstanceFollowRedirects(): boolean; "
      "setInstanceFollowRedirects(on: boolean): void; }\n"
      "export declare const HttpURLConnection: { new (url: unknown, make?: (address: "
      "string) => unknown): HttpURLConnection; readonly [status: string]: any; "
      "getFollowRedirects(): boolean; setFollowRedirects(on: boolean): void; };\n");
  zx_value services = zxv_import("./services.c", "services"), net = network_service(),
           held = zxv_object(), input = zxv_bind(remote_new, held),
           sender = zxv_bind(sender_new, zxv_null()),
           codes = zxv_import("./contracts.c", "RemoteSender");
  static const char *const kinds[] = {
      "KEY_DOWN",      "KEY_UP", "KEY_TYPED", "TOUCH_DOWN", "TOUCH_UP",
      "TOUCH_DRAGGED", "ACCEL",  "COMPASS",   "SIZE",       "GYRO"};
  for (int i = 0; i < u_count(kinds); i++) {
    u_set(sender, kinds[i], u_get(codes, kinds[i]));
  }
  u_set(held, "type", input);
  u_number(input, "DEFAULT_PORT", REMOTE_PORT);
  u_set(services, "net", net);
  int inner = GDX_MEMBER | GDX_STATIC;
  zxv_export("net", net);
  zxv_export("Net", interface_type("com.badlogic.gdx.Net", 0));
  zxv_export("HttpResponse",
             interface_type("com.badlogic.gdx.Net.HttpResponse", inner));
  zxv_export("HttpResponseListener",
             interface_type("com.badlogic.gdx.Net.HttpResponseListener", inner));
  zxv_export("Socket", interface_type("com.badlogic.gdx.net.Socket", 0));
  zxv_export("ServerSocket", interface_type("com.badlogic.gdx.net.ServerSocket", 0));
  zxv_export("NetJavaImpl", gdx_register(zxv_bind(http_client_new, zxv_null()),
                                         HTTP_CLIENT_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("NetJavaSocketImpl",
             gdx_register(zxv_bind(socket_new, zxv_null()), SOCKET_NAME, 0, NULL));
  zxv_export("NetJavaServerSocketImpl",
             gdx_register(zxv_bind(server_new, zxv_null()), SERVER_NAME, 0, NULL));
  zxv_export("RemoteInput", gdx_register(input, REMOTE_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("RemoteInputListener",
             interface_type(REMOTE_NAME ".RemoteInputListener", inner));
  zxv_export("RemoteSender", gdx_register(sender, SENDER_NAME, 0, NULL));
  zxv_export("URLConnection", interface_type(URL_CONNECTION_NAME, 0));
  zxv_export("HttpURLConnection", connection_type());
}
