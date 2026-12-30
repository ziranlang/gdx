// Generated from the ZX01 image descriptor table.
export interface ModelInstanceControllerRenderData {
  controller: any;
  positionChannel: any;
  modelInstanceChannel: any;
  colorChannel: any;
  scaleChannel: any;
  rotationChannel: any;
}

export interface PointSpriteControllerRenderData {
  controller: any;
  positionChannel: any;
  regionChannel: any;
  colorChannel: any;
  scaleChannel: any;
  rotationChannel: any;
}

export interface BillboardControllerRenderData {
  controller: any;
  positionChannel: any;
  regionChannel: any;
  colorChannel: any;
  scaleChannel: any;
  rotationChannel: any;
}

export interface ParticleSorter {
  setCamera: (arg0: unknown) => void;
  ensureCapacity: (arg0: number) => void;
  sort: (arg0: unknown) => number[];
}

export interface DistanceSorter {
  setCamera: (arg0: unknown) => void;
  ensureCapacity: (arg0: number) => void;
  sort: (arg0: unknown) => number[];
  qsort: (arg0: number, arg1: number) => void;
}

export interface ParallelArray {
  capacity: number;
  size: number;
  addChannel: ((arg0: { id: number; count: number }) => Channel) &
    ((arg0: { id: number; count: number }, arg1: ChannelInitializer | null) => Channel);
  getChannel: (arg0: { id: number }) => Channel | null;
  removeArray: (arg0: number) => void;
  addElement: (...arg0: unknown[]) => void;
  removeElement: (arg0: number) => void;
  clear: () => void;
  setCapacity: (arg0: number) => void;
}

export interface Channel {
  id: number;
  strideSize: number;
  data: any[];
  add: (arg0: number, ...arg1: unknown[]) => void;
  swap: (arg0: number, arg1: number) => void;
  setCapacity: (arg0: number) => void;
}

export interface ChannelInitializer {
  init: (arg0: any) => void;
}

export interface ChannelDescriptor {
  id: number;
  type: unknown;
  arraySupplier: ArrayMaker | ((arg0: number) => unknown[]) | null;
  count: number;
}

export interface ArrayMaker {
  get: (arg0: number) => unknown[];
}

export interface FloatChannel {
  id: number;
  strideSize: number;
  data: any[];
  add: (arg0: number, ...arg1: unknown[]) => void;
  swap: (arg0: number, arg1: number) => void;
  setCapacity: (arg0: number) => void;
}

export interface IntChannel {
  id: number;
  strideSize: number;
  data: any[];
  add: (arg0: number, ...arg1: unknown[]) => void;
  swap: (arg0: number, arg1: number) => void;
  setCapacity: (arg0: number) => void;
}

export interface ObjectChannel {
  id: number;
  strideSize: number;
  data: any[];
  add: (arg0: number, ...arg1: unknown[]) => void;
  swap: (arg0: number, arg1: number) => void;
  setCapacity: (arg0: number) => void;
}

export interface ParticleControllerRenderData {
  controller: any;
  positionChannel: any;
}

export declare const ModelInstanceControllerRenderData: {
  new (): ModelInstanceControllerRenderData;
};
export declare const PointSpriteControllerRenderData: {
  new (): PointSpriteControllerRenderData;
};
export declare const BillboardControllerRenderData: {
  new (): BillboardControllerRenderData;
};
export declare const ParticleControllerRenderData: {};
export declare const ParticleSorter: {
  readonly None: { new (): ParticleSorter };
  readonly Distance: { new (): DistanceSorter };
};
export declare const ParallelArray: {
  new (arg0: number): ParallelArray;
  readonly Channel: {};
  readonly ChannelInitializer: {};
  readonly ChannelDescriptor: {
    new (arg0: number, arg1: unknown, arg2: number): ChannelDescriptor;
  };
  readonly FloatChannel: {
    new (arg0: ParallelArray, arg1: number, arg2: number, arg3: number): FloatChannel;
  };
  readonly IntChannel: {
    new (arg0: ParallelArray, arg1: number, arg2: number, arg3: number): IntChannel;
  };
  readonly ObjectChannel: {
    new (
      arg0: ParallelArray,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: unknown
    ): ObjectChannel;
  };
};
