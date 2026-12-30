#include "value.h"
#include "type_registry.h"
#include "parallel_array.h"
#include "particle_sorter.h"

static void zx_module_init(void) {
  zxv_type_source(
      "/** What a channel holds: \"float\" or \"int\" numbers, or objects of a class. "
      "*/\n"
      "export interface ArrayMaker { get(size: number): unknown[]; }\n"
      "export interface ChannelDescriptor { id: number; type: unknown; arraySupplier: "
      "ArrayMaker | ((size: number) => unknown[]) | null; count: number; }\n"
      "export interface Channel { id: number; strideSize: number; data: any[]; "
      "add(index: number, ...values: unknown[]): void; swap(first: number, second: "
      "number): void; setCapacity(capacity: number): void; }\n"
      "export interface FloatChannel extends Channel {}\n"
      "export interface IntChannel extends Channel {}\n"
      "export interface ObjectChannel extends Channel {}\n"
      "export interface ChannelInitializer { init(channel: any): void; }\n"
      "export interface ParallelArray { capacity: number; size: number; "
      "addChannel(descriptor: { id: number; count: number }): Channel; "
      "addChannel(descriptor: { id: number; count: number }, initializer: "
      "ChannelInitializer | null): Channel; getChannel(descriptor: { id: number }): "
      "Channel | null; removeArray(id: number): void; addElement(...values: "
      "unknown[]): void; removeElement(index: number): void; clear(): void; "
      "setCapacity(capacity: number): void; }\n"
      "export declare const ParallelArray: { new(capacity: number): ParallelArray; "
      "readonly Channel: {}; readonly ChannelInitializer: {}; readonly "
      "ChannelDescriptor: { new(id: number, type: unknown, count: number): "
      "ChannelDescriptor }; readonly FloatChannel: { new(array: ParallelArray, id: "
      "number, strideSize: number, size: number): FloatChannel }; readonly IntChannel: "
      "{ new(array: ParallelArray, id: number, strideSize: number, size: number): "
      "IntChannel }; readonly ObjectChannel: { new(array: ParallelArray, id: number, "
      "strideSize: number, size: number, supplier: unknown): ObjectChannel }; };\n"
      "export interface ParticleControllerRenderData { controller: any; "
      "positionChannel: any; }\n"
      "export declare const ParticleControllerRenderData: {};\n"
      "export interface BillboardControllerRenderData extends "
      "ParticleControllerRenderData { regionChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const BillboardControllerRenderData: { new(): "
      "BillboardControllerRenderData; };\n"
      "export interface PointSpriteControllerRenderData extends "
      "ParticleControllerRenderData { regionChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const PointSpriteControllerRenderData: { new(): "
      "PointSpriteControllerRenderData; };\n"
      "export interface ModelInstanceControllerRenderData extends "
      "ParticleControllerRenderData { modelInstanceChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const ModelInstanceControllerRenderData: { new(): "
      "ModelInstanceControllerRenderData; };\n"
      "export interface ParticleSorter { setCamera(camera: unknown): void; "
      "ensureCapacity(capacity: number): void; sort(renderData: unknown): number[]; }\n"
      "export interface DistanceSorter extends ParticleSorter { qsort(first: number, "
      "last: number): void; }\n"
      "export declare const ParticleSorter: { readonly None: { new(): ParticleSorter "
      "}; readonly Distance: { new(): DistanceSorter }; };\n");
  zxv_export("ParallelArray", parallel_class());
  zxv_export("ParticleSorter", sorter_class());
  zxv_export("ParticleControllerRenderData",
             render_data_class(0, RENDERERS "ParticleControllerRenderData"));
  zxv_export("BillboardControllerRenderData",
             render_data_class(1, RENDERERS "BillboardControllerRenderData"));
  zxv_export("PointSpriteControllerRenderData",
             render_data_class(2, RENDERERS "PointSpriteControllerRenderData"));
  zxv_export("ModelInstanceControllerRenderData",
             render_data_class(3, RENDERERS "ModelInstanceControllerRenderData"));
}
