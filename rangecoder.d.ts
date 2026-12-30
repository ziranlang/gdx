// Generated from the ZX01 image descriptor table.
export interface BitTreeDecoder {
  Init: () => void;
  Decode: (arg0: Decoder) => number;
  ReverseDecode: (arg0: Decoder) => number;
}

export interface Decoder {
  SetStream: (arg0: unknown) => void;
  ReleaseStream: () => void;
  Init: () => void;
  DecodeDirectBits: (arg0: number) => number;
  DecodeBit: (arg0: number[], arg1: number) => number;
}

export interface BitTreeEncoder {
  Init: () => void;
  Encode: (arg0: Encoder, arg1: number) => void;
  ReverseEncode: (arg0: Encoder, arg1: number) => void;
  GetPrice: (arg0: number) => number;
  ReverseGetPrice: (arg0: number) => number;
}

export interface Encoder {
  SetStream: (arg0: unknown) => void;
  ReleaseStream: () => void;
  Init: () => void;
  FlushData: () => void;
  FlushStream: () => void;
  ShiftLow: () => void;
  EncodeDirectBits: (arg0: number, arg1: number) => void;
  GetProcessedSizeAdd: () => number;
  Encode: (arg0: number[], arg1: number, arg2: number) => void;
}

export declare const BitTreeDecoder: {
  new (arg0: number): BitTreeDecoder;
  ReverseDecode: (arg0: number[], arg1: number, arg2: Decoder, arg3: number) => number;
};
export declare const BitTreeEncoder: {
  new (arg0: number): BitTreeEncoder;
  ReverseEncode: (
    arg0: number[],
    arg1: number,
    arg2: Encoder,
    arg3: number,
    arg4: number
  ) => void;
  ReverseGetPrice: (arg0: number[], arg1: number, arg2: number, arg3: number) => number;
};
export declare const Decoder: {
  new (): Decoder;
  InitBitModels: (arg0: number[]) => void;
};
export declare const Encoder: {
  new (): Encoder;
  readonly kNumBitPriceShiftBits: number;
  InitBitModels: (arg0: number[]) => void;
  GetPrice: (arg0: number, arg1: number) => number;
  GetPrice0: (arg0: number) => number;
  GetPrice1: (arg0: number) => number;
};
