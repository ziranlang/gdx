// Generated from the ZX01 image descriptor table.
export interface I18NBundle {
  get: (arg0: string) => string;
  format: (arg0: string, ...arg1: any[]) => string;
  getLocale: () => Locale;
  keys: () => Set<string>;
  debug: (arg0: string) => void;
}

export interface Locale {
  getLanguage: () => string;
  getCountry: () => string;
  getVariant: () => string;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
}

export declare const I18NBundle: {
  new (): I18NBundle;
  createBundle: (arg0: any, arg1?: Locale | string, arg2?: string) => I18NBundle;
  getSimpleFormatter: () => boolean;
  setSimpleFormatter: (arg0: boolean) => void;
  getExceptionOnMissingKey: () => boolean;
  setExceptionOnMissingKey: (arg0: boolean) => void;
};
export declare const Locale: {
  new (arg0: string, arg1?: string, arg2?: string): Locale;
  readonly ROOT: Locale;
  getDefault: () => Locale;
  setDefault: (arg0: Locale) => void;
};
