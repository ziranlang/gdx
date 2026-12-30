// Generated from the ZX01 image descriptor table.
export interface ParticleSystem {
  add: (arg0: ParticleEffect | ParticleBatch) => void;
  remove: (arg0: ParticleEffect) => void;
  removeAll: () => void;
  update: (arg0?: number) => void;
  updateAndDraw: (arg0?: number) => void;
  begin: () => void;
  draw: () => void;
  end: () => void;
  getRenderables: (arg0: any, arg1: any) => void;
  getBatches: () => any;
}

export interface ParticleEffect {
  init: () => void;
  start: () => void;
  end: () => void;
  reset: () => void;
  update: (arg0?: number) => void;
  draw: () => void;
  isComplete: () => boolean;
  setTransform: (arg0: any) => void;
  rotate: ((arg0: any) => void) & ((arg0: any, arg1: number) => void);
  translate: (arg0: any) => void;
  scale: ((arg0: number, arg1: number, arg2: number) => void) & ((arg0: any) => void);
  getControllers: () => any;
  findController: (arg0: string | null) => ParticleController | null;
  dispose: () => void;
  getBoundingBox: () => any;
  setBatch: (arg0: any) => void;
  copy: () => ParticleEffect;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1: any) => void;
}

export interface ParticleController {
  name: string | null;
  emitter: any;
  influencers: any;
  renderer: any;
  particles: any;
  particleChannels: any | null;
  transform: any;
  scale: any & ((arg0: number | any, arg1?: number, arg2?: number) => void);
  deltaTime: number;
  deltaTimeSqr: number;
  setTransform: ((arg0: any) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => void);
  rotate: ((arg0: any) => void) & ((arg0: any, arg1: number) => void);
  translate: (arg0: any) => void;
  setTranslation: (arg0: any) => void;
  mul: (arg0: any) => void;
  getTransform: (arg0: any) => void;
  isComplete: () => boolean;
  init: () => void;
  start: () => void;
  reset: () => void;
  end: () => void;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: (arg0?: number) => void;
  draw: () => void;
  copy: () => ParticleController;
  dispose: () => void;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1: any) => void;
  getBoundingBox: () => any;
  findInfluencer: (arg0: unknown) => any;
  removeInfluencer: (arg0: unknown) => void;
  replaceInfluencer: (arg0: unknown, arg1: unknown) => boolean;
}

export interface ParticleBatch {
  begin: () => void;
  draw: (arg0: any) => void;
  end: () => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  getRenderables: (arg0: any, arg1: any) => void;
}

export interface Config {
  useGPU: boolean;
  mode: any;
}

export interface ModelInstanceParticleBatch {
  begin: () => void;
  draw: (arg0: any) => void;
  end: () => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  getRenderables: (arg0: any, arg1: any) => void;
  getBufferedCount: () => number;
}

export interface ParticleControllerInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  templates: any;
}

export interface ControllerCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  templates: any;
  copy: () => ControllerCopy;
}

export interface ModelInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  models: any;
}

export interface ModelCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  models: any;
  copy: () => ModelCopy;
}

export interface RegionInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  regions: any;
  atlasName: string | null;
  setAtlasName: (arg0: string | null) => void;
  add: (...arg0: unknown[]) => void;
  clear: () => void;
}

export interface RegionCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  regions: any;
  atlasName: string | null;
  setAtlasName: (arg0: string | null) => void;
  add: (...arg0: unknown[]) => void;
  clear: () => void;
  copy: () => RegionCopy;
}

export interface AspectTextureRegion {
  u: number;
  v: number;
  u2: number;
  v2: number;
  halfInvAspectRatio: number;
  imageName: string | null;
  set: (arg0: unknown) => void;
  updateUV: (arg0: unknown) => void;
}

export interface DynamicsModifier {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
}

export interface ModifierCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
  copy: () => ModifierCopy;
}

export interface Strength {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
  strengthValue: any;
}

export interface Angular {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
  strengthValue: any;
  thetaValue: any;
  phiValue: any;
}

export interface StrengthCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
  strengthValue: any;
  copy: () => StrengthCopy;
}

export interface AngularCopy {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  isGlobal: boolean;
  strengthValue: any;
  thetaValue: any;
  phiValue: any;
  copy: () => AngularCopy;
}

export interface Influencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
}

export interface RandomColors {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  copy: () => RandomColors;
}

export interface SingleColors {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  alphaValue: any;
  colorValue: any;
  copy: () => SingleColors;
}

export interface ParticleControllerControllerRenderer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  batch: any;
  renderData: any;
  setBatch: (arg0: unknown) => boolean;
  isCompatible: (arg0: unknown) => boolean;
  copy: () => ParticleControllerControllerRenderer;
}

export interface ModelInstanceRenderer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  batch: any;
  renderData: any;
  setBatch: (arg0: unknown) => boolean;
  isCompatible: (arg0: unknown) => boolean;
  copy: () => ModelInstanceRenderer;
}

export interface PointSpriteRenderer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  batch: any;
  renderData: any;
  setBatch: (arg0: unknown) => boolean;
  isCompatible: (arg0: unknown) => boolean;
  copy: () => PointSpriteRenderer;
}

export interface BillboardRenderer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  batch: any;
  renderData: any;
  setBatch: (arg0: unknown) => boolean;
  isCompatible: (arg0: unknown) => boolean;
  copy: () => BillboardRenderer;
}

export interface ParticleControllerFinalizerInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  copy: () => ParticleControllerFinalizerInfluencer;
}

export interface DynamicsInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  velocities: any;
  copy: () => DynamicsInfluencer;
}

export interface SpawnInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  spawnShapeValue: any;
  copy: () => SpawnInfluencer;
}

export interface ScaleInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  value: any;
  copy: () => ScaleInfluencer;
}

export interface SimpleInfluencer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  value: any;
}

export interface RegularEmitter {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  minParticleCount: number;
  maxParticleCount: number;
  percent: number;
  isComplete: () => boolean;
  getMinParticleCount: () => number;
  setMinParticleCount: (arg0: number) => void;
  getMaxParticleCount: () => number;
  setMaxParticleCount: (arg0: number) => void;
  setParticleCount: (arg0: number, arg1: number) => void;
  delayValue: any;
  durationValue: any;
  lifeOffsetValue: any;
  lifeValue: any;
  emissionValue: any;
  getLife: () => any;
  getEmission: () => any;
  getDuration: () => any;
  getDelay: () => any;
  getLifeOffset: () => any;
  isContinuous: () => boolean;
  setContinuous: (arg0: boolean) => void;
  getEmissionMode: () => any;
  setEmissionMode: (arg0: any) => void;
  getPercentComplete: () => number;
  copy: () => RegularEmitter;
}

export interface Emitter {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  minParticleCount: number;
  maxParticleCount: number;
  percent: number;
  isComplete: () => boolean;
  getMinParticleCount: () => number;
  setMinParticleCount: (arg0: number) => void;
  getMaxParticleCount: () => number;
  setMaxParticleCount: (arg0: number) => void;
  setParticleCount: (arg0: number, arg1: number) => void;
}

export interface ParticleControllerComponent {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
}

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

export interface ParticleControllerRenderer {
  controller: any;
  activateParticles: (arg0: number, arg1: number) => void;
  killParticles: (arg0: number, arg1: number) => void;
  update: () => void;
  init: () => void;
  start: () => void;
  end: () => void;
  dispose: () => void;
  allocateChannels: () => void;
  set: (arg0: any) => void;
  save: (arg0: unknown, arg1: unknown) => void;
  load: (arg0: unknown, arg1: unknown) => void;
  write: (arg0: unknown) => void;
  read: (arg0: unknown, arg1: unknown) => void;
  batch: any;
  renderData: any;
  setBatch: (arg0: unknown) => boolean;
  isCompatible: (arg0: unknown) => boolean;
}

export declare const ParticleSystem: {
  new (): ParticleSystem;
  get: () => ParticleSystem;
};
export declare const ParticleEffect: {
  new (arg0: ParticleEffect): ParticleEffect;
  new (arg0: ParticleController[]): ParticleEffect;
  new (...arg0: ParticleController[]): ParticleEffect;
};
export declare const ParticleController: {
  new (): ParticleController;
  new (
    arg0: string | null,
    arg1: unknown,
    arg2: unknown,
    arg3: unknown[]
  ): ParticleController;
  new (
    arg0: string | null,
    arg1: unknown,
    arg2: unknown,
    ...arg3: unknown[]
  ): ParticleController;
};
export declare const Config: { new (arg0?: boolean, arg1?: unknown): Config };
export declare const ModelInstanceParticleBatch: { new (): ModelInstanceParticleBatch };
export declare const ParticleBatch: {};
export declare const ParticleControllerInfluencer: {
  new (...arg0: unknown[]): ParticleControllerInfluencer;
  readonly Single: { new (...arg0: unknown[]): ControllerCopy };
  readonly Random: { new (...arg0: unknown[]): ControllerCopy };
};
export declare const ModelInfluencer: {
  new (...arg0: unknown[]): ModelInfluencer;
  readonly Single: { new (...arg0: unknown[]): ModelCopy };
  readonly Random: { new (...arg0: unknown[]): ModelCopy };
};
export declare const RegionInfluencer: {
  new (...arg0: unknown[]): RegionInfluencer;
  readonly Single: { new (arg0?: unknown): RegionCopy };
  readonly Random: { new (arg0?: unknown): RegionCopy };
  readonly Animated: { new (arg0?: unknown): RegionCopy };
  readonly AspectTextureRegion: { new (arg0?: unknown): AspectTextureRegion };
};
export declare const DynamicsModifier: {
  new (arg0?: DynamicsModifier): DynamicsModifier;
  readonly FaceDirection: { new (arg0?: ModifierCopy): ModifierCopy };
  readonly Strength: { new (arg0?: Strength): Strength };
  readonly Angular: { new (arg0?: Angular): Angular };
  readonly Rotational2D: { new (arg0?: StrengthCopy): StrengthCopy };
  readonly CentripetalAcceleration: { new (arg0?: StrengthCopy): StrengthCopy };
  readonly BrownianAcceleration: { new (arg0?: StrengthCopy): StrengthCopy };
  readonly Rotational3D: { new (arg0?: AngularCopy): AngularCopy };
  readonly PolarAcceleration: { new (arg0?: AngularCopy): AngularCopy };
  readonly TangentialAcceleration: { new (arg0?: AngularCopy): AngularCopy };
};
export declare const ColorInfluencer: {
  new (): Influencer;
  readonly Random: { new (): RandomColors };
  readonly Single: { new (arg0?: SingleColors): SingleColors };
};
export declare const ParticleControllerControllerRenderer: {
  new (): ParticleControllerControllerRenderer;
};
export declare const ModelInstanceRenderer: {
  new (arg0?: unknown): ModelInstanceRenderer;
};
export declare const PointSpriteRenderer: { new (arg0?: unknown): PointSpriteRenderer };
export declare const BillboardRenderer: { new (arg0?: unknown): BillboardRenderer };
export declare const ParticleControllerRenderer: {};
export declare const ParticleControllerFinalizerInfluencer: {
  new (): ParticleControllerFinalizerInfluencer;
};
export declare const DynamicsInfluencer: {
  new (arg0: DynamicsInfluencer): DynamicsInfluencer;
  new (arg0: DynamicsModifier[]): DynamicsInfluencer;
  new (...arg0: DynamicsModifier[]): DynamicsInfluencer;
};
export declare const SpawnInfluencer: {
  new (arg0?: any | SpawnInfluencer): SpawnInfluencer;
};
export declare const ScaleInfluencer: { new (arg0?: ScaleInfluencer): ScaleInfluencer };
export declare const SimpleInfluencer: {
  new (arg0?: SimpleInfluencer): SimpleInfluencer;
};
export declare const Influencer: { new (): Influencer };
export declare const RegularEmitter: { new (arg0?: RegularEmitter): RegularEmitter };
export declare const Emitter: { new (arg0?: Emitter): Emitter };
export declare const ParticleControllerComponent: {
  new (): ParticleControllerComponent;
};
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
