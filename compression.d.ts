// Generated from the ZX01 image descriptor table.
export interface Decoder {
  Code: (arg0: unknown, arg1: unknown, arg2: number) => boolean;
  SetDecoderProperties: (arg0: number[]) => boolean;
}

export interface Encoder {
  Code: (
    arg0: unknown,
    arg1: unknown,
    arg2: number,
    arg3: number,
    arg4: ICodeProgress | null
  ) => void;
  CodeOneBlock: (arg0: number[], arg1: number[], arg2: boolean[]) => void;
  SetAlgorithm: (arg0: number) => boolean;
  SetDictionarySize: (arg0: number) => boolean;
  SetEndMarkerMode: (arg0: boolean) => void;
  SetLcLpPb: (arg0: number, arg1: number, arg2: number) => boolean;
  SetMatchFinder: (arg0: number) => boolean;
  SetNumFastBytes: (arg0: number) => boolean;
  WriteCoderProperties: (arg0: unknown) => void;
}

export interface ICodeProgress {
  SetProgress: (arg0: number, arg1: number) => void;
}

export interface OutWindow {
  Create: (arg0: number) => void;
  SetStream: (arg0: unknown) => void;
  ReleaseStream: () => void;
  Init: (arg0: boolean) => void;
  Flush: () => void;
  CopyBlock: (arg0: number, arg1: number) => void;
  PutByte: (arg0: number) => void;
  GetByte: (arg0: number) => number;
}

export interface BinTree {
  _bufferBase: number[];
  _bufferOffset: number;
  _blockSize: number;
  _pos: number;
  _streamPos: number;
  SetType: (arg0: number) => void;
  Init: () => void;
  MovePos: () => void;
  Create: ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean) &
    ((arg0: number, arg1: number, arg2: number) => void);
  GetMatches: (arg0: number[]) => number;
  Skip: (arg0: number) => void;
  SetCutValue: (arg0: number) => void;
  SetStream: (arg0: unknown) => void;
  ReleaseStream: () => void;
  GetIndexByte: (arg0: number) => number;
  GetMatchLen: (arg0: number, arg1: number, arg2: number) => number;
  GetNumAvailableBytes: () => number;
  ReduceOffsets: (arg0: number) => void;
  MoveBlock: () => void;
  ReadBlock: () => void;
}

export interface InWindow {
  _bufferBase: number[];
  _bufferOffset: number;
  _blockSize: number;
  _pos: number;
  _streamPos: number;
  MoveBlock: () => void;
  ReadBlock: () => void;
  Create: (arg0: number, arg1: number, arg2: number) => void;
  SetStream: (arg0: unknown) => void;
  ReleaseStream: () => void;
  Init: () => void;
  MovePos: () => void;
  GetIndexByte: (arg0: number) => number;
  GetMatchLen: (arg0: number, arg1: number, arg2: number) => number;
  GetNumAvailableBytes: () => number;
  ReduceOffsets: (arg0: number) => void;
}

export interface Lzma {}

export interface ByteInput {
  read: (() => number) & ((arg0: number[], arg1: number, arg2: number) => number);
}

export interface ByteOutput {
  write: ((arg0: number) => void) &
    ((arg0: number[], arg1: number, arg2: number) => void);
  flush: () => void;
}

export declare const Decoder: { new (): Decoder };
export declare const Encoder: {
  new (): Encoder;
  readonly EMatchFinderTypeBT2: number;
  readonly EMatchFinderTypeBT4: number;
  readonly kNumLenSpecSymbols: number;
  readonly kPropSize: number;
};
export declare const OutWindow: { new (): OutWindow };
export declare const BinTree: { new (): BinTree };
export declare const InWindow: { new (): InWindow };
export declare const ICodeProgress: {};
export declare const Lzma: {
  new (): Lzma;
  compress: (arg0: unknown, arg1: unknown) => void;
  decompress: (arg0: unknown, arg1: unknown) => void;
};
