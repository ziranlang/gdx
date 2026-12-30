#include "vector3_values.h"

static zx_value new_vector3(zx_value context, zx_value args) {
  return v3_new_value(v3_args(args));
}

#include "vector4.h"
#include "collision.h"
#include "bounding_box.h"
#include "plane.h"
#include "oriented_box.h"
#include "frustum.h"
#include "lighting.h"
#include "ambient.h"
#include "camera.h"
#include "intersector3.h"
#include "octree.h"

static void zx_module_init(void) {
  zxv_type_source(
      "interface OctreeResult<T> {size:number;add(item:T):boolean;}\n"
      /* Java stores overloaded methods under typed names, so its colliders
       * cannot be checked for a method called intersects. */
      "export interface Collider<T> {}\n"
      "interface ShapeCollider<T> { intersects(shape:BoundingBox|Frustum|Ray,"
      "geometry:T):boolean|number; }\n"
      "export declare const Collider:{readonly prototype:Collider<unknown>;};\n"
      "export interface RayCastResult<T> { readonly geometry?:T; }\n"
      "export declare const RayCastResult:{new<T>():RayCastResult<T>;};\n"
      "export interface Octree<T> { add(object:T):void; "
      "remove(object:T):void; update(object:T):void; getAll<S extends "
      "OctreeResult<T>>(out:S):S; query<S extends "
      "OctreeResult<T>>(shape:BoundingBox|Frustum,out:S):S; rayCast(ray:Ray,"
      "hit:RayCastResult<T>):T|null; getNodesBoxes<S extends "
      "OctreeResult<BoundingBox>>(out:S):S; }\n"
      "export declare const Octree:{"
      "new<T>(minimum:Vector3,maximum:Vector3,maxDepth:number,maxItemsPerNode:"
      "number,collider:ShapeCollider<T>):Octree<T>;"
      "new<T>(minimum:Vector3,maximum:Vector3,maxDepth:number,maxItemsPerNode:"
      "number,collider:Collider<T>):Octree<T>;};\n"
      "interface CameraMatrix { readonly val:number[]; } interface "
      "CameraRotation {x:number; y:number; z:number; w:number;} export "
      "interface Camera { readonly position:Vector3; readonly "
      "direction:Vector3; readonly up:Vector3; readonly "
      "projection:CameraMatrix; readonly view:CameraMatrix; readonly "
      "combined:CameraMatrix; readonly invProjectionView:CameraMatrix; "
      "readonly frustum:Frustum; near:number; far:number; "
      "viewportWidth:number; viewportHeight:number; "
      "update(updateFrustum?:boolean):void; lookAt(target:Vector3):void; "
      "lookAt(x:number,y:number,z:number):void; normalizeUp():void; "
      "rotate(transform:CameraMatrix):void; "
      "rotate(quaternion:CameraRotation):void; "
      "rotate(axis:Vector3,angle:number):void; "
      "rotate(angle:number,x:number,y:number,z:number):void; "
      "rotateAround(point:Vector3,axis:Vector3,angle:number):void; "
      "transform(transform:CameraMatrix):void; translate(v:Vector3):void; "
      "translate(x:number,y:number,z:number):void; "
      "project(point:Vector3,x:number,y:number,width:number,height:number):Vector3; "
      "project(point:Vector3):Vector3; unproject(point:Vector3):Vector3; "
      "unproject(point:Vector3,x:number,y:number,width:number,height:number):Vector3; "
      "getPickRay(touchX:number,touchY:number):Ray; "
      "getPickRay(touchX:number,touchY:number,x:number,y:number,width:number,height:"
      "number):Ray; "
      "} export interface OrthographicCamera extends Camera { zoom:number; "
      "setToOrtho(yDown:boolean):void; "
      "setToOrtho(yDown:boolean,width:number,height:number):void; "
      "rotate(angle:number):void; rotate(transform:CameraMatrix):void; "
      "rotate(quaternion:CameraRotation):void; "
      "rotate(axis:Vector3,angle:number):void; "
      "rotate(angle:number,x:number,y:number,z:number):void; "
      "translate(point:{x:number;y:number}):void; "
      "translate(x:number,y:number,z?:number):void; } export declare const "
      "OrthographicCamera: {new():OrthographicCamera; "
      "new(width:number,height:number):OrthographicCamera;}; export interface "
      "PerspectiveCamera extends Camera { fieldOfView:number; } export declare "
      "const PerspectiveCamera: {new():PerspectiveCamera; "
      "new(fieldOfView:number,width:number,height:number):PerspectiveCamera;}; "
      "interface Color { r: number; g: number; b: number; a: number; set(color: "
      "Color, alpha?: number): Color; set(r: number, g?: number, b?: number, a?: "
      "number): Color; mul(color: Color | number, g?: number, b?: number, a?: "
      "number): Color; add(color: Color | number, g?: number, b?: number, a?: "
      "number): Color; sub(color: Color | number, g?: number, b?: number, a?: "
      "number): Color; clamp(): Color; lerp(color: Color, t: number): Color; "
      "lerp(r: number, g: number, b: number, a: number, t: number): Color; "
      "premultiplyAlpha(): Color; equals(other: unknown): boolean; hashCode(): "
      "number; toFloatBits(): number; toIntBits(): number; toString(): string; "
      "cpy(): Color; }\n"
      "export interface DirectionalLight { readonly color: Color; setColor(color: "
      "Color): DirectionalLight; setColor(r: number,g: number,b: number,a: "
      "number): DirectionalLight; set(other: DirectionalLight): DirectionalLight; "
      "equals(other: unknown): boolean; readonly direction: Vector3; "
      "setDirection(v: Vector3): DirectionalLight; setDirection(x: number,y: "
      "number,z: number): DirectionalLight; set(color: Color | null, direction: "
      "Vector3 | null): DirectionalLight; set(color: Color | null, dx: number, "
      "dy: number, dz: number): DirectionalLight; set(r: number, g: number, b: "
      "number, direction: Vector3 | null): DirectionalLight; set(r: number, g: "
      "number, b: number, dx: number, dy: number, dz: number): DirectionalLight; "
      "}\n"
      "export declare const DirectionalLight: { new(): DirectionalLight; };\n"
      "export interface PointLight { readonly color: Color; setColor(color: "
      "Color): PointLight; setColor(r: number,g: number,b: number,a: number): "
      "PointLight; set(other: PointLight): PointLight; equals(other: unknown): "
      "boolean; readonly position: Vector3; setPosition(v: Vector3): PointLight; "
      "setPosition(x: number,y: number,z: number): PointLight; intensity: number; "
      "setIntensity(value: number): PointLight; set(color: Color | null, "
      "position: Vector3 | null, intensity: number): PointLight; set(color: Color "
      "| null, px: number, py: number, pz: number, intensity: number): "
      "PointLight; set(r: number, g: number, b: number, position: Vector3 | null, "
      "intensity: number): PointLight; set(r: number, g: number, b: number, px: "
      "number, py: number, pz: number, intensity: number): PointLight; }\n"
      "export declare const PointLight: { new(): PointLight; };\n"
      "export interface SpotLight { readonly color: Color; setColor(color: "
      "Color): SpotLight; setColor(r: number,g: number,b: number,a: number): "
      "SpotLight; set(other: SpotLight): SpotLight; equals(other: unknown): "
      "boolean; readonly position: Vector3; setPosition(v: Vector3): SpotLight; "
      "setPosition(x: number,y: number,z: number): SpotLight; readonly direction: "
      "Vector3; setDirection(v: Vector3): SpotLight; setDirection(x: number,y: "
      "number,z: number): SpotLight; intensity: number; setIntensity(value: "
      "number): SpotLight; cutoffAngle: number; setCutoffAngle(value: number): "
      "SpotLight; exponent: number; setExponent(value: number): SpotLight; "
      "setTarget(target: Vector3): SpotLight; set(color: Color | null, position: "
      "Vector3 | null, direction: Vector3 | null, intensity: number, cutoffAngle: "
      "number, exponent: number): SpotLight; set(color: Color | null, px: number, "
      "py: number, pz: number, dx: number, dy: number, dz: number, intensity: "
      "number, cutoffAngle: number, exponent: number): SpotLight; set(r: number, "
      "g: number, b: number, position: Vector3 | null, direction: Vector3 | null, "
      "intensity: number, cutoffAngle: number, exponent: number): SpotLight; "
      "set(r: number, g: number, b: number, px: number, py: number, pz: number, "
      "dx: number, dy: number, dz: number, intensity: number, cutoffAngle: "
      "number, exponent: number): SpotLight; }\n"
      "export declare const SpotLight: { new(): SpotLight; };\n"
      "export interface AmbientCubemap { readonly data: number[]; set(values: "
      "number[]): AmbientCubemap; set(other: AmbientCubemap): AmbientCubemap; "
      "set(color: Color): AmbientCubemap; set(r: number, g: number, b: number): "
      "AmbientCubemap; clear(): AmbientCubemap; clamp(): AmbientCubemap; "
      "getColor(out: Color,side: number): Color; toString(): string; add(color: "
      "Color): AmbientCubemap; add(color: Color, direction: Vector3): "
      "AmbientCubemap; add(color: Color, x: number,y: number,z: number): "
      "AmbientCubemap; add(r: number,g: number,b: number): AmbientCubemap; add(r: "
      "number,g: number,b: number, direction: Vector3): AmbientCubemap; add(r: "
      "number,g: number,b: number, x: number,y: number,z: number): "
      "AmbientCubemap; add(color: Color,point: Vector3,target: "
      "Vector3,intensity?: number): AmbientCubemap; }\n"
      "export declare const AmbientCubemap: { new(): AmbientCubemap; new(values: "
      "number[] | AmbientCubemap): AmbientCubemap; };\n"
      "export interface SphericalHarmonics { readonly data: number[]; set(values: "
      "number[]): SphericalHarmonics; set(other: AmbientCubemap): "
      "SphericalHarmonics; set(color: Color): SphericalHarmonics; set(r: number, "
      "g: number, b: number): SphericalHarmonics; }\n"
      "export declare const SphericalHarmonics: { new(): SphericalHarmonics; "
      "new(values: number[]): SphericalHarmonics; };\n"
      "export interface Vector4 { setToRandomDirection(): Vector4; x: number; y: "
      "number; z: number; w: number; "
      "toString(): string; fromString(text: string): Vector4; cpy(): Vector4; "
      "setZero(): Vector4; "
      "idt(other: Vector4): boolean; equals(other: unknown): boolean; hashCode(): "
      "number; "
      "set(value: Vector4 | number[]): Vector4; "
      "set(value: {x:number; y:number}, z: number, w: number): Vector4; "
      "set(value: Vector3, w: number): Vector4; "
      "set(x: number, y: number, z: number, w: number): Vector4; "
      "add(v: Vector4 | number): Vector4; add(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "sub(v: Vector4 | number): Vector4; sub(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "scl(v: Vector4 | number): Vector4; scl(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "mulAdd(v: Vector4, scale: Vector4 | number): Vector4; lerp(target: Vector4, "
      "alpha: number): Vector4; "
      "interpolate(target: Vector4, alpha: number, interpolator: "
      "{apply(alpha:number):number}): Vector4; "
      "len(): number; len2(): number; nor(): Vector4; clamp(min: number, max: number): "
      "Vector4; "
      "limit(value: number): Vector4; limit2(value: number): Vector4; setLength(value: "
      "number): Vector4; setLength2(value: number): Vector4; "
      "isUnit(margin?: number): boolean; isZero(margin?: number): boolean; "
      "hasSameDirection(other: Vector4): boolean; hasOppositeDirection(other: "
      "Vector4): boolean; "
      "epsilonEquals(other: Vector4 | null, epsilon?: number): boolean; "
      "epsilonEquals(x: number, y: number, z: number, w: number, epsilon?: number): "
      "boolean; "
      "dst(v: Vector4): number; dst(x: number, y: number, z: number, w: number): "
      "number; "
      "dst2(v: Vector4): number; dst2(x: number, y: number, z: number, w: number): "
      "number; "
      "dot(v: Vector4): number; dot(x: number, y: number, z: number, w: number): "
      "number; "
      "isOnLine(other: Vector4, epsilon?: number): boolean; "
      "isCollinear(other: Vector4, epsilon?: number): boolean; "
      "isCollinearOpposite(other: Vector4, epsilon?: number): boolean; "
      "isPerpendicular(other: Vector4, epsilon?: number): boolean; "
      "}\n"
      "export declare const Vector4: { new (): Vector4; "
      "new (value: Vector4 | number[]): Vector4; "
      "new (value: {x:number; y:number}, z: number, w: number): Vector4; "
      "new (value: Vector3, w: number): Vector4; "
      "new (x: number, y: number, z: number, w: number): Vector4; "
      "readonly X: Vector4; readonly Y: Vector4; readonly Z: Vector4; readonly W: "
      "Vector4; readonly Zero: Vector4; readonly One: Vector4; "
      "len(x: number, y: number, z: number, w: number): number; len2(x: number, y: "
      "number, z: number, w: number): number; "
      "dot(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, z2: "
      "number, w2: number): number; "
      "dst(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, z2: "
      "number, w2: number): number; "
      "dst2(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, "
      "z2: number, w2: number): number; "
      "};\n",
      "export interface OrientedBoundingBox { readonly transform: "
      "{val:number[]}; "
      "getVertices():Vector3[]; getBounds():BoundingBox; "
      "getTransform():{val:number[]}; "
      "setBounds(bounds:BoundingBox):void; "
      "setTransform(transform:{val:number[]}):void; "
      "set(bounds:BoundingBox, "
      "transform:{val:number[]}):OrientedBoundingBox; "
      "mul(transform:{val:number[]}):void; contains(value:Vector3 | "
      "BoundingBox | OrientedBoundingBox):boolean; "
      "intersects(box: BoundingBox | OrientedBoundingBox):boolean; "
      "getCorner000(out:Vector3):Vector3; getCorner001(out:Vector3):Vector3; "
      "getCorner010(out:Vector3):Vector3; getCorner011(out:Vector3):Vector3; "
      "getCorner100(out:Vector3):Vector3; getCorner101(out:Vector3):Vector3; "
      "getCorner110(out:Vector3):Vector3; getCorner111(out:Vector3):Vector3; }\n"
      "export declare const OrientedBoundingBox: {new (): OrientedBoundingBox; new "
      "(bounds:BoundingBox, "
      "transform?:{val:number[]}):OrientedBoundingBox};\n"
      "export interface Frustum { readonly planes: Plane[]; readonly planePoints: "
      "Vector3[]; "
      "update(inverseProjectionView: {val:number[]}): void; "
      "pointInFrustum(point: Vector3): boolean; "
      "pointInFrustum(x:number,y:number,z:number): boolean; "
      "sphereInFrustum(center: Vector3,radius:number): boolean; "
      "sphereInFrustum(x:number,y:number,z:number,radius:number): boolean; "
      "sphereInFrustumWithoutNearFar(center:Vector3,radius:number):boolean; "
      "sphereInFrustumWithoutNearFar(x:number,y:number,z:number,radius:number):boolean;"
      " "
      "boundsInFrustum(box:BoundingBox | OrientedBoundingBox):boolean; "
      "boundsInFrustum(center:Vector3,dimensions:Vector3):boolean; "
      "boundsInFrustum(x:number,y:number,z:number,halfWidth:number,halfHeight:number,"
      "halfDepth:number):boolean; }\n"
      "export declare const Frustum: {new ():Frustum};\n"
      "export interface PlaneSideValue { name(): string; ordinal(): number; "
      "equals(other: unknown): boolean; toString(): string; }\n"
      "export interface Plane { toString(): string; readonly normal: Vector3; d: "
      "number; getNormal(): "
      "Vector3; getD(): number; distance(point: Vector3): number; "
      "isFrontFacing(direction: Vector3): boolean; testPoint(point: Vector3): "
      "PlaneSideValue; testPoint(x: number,y: number,z: number): PlaneSideValue; "
      "set(other: Plane): void; set(point: Vector3, normal: Vector3): void; set(a: "
      "Vector3,b: Vector3,c: Vector3): void; set(nx: number,ny: number,nz: number,d: "
      "number): void; set(x: number,y: number,z: number,nx: number,ny: number,nz: "
      "number): void; }\n"
      "export declare const Plane: { new (): Plane; new (normal: Vector3, value: "
      "Vector3 | number): Plane; new (a: Vector3,b: Vector3,c: Vector3): Plane };\n",
      "export interface Sphere { readonly center: Vector3; radius: number; "
      "overlaps(other: Sphere): boolean; volume(): number; surfaceArea(): number; "
      "equals(other: unknown): boolean; hashCode(): number; }\n"
      "export declare const Sphere: { new (center: Vector3, radius: number): Sphere "
      "};\n"
      "export interface Segment { readonly a: Vector3; readonly b: Vector3; len(): "
      "number; len2(): number; equals(other: unknown): boolean; hashCode(): number; }\n"
      "export declare const Segment: { new (a: Vector3, b: Vector3): Segment; new (ax: "
      "number, ay: number, az: number, bx: number, by: number, bz: number): Segment "
      "};\n"
      "export interface Ray { toString(): string; mul(matrix: {val: number[]}): Ray; "
      "readonly origin: "
      "Vector3; readonly direction: Vector3; "
      "cpy(): Ray; getEndPoint(out: Vector3, distance: number): Vector3; set(ray: "
      "Ray): Ray; set(origin: Vector3, direction: Vector3): Ray; set(x: number, y: "
      "number, z: number, dx: number, dy: number, dz: number): Ray; equals(other: "
      "unknown): boolean; hashCode(): number; }\n"
      "export declare const Ray: { new (): Ray; new (origin: Vector3, direction: "
      "Vector3): Ray };\n",
      "export interface BoundingBox { toString(): string; readonly min: Vector3; "
      "readonly max: Vector3; "
      "set(box: BoundingBox): BoundingBox; set(min: Vector3,max: Vector3): "
      "BoundingBox; set(points: Vector3[]): BoundingBox; "
      "mul(matrix: {val: number[]}): BoundingBox; ext(box: BoundingBox, matrix?: {val: "
      "number[]}): BoundingBox; ext(point: Vector3, radius?: number): "
      "BoundingBox; ext(x: number,y: number,z: number): BoundingBox; "
      "inf(): BoundingBox; clr(): BoundingBox; update(): void; isValid(): boolean; "
      "contains(value: Vector3 | BoundingBox | OrientedBoundingBox): boolean; "
      "intersects(box: BoundingBox): "
      "boolean; "
      "getCenterX(): number; getCenterY(): number; getCenterZ(): number; getWidth(): "
      "number; getHeight(): number; getDepth(): number; "
      "getMin(out: Vector3): Vector3; getMax(out: Vector3): Vector3; getCenter(out: "
      "Vector3): Vector3; getDimensions(out: Vector3): Vector3; "
      "getCorner000(out: Vector3): Vector3; getCorner001(out: Vector3): Vector3; "
      "getCorner010(out: Vector3): Vector3; getCorner011(out: Vector3): Vector3; "
      "getCorner100(out: Vector3): Vector3; getCorner101(out: Vector3): Vector3; "
      "getCorner110(out: Vector3): Vector3; getCorner111(out: Vector3): Vector3; }\n"
      "export declare const BoundingBox: { new (): BoundingBox; new (box: "
      "BoundingBox): BoundingBox; new (min: Vector3,max: Vector3): BoundingBox };\n",
      GDX_VECTOR3_TYPE
      "export declare const Vector3: { new (x?: number | Vector3 | {x: number; y: "
      "number} | number[], y?: "
      "number, z?: number): Vector3; X: Vector3; Y: Vector3; Z: Vector3; Zero: "
      "Vector3; One: Vector3; len(x: number, y: number, z: number): number; len2(x: "
      "number, y: number, z: number): number; dot(x1: number, y1: number, z1: number, "
      "x2: number, y2: number, z2: number): number; dst(x1: number, y1: number, z1: "
      "number, x2: number, y2: number, z2: number): number; dst2(x1: number, y1: "
      "number, z1: number, x2: number, y2: number, z2: number): number; };\n"
      "export declare const Camera: { new(): any };\n");
  zx_value constructor = zxv_bind(new_vector3, zxv_undefined());
  vector_statics(constructor, 3);
  u_set(constructor, "X", v3_new_value(zx_vec3(1, 0, 0)));
  u_set(constructor, "Y", v3_new_value(zx_vec3(0, 1, 0)));
  u_set(constructor, "Z", v3_new_value(zx_vec3(0, 0, 1)));
  u_set(constructor, "Zero", v3_new_value(zx_vec3(0, 0, 0)));
  u_set(constructor, "One", v3_new_value(zx_vec3(1, 1, 1)));
  zxv_export("Vector3", gdx_register(constructor, "com.badlogic.gdx.math.Vector3",
                                     GDX_DEFAULT_CTOR, NULL));
  zxv_export("Vector4", gdx_register(v4_constructor(), "com.badlogic.gdx.math.Vector4",
                                     GDX_DEFAULT_CTOR, NULL));
  zxv_export("OrientedBoundingBox",
             gdx_register(zxv_bind(oriented_new, zxv_undefined()),
                          "com.badlogic.gdx.math.collision.OrientedBoundingBox",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Camera", gdx_register(zxv_bind(camera_new, zxv_null()),
                                    "com.badlogic.gdx.graphics.Camera", 0, NULL));
  zxv_export("OrthographicCamera",
             gdx_register(zxv_bind(camera_new, zxv_boolean(1)),
                          "com.badlogic.gdx.graphics.OrthographicCamera",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("PerspectiveCamera",
             gdx_register(zxv_bind(camera_new, zxv_boolean(0)),
                          "com.badlogic.gdx.graphics.PerspectiveCamera",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Frustum",
             gdx_register(zxv_bind(frustum_new, zxv_undefined()),
                          "com.badlogic.gdx.math.Frustum", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Plane",
             gdx_register(zxv_bind(plane_new, zxv_undefined()),
                          "com.badlogic.gdx.math.Plane", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Sphere", gdx_register(zxv_bind(collision_new, zxv_number(GDX_SPHERE)),
                                    "com.badlogic.gdx.math.collision.Sphere", 0, NULL));
  zxv_export("Segment",
             gdx_register(zxv_bind(collision_new, zxv_number(GDX_SEGMENT)),
                          "com.badlogic.gdx.math.collision.Segment", 0, NULL));
  zxv_export("Ray", gdx_register(zxv_bind(collision_new, zxv_number(GDX_RAY)),
                                 "com.badlogic.gdx.math.collision.Ray",
                                 GDX_DEFAULT_CTOR, NULL));
  zxv_export("BoundingBox", gdx_register(zxv_bind(bounds_new, zxv_undefined()),
                                         "com.badlogic.gdx.math.collision.BoundingBox",
                                         GDX_DEFAULT_CTOR, NULL));
  zxv_export("Octree",
             gdx_register(zxv_bind(octree_new, zxv_null()), OCTREE_NAME, 0, NULL));
  zxv_export("Collider", gdx_register(zxv_object(), OCTREE_NAME ".Collider",
                                      GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("RayCastResult",
             gdx_register(zxv_bind(octree_hit, zxv_null()),
                          OCTREE_NAME ".RayCastResult",
                          GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  zxv_export("DirectionalLight",
             gdx_register(zxv_bind(light_new, zxv_number(LIGHT_DIRECTIONAL)),
                          "com.badlogic.gdx.graphics.g3d.environment.DirectionalLight",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.graphics.g3d.environment.BaseLight"));
  zxv_export("PointLight",
             gdx_register(zxv_bind(light_new, zxv_number(LIGHT_POINT)),
                          "com.badlogic.gdx.graphics.g3d.environment.PointLight",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.graphics.g3d.environment.BaseLight"));
  zxv_export("SpotLight",
             gdx_register(zxv_bind(light_new, zxv_number(LIGHT_SPOT)),
                          "com.badlogic.gdx.graphics.g3d.environment.SpotLight",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.graphics.g3d.environment.BaseLight"));
  zxv_export("AmbientCubemap",
             gdx_register(zxv_bind(ambient_new, zxv_number(18)),
                          "com.badlogic.gdx.graphics.g3d.environment.AmbientCubemap",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export(
      "SphericalHarmonics",
      gdx_register(zxv_bind(ambient_new, zxv_number(27)),
                   "com.badlogic.gdx.graphics.g3d.environment.SphericalHarmonics",
                   GDX_DEFAULT_CTOR, NULL));
}
