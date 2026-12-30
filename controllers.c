#include "value.h"
#include "type_registry.h"
#include "animation_controller.h"
#include "camera_controller.h"

static void zx_module_init(void) {
  zxv_type_source(
      "import type { Animation, ModelInstance } from \"./records.c\";\n"
      "import type { GestureDetector } from \"./game.c\";\n"
      "/** Vectors, quaternions and cameras of the other libGDX modules. */\n"
      "export interface PoseVector { x: number; y: number; z: number; toString(): "
      "string; }\n"
      "export interface PoseQuaternion { x: number; y: number; z: number; w: number; "
      "toString(): string; }\n"
      "export interface Transform { readonly translation: PoseVector; readonly "
      "rotation: PoseQuaternion; readonly scale: PoseVector; idt(): Transform; "
      "reset(): void; set(other: Transform): Transform; set(translation: PoseVector, "
      "rotation: PoseQuaternion, scale: PoseVector): Transform; lerp(target: "
      "Transform, alpha: number): Transform; lerp(translation: PoseVector, rotation: "
      "PoseQuaternion, scale: PoseVector, alpha: number): Transform; toMatrix4<T>(out: "
      "T): T; toString(): string; }\n"
      "export interface BaseAnimationController { readonly target: ModelInstance; }\n"
      "export declare const BaseAnimationController: { new(target: ModelInstance): "
      "BaseAnimationController; readonly Transform: { new(): Transform }; };\n"
      "export interface AnimationListener { onEnd(animation: AnimationDesc): void; "
      "onLoop(animation: AnimationDesc): void; }\n"
      "export interface AnimationDesc { listener: AnimationListener | null; animation: "
      "Animation | null; speed: number; time: number; offset: number; duration: "
      "number; loopCount: number; }\n"
      "export interface AnimationController extends BaseAnimationController { current: "
      "AnimationDesc | null; queued: AnimationDesc | null; queuedTransitionTime: "
      "number; previous: AnimationDesc | null; transitionCurrentTime: number; "
      "transitionTargetTime: number; inAction: boolean; paused: boolean; "
      "allowSameAnimation: boolean; update(delta: number): void; setAnimation(id: "
      "string | null): AnimationDesc; setAnimation(id: string | null, loopCount: "
      "number): AnimationDesc; setAnimation(id: string | null, listener: "
      "AnimationListener | null): AnimationDesc; setAnimation(id: string | null, "
      "loopCount: number, listener: AnimationListener | null): AnimationDesc; "
      "setAnimation(id: string | null, loopCount: number, speed: number, listener: "
      "AnimationListener | null): AnimationDesc; setAnimation(id: string | null, "
      "offset: number, duration: number, loopCount: number, speed: number, listener: "
      "AnimationListener | null): AnimationDesc; animate(id: string | null, "
      "transitionTime: number): AnimationDesc; animate(id: string | null, listener: "
      "AnimationListener | null, transitionTime: number): AnimationDesc; animate(id: "
      "string | null, loopCount: number, listener: AnimationListener | null, "
      "transitionTime: number): AnimationDesc; animate(id: string | null, loopCount: "
      "number, speed: number, listener: AnimationListener | null, transitionTime: "
      "number): AnimationDesc; animate(id: string | null, offset: number, duration: "
      "number, loopCount: number, speed: number, listener: AnimationListener | null, "
      "transitionTime: number): AnimationDesc; queue(id: string | null, loopCount: "
      "number, speed: number, listener: AnimationListener | null, transitionTime: "
      "number): AnimationDesc; queue(id: string | null, offset: number, duration: "
      "number, loopCount: number, speed: number, listener: AnimationListener | null, "
      "transitionTime: number): AnimationDesc; action(id: string | null, loopCount: "
      "number, speed: number, listener: AnimationListener | null, transitionTime: "
      "number): AnimationDesc; action(id: string | null, offset: number, duration: "
      "number, loopCount: number, speed: number, listener: AnimationListener | null, "
      "transitionTime: number): AnimationDesc; }\n"
      "export declare const AnimationController: { new(target: ModelInstance): "
      "AnimationController; readonly AnimationDesc: {}; readonly AnimationListener: "
      "{}; };\n"
      "export interface CameraInputController extends GestureDetector { rotateButton: "
      "number; rotateAngle: number; translateButton: number; translateUnits: number; "
      "forwardButton: number; activateKey: number; alwaysScroll: boolean; "
      "scrollFactor: number; pinchZoomFactor: number; autoUpdate: boolean; target: "
      "any; translateTarget: boolean; forwardTarget: boolean; scrollTarget: boolean; "
      "forwardKey: number; backwardKey: number; rotateRightKey: number; rotateLeftKey: "
      "number; camera: any; update(): void; setInvertedControls(invert: boolean): "
      "void; zoom(amount: number): boolean; }\n"
      "export declare const CameraInputController: { new(camera: unknown): "
      "CameraInputController; };\n"
      "export interface FirstPersonCameraController { strafeLeftKey: number; "
      "strafeRightKey: number; forwardKey: number; backwardKey: number; upKey: number; "
      "downKey: number; autoUpdate: boolean; setVelocity(velocity: number): void; "
      "setDegreesPerPixel(degreesPerPixel: number): void; update(): void; "
      "update(deltaTime: number): void; keyDown(key: number): boolean; keyUp(key: "
      "number): boolean; keyTyped(character: string | number): boolean; touchDown(x: "
      "number, y: number, pointer: number, button: number): boolean; touchUp(x: "
      "number, y: number, pointer: number, button: number): boolean; touchDragged(x: "
      "number, y: number, pointer: number): boolean; touchCancelled(x: number, y: "
      "number, pointer: number, button: number): boolean; mouseMoved(x: number, y: "
      "number): boolean; scrolled(amountX: number, amountY: number): boolean; }\n"
      "export declare const FirstPersonCameraController: { new(camera: unknown): "
      "FirstPersonCameraController; };\n");
  zx_value base = gdx_register(zxv_bind(base_controller_new, zxv_null()),
                               CONTROLLER_PACKAGE "BaseAnimationController", 0, NULL);
  u_set(base, "Transform",
        gdx_register(zxv_bind(transform_new, zxv_null()),
                     CONTROLLER_PACKAGE "BaseAnimationController.Transform",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  zxv_export("BaseAnimationController", base);
  zx_value controller = gdx_register(zxv_bind(controller_new, zxv_null()),
                                     CONTROLLER_PACKAGE "AnimationController", 0,
                                     CONTROLLER_PACKAGE "BaseAnimationController");
  u_set(controller, "AnimationDesc",
        gdx_register(zxv_object(), DESC_NAME, GDX_MEMBER | GDX_STATIC, NULL));
  u_set(controller, "AnimationListener",
        gdx_register(zxv_object(),
                     CONTROLLER_PACKAGE "AnimationController.AnimationListener",
                     GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("AnimationController", controller);
  zxv_export("CameraInputController",
             gdx_register(zxv_bind(camera_input_new, zxv_null()),
                          CONTROLLER_PACKAGE "CameraInputController", 0,
                          "com.badlogic.gdx.input.GestureDetector"));
  zxv_export("FirstPersonCameraController",
             gdx_register(zxv_bind(first_person_new, zxv_null()),
                          CONTROLLER_PACKAGE "FirstPersonCameraController", 0,
                          "com.badlogic.gdx.InputAdapter"));
}
