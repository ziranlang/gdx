// Generated from the ZX01 image descriptor table.
export interface PluggableGroupStrategy {
  getGroupShader: (arg0: number) => any;
  decideGroup: (arg0: any) => number;
  beforeGroup: (arg0: number, arg1: any) => void;
  afterGroup: (arg0: number) => void;
  beforeGroups: () => void;
  afterGroups: () => void;
  plugIn: (arg0: GroupPlug, arg1: number) => void;
  unPlug: (arg0: number) => GroupPlug;
}

export interface GroupPlug {
  beforeGroup: (arg0: any) => void;
  afterGroup: () => void;
}

export interface SimpleOrthoGroupStrategy {
  getGroupShader: (arg0: number) => any;
  decideGroup: (arg0: any) => number;
  beforeGroup: (arg0: number, arg1: any) => void;
  afterGroup: (arg0: number) => void;
  beforeGroups: () => void;
  afterGroups: () => void;
}

export interface DecalOrder {
  compare: (arg0: any, arg1: any) => number;
}

export interface CameraGroupStrategy {
  getGroupShader: (arg0: number) => any;
  decideGroup: (arg0: any) => number;
  beforeGroup: (arg0: number, arg1: any) => void;
  afterGroup: (arg0: number) => void;
  beforeGroups: () => void;
  afterGroups: () => void;
  setCamera: (arg0: any) => void;
  getCamera: () => any;
  dispose: () => void;
}

export interface GroupStrategy {
  getGroupShader: (arg0: number) => any;
  decideGroup: (arg0: any) => number;
  beforeGroup: (arg0: number, arg1: any) => void;
  afterGroup: (arg0: number) => void;
  beforeGroups: () => void;
  afterGroups: () => void;
}

export interface DecalBatch {
  setGroupStrategy: (arg0: GroupStrategy) => void;
  initialize: (arg0: number) => void;
  getSize: () => number;
  add: (arg0: any) => void;
  flush: () => void;
  dispose: () => void;
}

export declare const PluggableGroupStrategy: { new (): PluggableGroupStrategy };
export declare const SimpleOrthoGroupStrategy: { new (): SimpleOrthoGroupStrategy };
export declare const CameraGroupStrategy: {
  new (arg0: any, arg1?: DecalOrder): CameraGroupStrategy;
};
export declare const GroupPlug: object;
export declare const GroupStrategy: object;
export declare const DecalBatch: {
  new (arg0: GroupStrategy): DecalBatch;
  new (arg0: number, arg1: GroupStrategy): DecalBatch;
};
