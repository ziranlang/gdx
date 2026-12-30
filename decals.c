#include "long_value.h"
#include "type_registry.h"
#include "value.h"

static zx_value services;

#include "decal_batch.h"
#include "decal_groups.h"

/* Draws flat images in 3D space, sorted in groups. */
static void zx_module_init(void) {
  zxv_type_source("import type { Array as GdxArray } from \"./collections.c\";\n"
                  "import type { Decal, ShaderProgram } from \"./contracts.c\";\n"
                  "import type { Camera } from \"./vector3.c\";\n"
                  "interface DecalOrder { compare(first: Decal, second: Decal): "
                  "number; }\n"
                  "/** Says in which group a decal goes, and prepares the driver for "
                  "each group. */\n"
                  "export interface GroupStrategy { getGroupShader(group: number): "
                  "ShaderProgram; decideGroup(decal: Decal): number; "
                  "beforeGroup(group: number, contents: GdxArray<Decal>): void; "
                  "afterGroup(group: number): void; beforeGroups(): void; "
                  "afterGroups(): void; }\n"
                  "export declare const GroupStrategy: object;\n"
                  "/** Add decals each frame, then call flush to draw them all. */\n"
                  "export interface DecalBatch { setGroupStrategy(groupStrategy: "
                  "GroupStrategy): void; initialize(size: number): void; getSize(): "
                  "number; add(decal: Decal): void; flush(): void; dispose(): void; }\n"
                  "export declare const DecalBatch: { new(groupStrategy: "
                  "GroupStrategy): DecalBatch; new(size: number, groupStrategy: "
                  "GroupStrategy): DecalBatch; };\n"
                  "/** Draws opaque decals by material, then the others from far to "
                  "near. */\n"
                  "export interface CameraGroupStrategy extends GroupStrategy { "
                  "setCamera(camera: Camera): void; getCamera(): Camera; dispose(): "
                  "void; }\n"
                  "export declare const CameraGroupStrategy: { new(camera: Camera, "
                  "sorter?: DecalOrder): CameraGroupStrategy; };\n"
                  "export interface SimpleOrthoGroupStrategy extends GroupStrategy {}\n"
                  "export declare const SimpleOrthoGroupStrategy: { new(): "
                  "SimpleOrthoGroupStrategy; };\n"
                  "export interface GroupPlug { beforeGroup(contents: "
                  "GdxArray<Decal>): void; afterGroup(): void; }\n"
                  "export declare const GroupPlug: object;\n"
                  "/** Gives each group to a GroupPlug. Assign the methods of "
                  "GroupStrategy that it lacks. */\n"
                  "export interface PluggableGroupStrategy extends GroupStrategy { "
                  "plugIn(plug: GroupPlug, group: number): void; unPlug(group: "
                  "number): GroupPlug; }\n"
                  "export declare const PluggableGroupStrategy: { new(): "
                  "PluggableGroupStrategy; };\n");
  services = zxv_import("./services.c", "services");
  zxv_export("DecalBatch", gdx_register(zxv_bind(batch_new, zxv_null()),
                                        DECALS "DecalBatch", 0, NULL));
  zxv_export("GroupStrategy",
             gdx_register(zxv_object(), DECALS "GroupStrategy", 0, NULL));
  zxv_export("GroupPlug", gdx_register(zxv_object(), DECALS "GroupPlug", 0, NULL));
  zxv_export("CameraGroupStrategy",
             gdx_register(zxv_bind(group_camera_new, zxv_null()),
                          DECALS "CameraGroupStrategy", 0, DECALS "GroupStrategy"));
  zxv_export("SimpleOrthoGroupStrategy",
             gdx_register(zxv_bind(group_simple_new, zxv_null()),
                          DECALS "SimpleOrthoGroupStrategy", GDX_DEFAULT_CTOR,
                          DECALS "GroupStrategy"));
  zxv_export("PluggableGroupStrategy",
             gdx_register(zxv_bind(plug_new, zxv_null()),
                          DECALS "PluggableGroupStrategy", 0, DECALS "GroupStrategy"));
}
