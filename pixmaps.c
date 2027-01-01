#include <string.h>
#include "value.h"
#include "long_value.h"
#include "type_registry.h"

static zx_value services;

#include "texture_groups.h"
#include "gl_version.h"

/* Images in memory, the files that hold them, and the ways in which a texture takes
 * its image from them. */
static void zx_module_init(void) {
  zxv_type_source("export type MipMapGenerator = object;\n"
                  "export type Type = GLVersionType;\n"
                  "import type { ByteBuffer, FloatBuffer } from \"./buffers.c\";\n"
                  "import type { FileHandle } from \"./files.c\";\n"
                  "import type { Format, Blending, Filter, TextureDataType, "
                  "CubemapSide, ApplicationType } from \"./contracts.c\";\n"
                  "export interface PixmapColor { r: number; g: number; b: number; "
                  "a: number; }\n"
                  "export interface ByteInput { read(target: number[]): number; }\n"
                  "export interface ByteOutput { write(bytes: number[]): void; "
                  "flush(): void; }\n"
                  "/** The pixel memory under a Pixmap. Colors are RGBA8888 numbers. "
                  "*/\n"
                  "export interface Gdx2DPixmap { dispose(): void; clear(color: "
                  "number): void; setPixel(x: number, y: number, color: number): "
                  "void; getPixel(x: number, y: number): number; drawLine(x: number, "
                  "y: number, x2: number, y2: number, color: number): void; "
                  "drawRect(x: number, y: number, width: number, height: number, "
                  "color: number): void; drawCircle(x: number, y: number, radius: "
                  "number, color: number): void; fillRect(x: number, y: number, "
                  "width: number, height: number, color: number): void; "
                  "fillCircle(x: number, y: number, radius: number, color: number): "
                  "void; fillTriangle(x1: number, y1: number, x2: number, y2: "
                  "number, x3: number, y3: number, color: number): void; "
                  "drawPixmap(source: Gdx2DPixmap, sourceX: number, sourceY: number, "
                  "x: number, y: number, width: number, height: number): void; "
                  "drawPixmap(source: Gdx2DPixmap, sourceX: number, sourceY: number, "
                  "sourceWidth: number, sourceHeight: number, x: number, y: number, "
                  "width: number, height: number): void; setBlend(blend: number): "
                  "void; setScale(scale: number): void; getPixels(): ByteBuffer; "
                  "getHeight(): number; getWidth(): number; getFormat(): number; "
                  "getGLInternalFormat(): number; getGLFormat(): number; "
                  "getGLType(): number; getFormatString(): string; }\n"
                  "export declare const Gdx2DPixmap: { new(width: number, height: "
                  "number, format: number): Gdx2DPixmap; new(bytes: number[], "
                  "offset: number, length: number, format: number): Gdx2DPixmap; "
                  "new(bytes: ByteBuffer, offset: number, length: number, format: "
                  "number): Gdx2DPixmap; new(input: ByteInput, format: number): "
                  "Gdx2DPixmap; new(pixels: ByteBuffer, native: number[]): "
                  "Gdx2DPixmap; newPixmap(width: number, height: number, format: "
                  "number): Gdx2DPixmap; newPixmap(input: ByteInput, format: "
                  "number): Gdx2DPixmap; getFailureReason(): string | null; "
                  "toGlFormat(format: number): number; toGlType(format: number): "
                  "number; readonly GDX2D_FORMAT_ALPHA: number; readonly "
                  "GDX2D_FORMAT_LUMINANCE_ALPHA: number; readonly "
                  "GDX2D_FORMAT_RGB888: number; readonly GDX2D_FORMAT_RGBA8888: "
                  "number; readonly GDX2D_FORMAT_RGB565: number; readonly "
                  "GDX2D_FORMAT_RGBA4444: number; readonly GDX2D_SCALE_NEAREST: "
                  "number; readonly GDX2D_SCALE_LINEAR: number; readonly "
                  "GDX2D_BLEND_NONE: number; readonly GDX2D_BLEND_SRC_OVER: number; "
                  "};\n"
                  "export interface Pixmap { setBlending(blending: Blending): void; "
                  "setFilter(filter: Filter): void; setColor(color: number | "
                  "PixmapColor): void; setColor(r: number, g: number, b: number, a: "
                  "number): void; fill(): void; drawLine(x: number, y: number, x2: "
                  "number, y2: number): void; drawRectangle(x: number, y: number, "
                  "width: number, height: number): void; drawPixmap(pixmap: Pixmap, "
                  "x: number, y: number): void; drawPixmap(pixmap: Pixmap, x: "
                  "number, y: number, sourceX: number, sourceY: number, width: "
                  "number, height: number): void; drawPixmap(pixmap: Pixmap, "
                  "sourceX: number, sourceY: number, sourceWidth: number, "
                  "sourceHeight: number, x: number, y: number, width: number, "
                  "height: number): void; fillRectangle(x: number, y: number, width: "
                  "number, height: number): void; drawCircle(x: number, y: number, "
                  "radius: number): void; fillCircle(x: number, y: number, radius: "
                  "number): void; fillTriangle(x1: number, y1: number, x2: number, "
                  "y2: number, x3: number, y3: number): void; getPixel(x: number, y: "
                  "number): number; getWidth(): number; getHeight(): number; "
                  "dispose(): void; isDisposed(): boolean; drawPixel(x: number, y: "
                  "number, color?: number): void; getGLFormat(): number; "
                  "getGLInternalFormat(): number; getGLType(): number; getPixels(): "
                  "ByteBuffer; setPixels(pixels: ByteBuffer): void; getFormat(): "
                  "Format; getBlending(): Blending; getFilter(): Filter; }\n"
                  "export interface DownloadPixmapResponseListener { "
                  "downloadComplete(pixmap: Pixmap): void; downloadFailed(error: "
                  "any): void; }\n"
                  "export declare const DownloadPixmapResponseListener: object;\n"
                  "export declare const Pixmap: { new(width: number, height: number, "
                  "format: Format): Pixmap; new(bytes: number[], offset: number, "
                  "length: number): Pixmap; new(bytes: ByteBuffer, offset: number, "
                  "length: number): Pixmap; new(bytes: ByteBuffer): Pixmap; "
                  "new(pixmap: Gdx2DPixmap): Pixmap; new(file: FileHandle): Pixmap; "
                  "createFromFrameBuffer(x: number, y: number, width: number, "
                  "height: number): Pixmap; downloadFromUrl(url: string, listener: "
                  "DownloadPixmapResponseListener): void; };\n"
                  "export interface PNG { setFlipY(flip: boolean): void; "
                  "setCompression(level: number): void; write(file: FileHandle, "
                  "pixmap: Pixmap): void; write(output: ByteOutput, pixmap: Pixmap): "
                  "void; dispose(): void; }\n"
                  "export declare const PNG: { new(size?: number): PNG; };\n"
                  "export interface PixmapIO {}\n"
                  "export declare const PixmapIO: { new(): PixmapIO; readCIM(file: "
                  "FileHandle): Pixmap; writeCIM(file: FileHandle, pixmap: Pixmap): "
                  "void; writePNG(file: FileHandle, pixmap: Pixmap, compression?: "
                  "number, flipY?: boolean): void; readonly PNG: { new(size?: "
                  "number): PNG; }; };\n"
                  "/** Where a texture gets its image. */\n"
                  "export interface TextureData { isPrepared(): boolean; prepare(): "
                  "void; consumePixmap(): Pixmap; disposePixmap(): boolean; "
                  "consumeCustomData(target: number): void; getWidth(): number; "
                  "getHeight(): number; getFormat(): Format; useMipMaps(): boolean; "
                  "isManaged(): boolean; getType(): TextureDataType; }\n"
                  "export interface SourceFactory {}\n"
                  "export declare const SourceFactory: { new(): SourceFactory; "
                  "loadFromFile(file: FileHandle | null, useMipMaps: boolean): "
                  "TextureData; loadFromFile(file: FileHandle | null, format: Format "
                  "| null, useMipMaps: boolean): TextureData; };\n"
                  "export declare const TextureData: { readonly Factory: { new(): "
                  "SourceFactory; loadFromFile(file: FileHandle | null, useMipMaps: "
                  "boolean): TextureData; loadFromFile(file: FileHandle | null, "
                  "format: Format | null, useMipMaps: boolean): TextureData; }; };\n"
                  "export interface PixmapTextureData extends TextureData {}\n"
                  "export declare const PixmapTextureData: { new(pixmap: Pixmap, "
                  "format: Format | null, useMipMaps: boolean, disposePixmap: "
                  "boolean, managed?: boolean): PixmapTextureData; };\n"
                  "export interface FileTextureData extends TextureData { "
                  "getFileHandle(): FileHandle; toString(): string; }\n"
                  "export declare const FileTextureData: { new(file: FileHandle | "
                  "null, pixmap: Pixmap | null, format: Format | null, useMipMaps: "
                  "boolean): FileTextureData; };\n"
                  "export interface FloatTextureData extends TextureData { "
                  "getBuffer(): FloatBuffer; }\n"
                  "export declare const FloatTextureData: { new(width: number, "
                  "height: number, internalFormat: number, format: number, type: "
                  "number, gpuOnly: boolean): FloatTextureData; };\n"
                  "export interface MipMapTextureData extends TextureData {}\n"
                  "export declare const MipMapTextureData: { new(...images: "
                  "TextureData[]): MipMapTextureData; new(images: TextureData[]): "
                  "MipMapTextureData; };\n"
                  "export declare const MipMapGenerator: { generateMipMap(pixmap: "
                  "Pixmap, width: number, height: number): void; "
                  "generateMipMap(target: number, pixmap: Pixmap, width: number, "
                  "height: number): void; setUseHardwareMipMap(hardware: boolean): "
                  "void; };\n"
                  "export interface ETC1Data { readonly width: number; readonly "
                  "height: number; readonly compressedData: ByteBuffer; readonly "
                  "dataOffset: number; hasPKMHeader(): boolean; write(file: "
                  "FileHandle): void; dispose(): void; toString(): string; }\n"
                  "export declare const ETC1Data: { new(width: number, height: "
                  "number, data: ByteBuffer, offset: number): ETC1Data; new(file: "
                  "FileHandle): ETC1Data; };\n"
                  "export interface ETC1 {}\n"
                  "export declare const ETC1: { new(): ETC1; PKM_HEADER_SIZE: "
                  "number; ETC1_RGB8_OES: number; getCompressedDataSize(width: "
                  "number, height: number): number; formatHeader(header: ByteBuffer, "
                  "offset: number, width: number, height: number): void; "
                  "encodeImage(pixmap: Pixmap): ETC1Data; encodeImagePKM(pixmap: "
                  "Pixmap): ETC1Data; decodeImage(data: ETC1Data, format: Format): "
                  "Pixmap; readonly ETC1Data: { new(width: number, height: number, "
                  "data: ByteBuffer, offset: number): ETC1Data; new(file: "
                  "FileHandle): ETC1Data; }; };\n"
                  "export interface ETC1TextureData extends TextureData {}\n"
                  "export declare const ETC1TextureData: { new(source: FileHandle | "
                  "ETC1Data, useMipMaps?: boolean): ETC1TextureData; };\n"
                  "export interface CubemapData { isPrepared(): boolean; prepare(): "
                  "void; consumeCubemapData(): void; getWidth(): number; "
                  "getHeight(): number; isManaged(): boolean; }\n"
                  "export declare const CubemapData: object;\n"
                  "export interface KTXTextureData extends TextureData { "
                  "consumeCubemapData(): void; disposePreparedData(): void; "
                  "getNumberOfMipMapLevels(): number; getNumberOfFaces(): number; "
                  "getGlInternalFormat(): number; getData(level: number, face: "
                  "number): ByteBuffer; }\n"
                  "export declare const KTXTextureData: { new(file: FileHandle | "
                  "null, useMipMaps: boolean): KTXTextureData; };\n"
                  "export interface FacedCubemapData extends CubemapData { "
                  "load(side: CubemapSide, image: FileHandle | Pixmap | null): void; "
                  "isComplete(): boolean; getTextureData(side: CubemapSide): "
                  "TextureData; }\n"
                  "/** Six images: positive and negative X, then Y, then Z. */\n"
                  "export declare const FacedCubemapData: { new(width: number, "
                  "height: number, depth: number, format: Format): FacedCubemapData; "
                  "new(positiveX: Pixmap | null, negativeX: Pixmap | null, "
                  "positiveY: Pixmap | null, negativeY: Pixmap | null, positiveZ: "
                  "Pixmap | null, negativeZ: Pixmap | null, useMipMaps?: boolean): "
                  "FacedCubemapData; new(positiveX: FileHandle, negativeX: "
                  "FileHandle, positiveY: FileHandle, negativeY: FileHandle, "
                  "positiveZ: FileHandle, negativeZ: FileHandle, useMipMaps?: "
                  "boolean): FacedCubemapData; new(positiveX: TextureData | null, "
                  "negativeX: TextureData | null, positiveY: TextureData | null, "
                  "negativeY: TextureData | null, positiveZ: TextureData | null, "
                  "negativeZ: TextureData | null): FacedCubemapData; new(): "
                  "FacedCubemapData; };\n"
                  "export interface TextureArrayData { isPrepared(): boolean; "
                  "prepare(): void; consumeTextureArrayData(): void; getWidth(): "
                  "number; getHeight(): number; getDepth(): number; isManaged(): "
                  "boolean; getInternalFormat(): number; getGLType(): number; }\n"
                  "export interface ArrayFactory {}\n"
                  "export declare const ArrayFactory: { new(): ArrayFactory; "
                  "loadFromFiles(format: Format, useMipMaps: boolean, ...files: "
                  "FileHandle[]): TextureArrayData; loadFromFiles(format: Format, "
                  "useMipMaps: boolean, files: FileHandle[]): TextureArrayData; };\n"
                  "export declare const TextureArrayData: { readonly Factory: { "
                  "new(): ArrayFactory; loadFromFiles(format: Format, useMipMaps: "
                  "boolean, ...files: FileHandle[]): TextureArrayData; "
                  "loadFromFiles(format: Format, useMipMaps: boolean, files: "
                  "FileHandle[]): TextureArrayData; }; };\n"
                  "export interface FileTextureArrayData extends TextureArrayData {}\n"
                  "export declare const FileTextureArrayData: { new(format: Format, "
                  "useMipMaps: boolean, images: FileHandle[]): FileTextureArrayData; "
                  "new(format: Format, useMipMaps: boolean, images: TextureData[]): "
                  "FileTextureArrayData; };\n"
                  "export interface Texture3DData { isPrepared(): boolean; "
                  "prepare(): void; getWidth(): number; getHeight(): number; "
                  "getDepth(): number; getInternalFormat(): number; getGLType(): "
                  "number; useMipMaps(): boolean; consume3DData(): void; "
                  "isManaged(): boolean; }\n"
                  "export declare const Texture3DData: object;\n"
                  "export interface CustomTexture3DData extends Texture3DData { "
                  "getGLFormat(): number; getMipMapLevel(): number; getPixels(): "
                  "ByteBuffer; }\n"
                  "export declare const CustomTexture3DData: { new(width: number, "
                  "height: number, depth: number, level: number, format: number, "
                  "internalFormat: number, type: number): CustomTexture3DData; };\n"
                  "export interface GLVersion { getType(): GLVersionType; "
                  "getMajorVersion(): number; getMinorVersion(): number; "
                  "getReleaseVersion(): number; getVersionString(): string | null; "
                  "getVendorString(): string | null; getRendererString(): string | "
                  "null; isVersionEqualToOrHigher(major: number, minor: number): "
                  "boolean; getDebugVersionString(): string; }\n"
                  "export interface GLVersionType { name(): string; ordinal(): "
                  "number; toString(): string; equals(other: any): boolean; "
                  "compareTo(other: GLVersionType): number; }\n"
                  "export declare const GLVersion: { new(app: ApplicationType | "
                  "null, version: string | null, vendor: string | null, renderer: "
                  "string | null): GLVersion; readonly Type: { readonly OpenGL: "
                  "GLVersionType; readonly GLES: GLVersionType; readonly WebGL: "
                  "GLVersionType; readonly NONE: GLVersionType; values(): "
                  "GLVersionType[]; valueOf(name: string): GLVersionType; }; };\n"
                  "export declare const Type: { readonly OpenGL: GLVersionType; "
                  "readonly GLES: GLVersionType; readonly WebGL: GLVersionType; "
                  "readonly NONE: GLVersionType; values(): GLVersionType[]; "
                  "valueOf(name: string): GLVersionType; };\n");
  services = zxv_import("./services.c", "services");
  picture_error = zxv_null();
  zxv_export("Gdx2DPixmap", raw_class());
  zxv_export("Pixmap", pixmap_class());
  zxv_export("DownloadPixmapResponseListener",
             gdx_register(zxv_object(), PIXMAP_NAME ".DownloadPixmapResponseListener",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zx_value png = gdx_register(zxv_bind(png_new, zxv_null()), PIXMAP_IO ".PNG",
                              GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL);
  zxv_export("PNG", png);
  zxv_export("PixmapIO", pixmap_io_class(png));
  zx_value source =
      factory_class(TEXTURE_SOURCE, TEXTURE_SOURCE ".Factory", "loadFromFile",
                    zxv_bind(source_from_file, zxv_null()));
  zxv_export("TextureData", source);
  zxv_export("SourceFactory", u_get(source, "Factory"));
  zxv_export("PixmapTextureData", source_class(SOURCE_PIXMAP));
  zxv_export("FileTextureData", source_class(SOURCE_FILE));
  zxv_export("FloatTextureData", source_class(SOURCE_FLOATS));
  zxv_export("MipMapTextureData", source_class(SOURCE_MIPS));
  zxv_export("MipMapGenerator", mipmap_class());
  zx_value etc = gdx_register(zxv_bind(etc_data_new, zxv_null()), ETC1_NAME ".ETC1Data",
                              GDX_MEMBER | GDX_STATIC, NULL);
  zxv_export("ETC1Data", etc);
  zxv_export("ETC1", etc_class(etc));
  zxv_export("ETC1TextureData",
             gdx_register(zxv_bind(etc_source_new, zxv_null()),
                          SOURCES "ETC1TextureData", 0, TEXTURE_SOURCE));
  zxv_export("KTXTextureData",
             gdx_register(zxv_bind(ktx_new, zxv_null()), SOURCES "KTXTextureData", 0,
                          TEXTURE_SOURCE));
  zxv_export("CubemapData", gdx_register(zxv_object(), CUBE_SOURCE, 0, NULL));
  zxv_export("FacedCubemapData",
             gdx_register(zxv_bind(cube_new, zxv_null()), SOURCES "FacedCubemapData",
                          GDX_DEFAULT_CTOR, CUBE_SOURCE));
  zx_value layers = factory_class(ARRAY_SOURCE, ARRAY_SOURCE ".Factory",
                                  "loadFromFiles", zxv_bind(layers_new, zxv_null()));
  zxv_export("TextureArrayData", layers);
  zxv_export("ArrayFactory", u_get(layers, "Factory"));
  zxv_export("FileTextureArrayData",
             gdx_register(zxv_bind(layers_new, zxv_null()),
                          SOURCES "FileTextureArrayData", 0, ARRAY_SOURCE));
  zxv_export("Texture3DData", gdx_register(zxv_object(), VOLUME_SOURCE, 0, NULL));
  zxv_export("CustomTexture3DData",
             gdx_register(zxv_bind(volume_new, zxv_null()),
                          SOURCES "CustomTexture3DData", 0, VOLUME_SOURCE));
  zx_value types = version_types();
  zx_value version = zxv_bind(version_new, types);
  u_set(version, "Type", types);
  zxv_export("Type", types);
  zxv_export("GLVersion", gdx_register(version, GL_VERSION_NAME, 0, NULL));
  u_set(services, "uploadImageData", zxv_bind(source_send, zxv_null()));
}
