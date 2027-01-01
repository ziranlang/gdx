// Generated from the ZX01 image descriptor table.
export interface RemoteSender {
  sendUpdate: () => void;
  isConnected: () => boolean;
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: any) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
}

export type RemoteInput = any & {
  readonly ips: string[];
  getIPs: () => string[];
  isConnected: () => boolean;
  run: () => void;
};

export interface RemoteInputListener {
  onConnected: () => void;
  onDisconnected: () => void;
}

export interface ServerSocket {
  getProtocol: () => any;
  accept: (arg0: any | null) => Socket;
  dispose: () => void;
}

export interface Socket {
  isConnected: () => boolean;
  getInputStream: () => any;
  getOutputStream: () => any;
  getRemoteAddress: () => string;
  dispose: () => void;
}

export interface NetJavaImpl {
  sendHttpRequest: (arg0: any, arg1: HttpResponseListener | null) => void;
  cancelHttpRequest: (arg0: any) => void;
  isHttpRequestPending: (arg0: any) => boolean;
}

export interface HttpResponseListener {
  handleHttpResponse: (arg0: HttpResponse) => void;
  failed: (arg0: any) => void;
  cancelled: () => void;
}

export interface HttpResponse {
  getResult: () => number[];
  getResultAsString: () => string;
  getResultAsStream: () => any;
  getStatus: () => any;
  getHeader: (arg0: string) => any;
  getHeaders: () => any;
}

export interface Net {
  sendHttpRequest: (arg0: any, arg1: HttpResponseListener | null) => void;
  cancelHttpRequest: (arg0: any) => void;
  isHttpRequestPending: (arg0: any) => boolean;
  newServerSocket: ((arg0: any, arg1: number, arg2: any | null) => ServerSocket) &
    ((arg0: any, arg1: string, arg2: number, arg3: any | null) => ServerSocket);
  newClientSocket: (arg0: any, arg1: string, arg2: number, arg3: any | null) => Socket;
  openURI: (arg0: string) => boolean;
}

export type NetJavaSocketImpl = Socket;
export type NetJavaServerSocketImpl = ServerSocket;
export declare const RemoteSender: {
  new (arg0: string, arg1: number): RemoteSender;
  readonly KEY_DOWN: number;
  readonly KEY_UP: number;
  readonly KEY_TYPED: number;
  readonly TOUCH_DOWN: number;
  readonly TOUCH_UP: number;
  readonly TOUCH_DRAGGED: number;
  readonly ACCEL: number;
  readonly COMPASS: number;
  readonly SIZE: number;
  readonly GYRO: number;
};
export declare const RemoteInputListener: object;
export declare const RemoteInput: {
  new (): RemoteInput;
  new (arg0: number, arg1?: RemoteInputListener | null): RemoteInput;
  new (arg0: RemoteInputListener): RemoteInput;
  DEFAULT_PORT: number;
};
export declare const NetJavaServerSocketImpl: {
  new (arg0: any, arg1: number, arg2: any | null): ServerSocket;
  new (arg0: any, arg1: string, arg2: number, arg3: any | null): ServerSocket;
};
export declare const NetJavaSocketImpl: {
  new (arg0: any, arg1: string, arg2: number, arg3: any | null): Socket;
  new (arg0: number, arg1: any | null): Socket;
};
export declare const NetJavaImpl: { new (arg0?: number): NetJavaImpl };
export declare const ServerSocket: object;
export declare const Socket: object;
export declare const HttpResponseListener: object;
export declare const HttpResponse: object;
export declare const Net: object;
export declare const net: Net;
