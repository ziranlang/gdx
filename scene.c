#include "value.h"
#include "contract_enum.h"

/* libGDX 1.14.2 Scene2D actors and events (Apache-2.0). */
/* A frontend may marshal a record by value. Bound methods still refer to the
 * live actor, which must be shared by the tree and all event targets. */
static zx_value scene_identity(zx_value self, zx_value args) {
  return self;
}

static zx_value scene_actor_ref(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    return zxv_null();
  }
  return zxv_call0(u_get(value, "__sceneActor"));
}

static zx_value scene_get(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value scene_set(zx_value binding, zx_value args) {
  int kind = u_int(binding, 2);
  zx_value value = u_at(args, 0);
  if (kind == 7) {
    value = scene_actor_ref(value);
  } else if (kind == 6) {
    int code = zxv_value_type(value) == ZXV_STRING ? zxv_char_code(value, 0)
                                                   : gdx_i32(u_value_number(value));
    value = zxv_number((uint16_t)code);
  } else {
    value = gdx_field_number(value, kind);
  }
  zxv_set(u_at(binding, 0), u_at(binding, 1), value);
  return zxv_undefined();
}

static void scene_read(zx_value self, const char *key, const char *getter) {
  u_set(self, getter, zxv_bind(scene_get, zxv_list(self, zxv_string(key))));
}

static void scene_property(zx_value self, const char *key, const char *getter,
                           const char *setter, int kind) {
  scene_read(self, key, getter);
  u_set(self, setter,
        zxv_bind(scene_set, zxv_list(self, zxv_string(key), zxv_number(kind))));
}

#include "scene_event.h"
#include "scene_dispatch.h"
#include "scene_click.h"
#include "scene_transform.h"
#include "scene_actions.h"
#include "scene_factories.h"
#include "scene_ticks.h"
#include "scene_group.h"
#include "scene_values.h"
#include "scene_cells.h"
#include "scene_widgets.h"
#include "scene_container.h"
#include "scene_flow.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export interface ListenerList { readonly size: number; get(index: "
      "number): EventListener; add(value: EventListener): void; "
      "removeValue(value: EventListener, identity: boolean): boolean; "
      "clear(): void; } export interface EventListener { handle(event: "
      "Event): boolean; } export interface InputListener extends "
      "EventListener { touchDown(event: InputEvent, x: number, y: number, "
      "pointer: number, button: number): boolean; touchUp(event: InputEvent, "
      "x: number, y: number, pointer: number, button: number): void; "
      "touchDragged(event: InputEvent, x: number, y: number, pointer: "
      "number): void; mouseMoved(event: InputEvent, x: number, y: number): "
      "boolean; enter(event: InputEvent, x: number, y: number, pointer: "
      "number, from: Actor | null): void; exit(event: InputEvent, x: number, "
      "y: number, pointer: number, to: Actor | null): void; scrolled(event: "
      "InputEvent, x: number, y: number, amountX: number, amountY: number): "
      "boolean; keyDown(event: InputEvent, keycode: number): boolean; "
      "keyUp(event: InputEvent, keycode: number): boolean; keyTyped(event: "
      "InputEvent, character: number | string): boolean; } export declare "
      "const InputListener: { new(): InputListener; }; interface "
      "PointerListener extends InputListener { cancel(): void; getButton(): "
      "number; setButton(button: number): void; getTapSquareSize(): number; "
      "setTapSquareSize(size: number): void; getTouchDownX(): number; "
      "getTouchDownY(): number; } export interface DragListener extends "
      "PointerListener { getDragDistance(): number; isDragging(): boolean; "
      "drag(event: InputEvent,x: number,y: number,pointer: number): void; "
      "dragStart(event: InputEvent,x: number,y: number,pointer: number): "
      "void; dragStop(event: InputEvent,x: number,y: number,pointer: number): "
      "void; getDeltaX(): number; getDragStartX(): number; "
      "getStageTouchDownX(): number; getDragX(): number; setDragStartX(value: "
      "number): void; getDeltaY(): number; getDragStartY(): number; "
      "getStageTouchDownY(): number; getDragY(): number; setDragStartY(value: "
      "number): void; } export declare const DragListener: { new(): "
      "DragListener; }; export interface ClickListener extends "
      "PointerListener { clicked(event: InputEvent, x: number, y: number): "
      "void; isPressed(): boolean; isOver(): boolean; isOver(actor: Actor, x: "
      "number, y: number): boolean; inTapSquare(): boolean; inTapSquare(x: "
      "number, y: number): boolean; invalidateTapSquare(): void; "
      "getPressedButton(): number; getPressedPointer(): number; "
      "getTapCount(): number; setTapCount(value: number): void; "
      "setTapCountInterval(seconds: number): void; isVisualPressed(): "
      "boolean; setVisualPressed(value: boolean): void; } export declare "
      "const ClickListener: { new(button?: number): ClickListener; "
      "visualPressedDuration: number; }; export interface Payload { "
      "getObject(): unknown; setObject(value: unknown): void; getDragActor(): "
      "Actor | null; setDragActor(actor: Actor | null): void; "
      "getValidDragActor(): Actor | null; setValidDragActor(actor: Actor | "
      "null): void; getInvalidDragActor(): Actor | null; "
      "setInvalidDragActor(actor: Actor | null): void; } export declare const "
      "Payload: { new(): Payload; }; "
      "export interface SceneVector { x: number; y: number; set(x: number, y: "
      "number): SceneVector; }\n"
      "export interface SceneEnum { name(): string; ordinal(): number; "
      "toString(): string; equals(other: unknown): boolean; compareTo(other: "
      "SceneEnum): number; }\n"
      "export interface TypeEnum { readonly touchDown: SceneEnum; readonly "
      "touchUp: SceneEnum; readonly touchDragged: SceneEnum; readonly mouseMoved: "
      "SceneEnum; readonly enter: SceneEnum; readonly exit: SceneEnum; readonly "
      "scrolled: SceneEnum; readonly keyDown: SceneEnum; readonly keyUp: "
      "SceneEnum; readonly keyTyped: SceneEnum; values(): SceneEnum[]; "
      "valueOf(name: string): SceneEnum; }\n"
      "export declare const Type: TypeEnum;\n"
      "export interface Event { handle(): void; stop(): void; cancel(): void; "
      "reset(): void; getTarget(): Actor | null; setTarget(actor: Actor | null): "
      "void; getListenerActor(): Actor | null; setListenerActor(actor: Actor | "
      "null): void; getBubbles(): boolean; setBubbles(value: boolean): void; "
      "isHandled(): boolean; isStopped(): boolean; isCancelled(): boolean; "
      "isCapture(): boolean; setCapture(value: boolean): void; }\n"
      "export interface InputEvent extends Event { getStageX(): number; "
      "setStageX(x: number): void; getStageY(): number; setStageY(y: number): "
      "void; getType(): SceneEnum | null; setType(type: SceneEnum | null): void; "
      "getPointer(): number; setPointer(value: number): void; getButton(): "
      "number; setButton(value: number): void; getKeyCode(): number; "
      "setKeyCode(value: number): void; getCharacter(): number; "
      "setCharacter(value: number | string): void; getScrollAmountX(): number; "
      "setScrollAmountX(value: number): void; getScrollAmountY(): number; "
      "setScrollAmountY(value: number): void; getRelatedActor(): Actor | null; "
      "setRelatedActor(actor: Actor | null): void; toCoordinates<T extends "
      "SceneVector>(actor: Actor, point: T): T; isTouchFocusCancel(): boolean; "
      "getTouchFocus(): boolean; setTouchFocus(value: boolean): void; toString(): "
      "string; }\n"
      "export declare const Event: { new(): Event; };\n"
      "export declare const InputEvent: { new(): InputEvent; };\n"
      "export interface SceneColor { r: number; g: number; b: number; a: number; "
      "}\n"
      "export interface Actor { addListener(listener: EventListener | null): "
      "boolean; removeListener(listener: EventListener | null): boolean; "
      "addCaptureListener(listener: EventListener | null): boolean; "
      "removeCaptureListener(listener: EventListener | null): boolean; "
      "getListeners(): ListenerList; getCaptureListeners(): ListenerList; "
      "clearListeners(): void; clear(): void; fire(event: Event): boolean; "
      "notify(event: Event, capture: boolean): boolean; "
      "addAction(action: SceneAction): void; "
      "removeAction(action: SceneAction | null): void; getActions(): "
      "SceneActionList; clearActions(): void; hasActions(): boolean; act(delta: "
      "number): void; getX(align?: number): number; getY(align?: number): number; "
      "setX(x: number, align?: number): void; setY(y: number, align?: number): "
      "void; getTop(): number; getRight(): number; setPosition(x: number, y: "
      "number, align?: number): void; moveBy(x: number, y: number): void; "
      "setSize(width: number, height: number): void; sizeBy(x: number, y?: "
      "number): void; setBounds(x: number, y: number, width: number, height: "
      "number): void; setScale(x: number, y?: number): void; scaleBy(x: number, "
      "y?: number): void; rotateBy(degrees: number): void; setOrigin(xOrAlign: "
      "number, y?: number): void; setColor(color: SceneColor): void; setColor(r: "
      "number, g: number, b: number, a: number): void; getColor(): SceneColor; "
      "getWidth(): number; getHeight(): number; getOriginX(): number; "
      "getOriginY(): number; getScaleX(): number; getScaleY(): number; "
      "getRotation(): number; setWidth(value: number): void; setHeight(value: "
      "number): void; setOriginX(value: number): void; setOriginY(value: number): "
      "void; setScaleX(value: number): void; setScaleY(value: number): void; "
      "setRotation(value: number): void; parentToLocalCoordinates<T extends "
      "SceneVector>(point: T): T; localToParentCoordinates<T extends "
      "SceneVector>(point: T): T; stageToLocalCoordinates<T extends "
      "SceneVector>(point: T): T; localToStageCoordinates<T extends "
      "SceneVector>(point: T): T; localToAscendantCoordinates<T extends "
      "SceneVector>(actor: Actor | null, point: T): T; localToActorCoordinates<T "
      "extends SceneVector>(actor: Actor, point: T): T; hasParent(): boolean; "
      "remove(): boolean; isDescendantOf(actor: Actor): boolean; "
      "isAscendantOf(actor: Actor): boolean; isVisible(): boolean; "
      "setVisible(visible: boolean): void; ancestorsVisible(): boolean; "
      "ascendantsVisible(): boolean; getTouchable(): SceneEnum; "
      "setTouchable(mode: SceneEnum): void; isTouchable(): boolean; hit(x: "
      "number, y: number, touchable: boolean): Actor | null; getName(): string | "
      "null; setName(name: string | null): void; getUserObject(): unknown; "
      "setUserObject(value: unknown): void; getDebug(): boolean; setDebug(value: "
      "boolean): void; debug(): Actor; getZIndex(): number; setZIndex(index: "
      "number): boolean; toFront(): void; toBack(): void; toString(): string; "
      "getParent(): Group | null; }\n"
      "export interface SceneChildren { readonly size: number; get(index: "
      "number): Actor; indexOf(actor: Actor, identity: boolean): number; begin(): "
      "Actor[]; end(): void; }\n"
      "export interface SceneBounds { x: number; y: number; width: number; "
      "height: number; }\n"
      "export interface Group extends Actor { clear(unfocus?: boolean): void; "
      "getParent(): Group | null; "
      "getChildren(): SceneChildren; hasChildren(): boolean; getChild(index: "
      "number): Actor; addActor(actor: Actor): void; addActorAt(index: number, "
      "actor: Actor): void; addActorBefore(before: Actor, actor: Actor): void; "
      "addActorAfter(after: Actor, actor: Actor): void; removeActor(actor: Actor, "
      "unfocus?: boolean): boolean; removeActorAt(index: number, unfocus: "
      "boolean): Actor; clearChildren(unfocus?: boolean): void; findActor(name: "
      "string): Actor | null; swapActor(first: number, second: number): boolean; "
      "swapActor(first: Actor, second: Actor): boolean; setTransform(value: "
      "boolean): void; isTransform(): boolean; getCullingArea(): SceneBounds | "
      "null; setCullingArea(area: SceneBounds | null): void; "
      "localToDescendantCoordinates<T extends SceneVector>(actor: Actor, point: "
      "T): T; setDebug(value: boolean, recursive?: boolean): void; debugAll(): "
      "Group; }\n"
      "export declare const Actor: { new(): Actor; };\n"
      "export declare const Group: { new(): Group; };\n"
      "export interface SceneAction { act(delta: number): boolean; restart(): "
      "void; reset(): void; setActor(actor: Actor | null): void; getActor(): "
      "Actor | null; setTarget(actor: Actor | null): void; getTarget(): Actor | "
      "null; toString(): string; }\n"
      "export interface SceneActionList { readonly size: number; get(index: "
      "number): SceneAction; }\n"
      "export interface SceneCurve { apply(alpha: number): number; }\n"
      "export interface SceneTemporal extends SceneAction { finish(): void; "
      "getDuration(): number; setDuration(value: number): void; getTime(): "
      "number; setTime(value: number): void; getInterpolation(): SceneCurve | "
      "null; setInterpolation(value: SceneCurve | null): void; isReverse(): "
      "boolean; setReverse(value: boolean): void; isComplete(): boolean; }\n"
      "export interface FloatAction extends SceneTemporal { getStart(): number; "
      "setStart(value: number): void; getEnd(): number; setEnd(value: number): "
      "void; getValue(): number; setValue(value: number): void; }\n"
      "export declare const FloatAction: { new(): FloatAction; new(start: number, "
      "end: number, duration?: number, interpolation?: SceneCurve | null): "
      "FloatAction; };\n"
      "export interface IntAction extends SceneTemporal { getStart(): number; "
      "setStart(value: number): void; getEnd(): number; setEnd(value: number): "
      "void; getValue(): number; setValue(value: number): void; }\n"
      "export declare const IntAction: { new(): IntAction; new(start: number, "
      "end: number, duration?: number, interpolation?: SceneCurve | null): "
      "IntAction; };\n"
      "export interface MoveToAction extends SceneTemporal { getX(): number; "
      "setX(value: number): void; getY(): number; setY(value: number): void; "
      "getAlignment(): number; setAlignment(value: number): void; getStartX(): "
      "number; getStartY(): number; setStartPosition(x: number, y: number): void; "
      "setPosition(x: number, y: number, align?: number): void; }\n"
      "export declare const MoveToAction: { new(): MoveToAction; };\n"
      "export interface SizeToAction extends SceneTemporal { getWidth(): number; "
      "setWidth(value: number): void; getHeight(): number; setHeight(value: "
      "number): void; setSize(width: number, height: number): void; }\n"
      "export declare const SizeToAction: { new(): SizeToAction; };\n"
      "export interface ScaleToAction extends SceneTemporal { getX(): number; "
      "setX(value: number): void; getY(): number; setY(value: number): void; "
      "setScale(x: number, y?: number): void; }\n"
      "export declare const ScaleToAction: { new(): ScaleToAction; };\n"
      "export interface RotateToAction extends SceneTemporal { getRotation(): "
      "number; setRotation(value: number): void; isUseShortestDirection(): "
      "boolean; setUseShortestDirection(value: boolean): void; }\n"
      "export declare const RotateToAction: { new(): RotateToAction; "
      "new(shortest: boolean): RotateToAction; };\n"
      "export interface AlphaAction extends SceneTemporal { getAlpha(): number; "
      "setAlpha(value: number): void;  getColor(): SceneColor | null; "
      "setColor(color: SceneColor | null): void; }\n"
      "export declare const AlphaAction: { new(): AlphaAction; };\n"
      "export interface ColorAction extends SceneTemporal { getEndColor(): "
      "SceneColor; setEndColor(color: SceneColor): void; getColor(): SceneColor | "
      "null; setColor(color: SceneColor | null): void; }\n"
      "export declare const ColorAction: { new(): ColorAction; };\n"
      "export interface MoveByAction extends SceneTemporal { getAmountX(): "
      "number; setAmountX(value: number): void; getAmountY(): number; "
      "setAmountY(value: number): void; setAmount(x: number, y: number): void; }\n"
      "export declare const MoveByAction: { new(): MoveByAction; };\n"
      "export interface SizeByAction extends SceneTemporal { getAmountWidth(): "
      "number; setAmountWidth(value: number): void; getAmountHeight(): number; "
      "setAmountHeight(value: number): void; setAmount(width: number, height: "
      "number): void; }\n"
      "export declare const SizeByAction: { new(): SizeByAction; };\n"
      "export interface ScaleByAction extends SceneTemporal { getAmountX(): "
      "number; setAmountX(value: number): void; getAmountY(): number; "
      "setAmountY(value: number): void; setAmount(x: number, y?: number): void; }\n"
      "export declare const ScaleByAction: { new(): ScaleByAction; };\n"
      "export interface RotateByAction extends SceneTemporal { getAmount(): "
      "number; setAmount(value: number): void; }\n"
      "export declare const RotateByAction: { new(): RotateByAction; };\n"
      "export interface VisibleAction extends SceneAction { isVisible(): boolean; "
      "setVisible(visible: boolean): void; }\n"
      "export declare const VisibleAction: { new(): VisibleAction; };\n"
      "export interface TouchableAction extends SceneAction { getTouchable(): "
      "SceneEnum | null; setTouchable(value: SceneEnum | null): void; }\n"
      "export declare const TouchableAction: { new(): TouchableAction; };\n"
      "export interface RemoveActorAction extends SceneAction {  }\n"
      "export declare const RemoveActorAction: { new(): RemoveActorAction; };\n"
      "export interface ParallelAction extends SceneAction { getActions(): "
      "SceneActionList; addAction(action: SceneAction): void; }\n"
      "export declare const ParallelAction: { new(): ParallelAction; new(a0: "
      "SceneAction): ParallelAction; new(a0: SceneAction, a1: SceneAction): "
      "ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction): "
      "ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction, a3: "
      "SceneAction): ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: "
      "SceneAction, a3: SceneAction, a4: SceneAction): ParallelAction; };\n"
      "export interface SequenceAction extends SceneAction { getActions(): "
      "SceneActionList; addAction(action: SceneAction): void; }\n"
      "export declare const SequenceAction: { new(): SequenceAction; new(a0: "
      "SceneAction): SequenceAction; new(a0: SceneAction, a1: SceneAction): "
      "SequenceAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction): "
      "SequenceAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction, a3: "
      "SceneAction): SequenceAction; new(a0: SceneAction, a1: SceneAction, a2: "
      "SceneAction, a3: SceneAction, a4: SceneAction): SequenceAction; };\n"
      "export interface AddAction extends SceneAction { getAction(): SceneAction "
      "| null; setAction(value: SceneAction | null): void; }\n"
      "export declare const AddAction: { new(): AddAction; };\n"
      "export interface RemoveAction extends SceneAction { getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; }\n"
      "export declare const RemoveAction: { new(): RemoveAction; };\n"
      "export interface DelayAction extends SceneAction { getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; finish(): "
      "void; getTime(): number; setTime(time: number): void; getDuration(): "
      "number; setDuration(duration: number): void; }\n"
      "export declare const DelayAction: { new(duration?: number): DelayAction; "
      "};\n"
      "export interface TimeScaleAction extends SceneAction { getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; "
      "getScale(): number; setScale(value: number): void; }\n"
      "export declare const TimeScaleAction: { new(): TimeScaleAction; };\n"
      "export interface AfterAction extends SceneAction { getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; }\n"
      "export declare const AfterAction: { new(): AfterAction; };\n"
      "export interface Actions { moveTo(x: number, y: number): MoveToAction; "
      "moveTo(x: number, y: number, duration: number): MoveToAction; moveTo(x: "
      "number, y: number, duration: number, curve: SceneCurve | null): "
      "MoveToAction; moveToAligned(x: number, y: number, align: number): "
      "MoveToAction; moveToAligned(x: number, y: number, align: number, duration: "
      "number): MoveToAction; moveToAligned(x: number, y: number, align: number, "
      "duration: number, curve: SceneCurve | null): MoveToAction; moveBy(x: "
      "number, y: number): MoveByAction; moveBy(x: number, y: number, duration: "
      "number): MoveByAction; moveBy(x: number, y: number, duration: number, "
      "curve: SceneCurve | null): MoveByAction; sizeTo(x: number, y: number): "
      "SizeToAction; sizeTo(x: number, y: number, duration: number): "
      "SizeToAction; sizeTo(x: number, y: number, duration: number, curve: "
      "SceneCurve | null): SizeToAction; sizeBy(x: number, y: number): "
      "SizeByAction; sizeBy(x: number, y: number, duration: number): "
      "SizeByAction; sizeBy(x: number, y: number, duration: number, curve: "
      "SceneCurve | null): SizeByAction; scaleTo(x: number, y: number): "
      "ScaleToAction; scaleTo(x: number, y: number, duration: number): "
      "ScaleToAction; scaleTo(x: number, y: number, duration: number, curve: "
      "SceneCurve | null): ScaleToAction; scaleBy(x: number, y: number): "
      "ScaleByAction; scaleBy(x: number, y: number, duration: number): "
      "ScaleByAction; scaleBy(x: number, y: number, duration: number, curve: "
      "SceneCurve | null): ScaleByAction; rotateTo(r: number): RotateToAction; "
      "rotateTo(r: number, duration: number): RotateToAction; rotateTo(r: number, "
      "duration: number, curve: SceneCurve | null): RotateToAction; rotateBy(r: "
      "number): RotateByAction; rotateBy(r: number, duration: number): "
      "RotateByAction; rotateBy(r: number, duration: number, curve: SceneCurve | "
      "null): RotateByAction; color(color: SceneColor): ColorAction; color(color: "
      "SceneColor, duration: number): ColorAction; color(color: SceneColor, "
      "duration: number, curve: SceneCurve | null): ColorAction; alpha(r: "
      "number): AlphaAction; alpha(r: number, duration: number): AlphaAction; "
      "alpha(r: number, duration: number, curve: SceneCurve | null): AlphaAction; "
      "fadeIn(duration: number): AlphaAction; fadeIn(duration: number, curve: "
      "SceneCurve | null): AlphaAction; fadeOut(duration: number): AlphaAction; "
      "fadeOut(duration: number, curve: SceneCurve | null): AlphaAction; "
      "parallel(): ParallelAction; parallel(a0: SceneAction): ParallelAction; "
      "parallel(a0: SceneAction, a1: SceneAction): ParallelAction; parallel(a0: "
      "SceneAction, a1: SceneAction, a2: SceneAction): ParallelAction; "
      "parallel(a0: SceneAction, a1: SceneAction, a2: SceneAction, a3: "
      "SceneAction): ParallelAction; parallel(a0: SceneAction, a1: SceneAction, "
      "a2: SceneAction, a3: SceneAction, a4: SceneAction): ParallelAction; "
      "parallel(actions: SceneAction[]): ParallelAction; sequence(): "
      "SequenceAction; sequence(a0: SceneAction): SequenceAction; sequence(a0: "
      "SceneAction, a1: SceneAction): SequenceAction; sequence(a0: SceneAction, "
      "a1: SceneAction, a2: SceneAction): SequenceAction; sequence(a0: "
      "SceneAction, a1: SceneAction, a2: SceneAction, a3: SceneAction): "
      "SequenceAction; sequence(a0: SceneAction, a1: SceneAction, a2: "
      "SceneAction, a3: SceneAction, a4: SceneAction): SequenceAction; "
      "sequence(actions: SceneAction[]): SequenceAction; show(): VisibleAction; "
      "hide(): VisibleAction; visible(show: boolean): VisibleAction; "
      "touchable(mode: SceneEnum): TouchableAction; removeActor(): "
      "RemoveActorAction; removeActor(actor: Actor): RemoveActorAction; "
      "delay(seconds: number): DelayAction; delay(seconds: number, child: "
      "SceneAction): DelayAction; timeScale(scale: number, child: SceneAction): "
      "TimeScaleAction; after(child: SceneAction): AfterAction; addAction(child: "
      "SceneAction): AddAction; addAction(child: SceneAction, target: Actor): "
      "AddAction; removeAction(child: SceneAction): RemoveAction; "
      "removeAction(child: SceneAction, target: Actor): RemoveAction; "
      "targeting(actor: Actor, child: SceneAction): SceneAction; }\n"
      "export declare const Actions: Actions;\n"
      "export interface Value { get(): number; get(context: Actor | null): "
      "number; }\n"
      "export interface Fixed extends Value { toString(): string; }\n"
      "export declare const Fixed: { new(value: number): Fixed; valueOf(value: "
      "number): Fixed; };\n"
      "export declare const Value: { readonly zero: Fixed; minWidth: Value; "
      "minHeight: Value; prefWidth: Value; prefHeight: Value; maxWidth: Value; "
      "maxHeight: Value; percentWidth(percent: number): Value; "
      "percentWidth(percent: number, actor: Actor): Value; percentHeight(percent: "
      "number): Value; percentHeight(percent: number, actor: Actor): Value; };\n"
      "export interface Cell { minWidth(value: number | Value): Cell; "
      "getMinWidth(): number; getMinWidthValue(): Value; minHeight(value: number "
      "| Value): Cell; getMinHeight(): number; getMinHeightValue(): Value; "
      "prefWidth(value: number | Value): Cell; getPrefWidth(): number; "
      "getPrefWidthValue(): Value; prefHeight(value: number | Value): Cell; "
      "getPrefHeight(): number; getPrefHeightValue(): Value; maxWidth(value: "
      "number | Value): Cell; getMaxWidth(): number; getMaxWidthValue(): Value; "
      "maxHeight(value: number | Value): Cell; getMaxHeight(): number; "
      "getMaxHeightValue(): Value; spaceTop(value: number | Value): Cell; "
      "getSpaceTop(): number; getSpaceTopValue(): Value; spaceLeft(value: number "
      "| Value): Cell; getSpaceLeft(): number; getSpaceLeftValue(): Value; "
      "spaceBottom(value: number | Value): Cell; getSpaceBottom(): number; "
      "getSpaceBottomValue(): Value; spaceRight(value: number | Value): Cell; "
      "getSpaceRight(): number; getSpaceRightValue(): Value; padTop(value: number "
      "| Value): Cell; getPadTop(): number; getPadTopValue(): Value; "
      "padLeft(value: number | Value): Cell; getPadLeft(): number; "
      "getPadLeftValue(): Value; padBottom(value: number | Value): Cell; "
      "getPadBottom(): number; getPadBottomValue(): Value; padRight(value: number "
      "| Value): Cell; getPadRight(): number; getPadRightValue(): Value; "
      "width(value: number | Value): Cell; height(value: number | Value): Cell; "
      "size(value: number | Value): Cell; size(width: number, height: number): "
      "Cell; size(width: Value, height: Value): Cell; minSize(value: number | "
      "Value): Cell; minSize(width: number, height: number): Cell; minSize(width: "
      "Value, height: Value): Cell; prefSize(value: number | Value): Cell; "
      "prefSize(width: number, height: number): Cell; prefSize(width: Value, "
      "height: Value): Cell; maxSize(value: number | Value): Cell; maxSize(width: "
      "number, height: number): Cell; maxSize(width: Value, height: Value): Cell; "
      "space(value: number | Value): Cell; space(top: number, left: number, "
      "bottom: number, right: number): Cell; space(top: Value, left: Value, "
      "bottom: Value, right: Value): Cell; pad(value: number | Value): Cell; "
      "pad(top: number, left: number, bottom: number, right: number): Cell; "
      "pad(top: Value, left: Value, bottom: Value, right: Value): Cell; fill(): "
      "Cell; fillX(): Cell; fillY(): Cell; fill(both: boolean): Cell; fill(x: "
      "number, y: number): Cell; fill(x: boolean, y: boolean): Cell; expand(): "
      "Cell; expandX(): Cell; expandY(): Cell; expand(x: number, y: number): "
      "Cell; expand(x: boolean, y: boolean): Cell; grow(): Cell; growX(): Cell; "
      "growY(): Cell; uniform(): Cell; uniformX(): Cell; uniformY(): Cell; "
      "uniform(both: boolean): Cell; uniform(x: boolean, y: boolean): Cell; "
      "getPadX(): number; getFillX(): number; getExpandX(): number; "
      "getUniformX(): boolean | null; getPadY(): number; getFillY(): number; "
      "getExpandY(): number; getUniformY(): boolean | null; center(): Cell; "
      "left(): Cell; top(): Cell; right(): Cell; bottom(): Cell; align(align: "
      "number): Cell; getAlign(): number; colspan(columns: number): Cell; "
      "getColspan(): number; setActorBounds(x: number, y: number, width: number, "
      "height: number): void; setActorX(value: number): void; getActorX(): "
      "number; setActorY(value: number): void; getActorY(): number; "
      "setActorWidth(value: number): void; getActorWidth(): number; "
      "setActorHeight(value: number): void; getActorHeight(): number; reset(): "
      "void; }\n"
      "export declare const Cell: { new(): Cell; defaults(): Cell; };\n"
      "export interface Layout { getMinWidth(): number; "
      "getMinHeight(): number; getPrefWidth(): number; getPrefHeight(): number; "
      "getMaxWidth(): number; getMaxHeight(): number; layout(): void; "
      "setLayoutEnabled(enabled: boolean): void; setFillParent(fill: boolean): "
      "void; validate(): void; invalidate(): void; invalidateHierarchy(): void; "
      "pack(): void; }\n"
      "export interface Widget extends Actor, Layout { needsLayout(): boolean; }\n"
      "export interface WidgetGroup extends Group, Layout { needsLayout(): boolean; }\n"
      "export declare const Widget: { new(): Widget; };\n"
      "export declare const WidgetGroup: { new(): WidgetGroup; new(actors: "
      "Actor[]): WidgetGroup; new(...actors: Actor[]): WidgetGroup; };\n"
      "export interface SceneDrawable { getMinWidth(): number; getMinHeight(): "
      "number; getTopHeight(): number; getBottomHeight(): number; getLeftWidth(): "
      "number; getRightWidth(): number; }\n"
      "export interface Container extends WidgetGroup { getActor(): Actor | null; "
      "setActor(actor: Actor | null): void; getBackground(): SceneDrawable | "
      "null; setBackground(background: SceneDrawable | null): void; "
      "setBackground(background: SceneDrawable | null, adjustPadding: boolean): "
      "void; background(background: SceneDrawable | null): Container; clip(): "
      "Container; clip(enabled: boolean): Container; getClip(): boolean; "
      "setClip(enabled: boolean): void; setRound(round: boolean): void; "
      "minWidth(value: number | Value): Container; minHeight(value: number | "
      "Value): Container; getMinHeightValue(): Value; prefWidth(value: number | "
      "Value): Container; getPrefWidthValue(): Value; prefHeight(value: number | "
      "Value): Container; getPrefHeightValue(): Value; maxWidth(value: number | "
      "Value): Container; getMaxWidthValue(): Value; maxHeight(value: number | "
      "Value): Container; getMaxHeightValue(): Value; padTop(value: number | "
      "Value): Container; getPadTop(): number; getPadTopValue(): Value; "
      "padLeft(value: number | Value): Container; getPadLeft(): number; "
      "getPadLeftValue(): Value; padBottom(value: number | Value): Container; "
      "getPadBottom(): number; getPadBottomValue(): Value; padRight(value: number "
      "| Value): Container; getPadRight(): number; getPadRightValue(): Value; "
      "width(value: number | Value): Container; height(value: number | Value): "
      "Container; size(value: number | Value): Container; size(width: number, "
      "height: number): Container; size(width: Value, height: Value): Container; "
      "minSize(value: number | Value): Container; minSize(width: number, height: "
      "number): Container; minSize(width: Value, height: Value): Container; "
      "prefSize(value: number | Value): Container; prefSize(width: number, "
      "height: number): Container; prefSize(width: Value, height: Value): "
      "Container; maxSize(value: number | Value): Container; maxSize(width: "
      "number, height: number): Container; maxSize(width: Value, height: Value): "
      "Container; pad(value: number | Value): Container; pad(top: number, left: "
      "number, bottom: number, right: number): Container; pad(top: Value, left: "
      "Value, bottom: Value, right: Value): Container; fill(): Container; "
      "fillX(): Container; fillY(): Container; fill(both: boolean): Container; "
      "fill(x: number, y: number): Container; fill(x: boolean, y: boolean): "
      "Container; getPadX(): number; getFillX(): number; getPadY(): number; "
      "getFillY(): number; center(): Container; left(): Container; top(): "
      "Container; right(): Container; bottom(): Container; align(align: number): "
      "Container; getAlign(): number; }\n"
      "export declare const Container: { new(): Container; new(actor: Actor | "
      "null): Container; };\n"
      "export interface HorizontalGroup extends WidgetGroup { setRound(value: "
      "boolean): void; getRows(): number; padTop(value: number): HorizontalGroup; "
      "getPadTop(): number; padLeft(value: number): HorizontalGroup; "
      "getPadLeft(): number; padBottom(value: number): HorizontalGroup; "
      "getPadBottom(): number; padRight(value: number): HorizontalGroup; "
      "getPadRight(): number; space(value: number): HorizontalGroup; getSpace(): "
      "number; wrapSpace(value: number): HorizontalGroup; getWrapSpace(): number; "
      "fill(value?: number): HorizontalGroup; getFill(): number; reverse(value?: "
      "boolean): HorizontalGroup; getReverse(): boolean; expand(value?: boolean): "
      "HorizontalGroup; getExpand(): boolean; wrap(value?: boolean): "
      "HorizontalGroup; getWrap(): boolean; wrapReverse(value?: boolean): "
      "HorizontalGroup; getWrapReverse(): boolean; grow(): HorizontalGroup; "
      "pad(all: number): HorizontalGroup; pad(top: number,left: number,bottom: "
      "number,right: number): HorizontalGroup; getAlign(): number; align(align: "
      "number): HorizontalGroup; rowAlign(align: number): HorizontalGroup; "
      "center(): HorizontalGroup; rowCenter(): HorizontalGroup; top(): "
      "HorizontalGroup; rowTop(): HorizontalGroup; bottom(): HorizontalGroup; "
      "rowBottom(): HorizontalGroup; left(): HorizontalGroup; rowLeft(): "
      "HorizontalGroup; right(): HorizontalGroup; rowRight(): HorizontalGroup; }\n"
      "export declare const HorizontalGroup: { new(): HorizontalGroup; };\n"
      "export interface VerticalGroup extends WidgetGroup { setRound(value: "
      "boolean): void; getColumns(): number; padTop(value: number): "
      "VerticalGroup; getPadTop(): number; padLeft(value: number): VerticalGroup; "
      "getPadLeft(): number; padBottom(value: number): VerticalGroup; "
      "getPadBottom(): number; padRight(value: number): VerticalGroup; "
      "getPadRight(): number; space(value: number): VerticalGroup; getSpace(): "
      "number; wrapSpace(value: number): VerticalGroup; getWrapSpace(): number; "
      "fill(value?: number): VerticalGroup; getFill(): number; reverse(value?: "
      "boolean): VerticalGroup; getReverse(): boolean; expand(value?: boolean): "
      "VerticalGroup; getExpand(): boolean; wrap(value?: boolean): VerticalGroup; "
      "getWrap(): boolean; grow(): VerticalGroup; pad(all: number): "
      "VerticalGroup; pad(top: number,left: number,bottom: number,right: number): "
      "VerticalGroup; getAlign(): number; align(align: number): VerticalGroup; "
      "columnAlign(align: number): VerticalGroup; center(): VerticalGroup; "
      "columnCenter(): VerticalGroup; top(): VerticalGroup; columnTop(): "
      "VerticalGroup; bottom(): VerticalGroup; columnBottom(): VerticalGroup; "
      "left(): VerticalGroup; columnLeft(): VerticalGroup; right(): "
      "VerticalGroup; columnRight(): VerticalGroup; }\n"
      "export declare const VerticalGroup: { new(): VerticalGroup; };\n");
  zxv_export("Event", zxv_bind(scene_event_new, zxv_boolean(0)));
  zxv_export("InputEvent", zxv_bind(scene_event_new, zxv_boolean(1)));
  zxv_export("Type", scene_input_types());
  zxv_export("InputListener", u_bind(listener_new, zxv_null(), INPUT_BASE, 0));
  zxv_export("DragListener", u_bind(listener_new, zxv_null(), INPUT_DRAG, 0));
  zx_value listener_config = zxv_object();
  zx_value click = u_bind(listener_new, listener_config, INPUT_CLICK, 0);
  u_set(listener_config, "click", click);
  u_number(click, "visualPressedDuration", 0.1f);
  zxv_export("ClickListener", click);
  zxv_export("Payload", zxv_bind(payload_new, zxv_null()));
  zx_value modes = zxv_import("./contracts.c", "Touchable");
  zxv_export("Actor", u_bind(scene_actor_new, modes, 0, 0));
  zxv_export("Group", u_bind(scene_actor_new, modes, 1, 0));
  zxv_export("FloatAction",
             u_bind(scene_action_new, zxv_string("Float"), ACT_FLOAT, 0));
  zxv_export("IntAction", u_bind(scene_action_new, zxv_string("Int"), ACT_INT, 0));
  zxv_export("MoveToAction",
             u_bind(scene_action_new, zxv_string("MoveTo"), ACT_MOVE, 0));
  zxv_export("SizeToAction",
             u_bind(scene_action_new, zxv_string("SizeTo"), ACT_SIZE, 0));
  zxv_export("ScaleToAction",
             u_bind(scene_action_new, zxv_string("ScaleTo"), ACT_SCALE, 0));
  zxv_export("RotateToAction",
             u_bind(scene_action_new, zxv_string("RotateTo"), ACT_ROTATE, 0));
  zxv_export("AlphaAction",
             u_bind(scene_action_new, zxv_string("Alpha"), ACT_ALPHA, 0));
  zxv_export("ColorAction",
             u_bind(scene_action_new, zxv_string("Color"), ACT_COLOR, 0));
  zxv_export("MoveByAction",
             u_bind(scene_action_new, zxv_string("MoveBy"), ACT_MOVE_BY, 0));
  zxv_export("SizeByAction",
             u_bind(scene_action_new, zxv_string("SizeBy"), ACT_SIZE_BY, 0));
  zxv_export("ScaleByAction",
             u_bind(scene_action_new, zxv_string("ScaleBy"), ACT_SCALE_BY, 0));
  zxv_export("RotateByAction",
             u_bind(scene_action_new, zxv_string("RotateBy"), ACT_ROTATE_BY, 0));
  zxv_export("VisibleAction",
             u_bind(scene_action_new, zxv_string("Visible"), ACT_VISIBLE, 0));
  zxv_export("TouchableAction",
             u_bind(scene_action_new, zxv_string("Touchable"), ACT_TOUCH, 0));
  zxv_export("RemoveActorAction",
             u_bind(scene_action_new, zxv_string("RemoveActor"), ACT_REMOVE, 0));
  zxv_export("ParallelAction",
             u_bind(scene_action_new, zxv_string("Parallel"), ACT_PARALLEL, 0));
  zxv_export("SequenceAction",
             u_bind(scene_action_new, zxv_string("Sequence"), ACT_SEQUENCE, 0));
  zxv_export("AddAction", u_bind(scene_action_new, zxv_string("Add"), ACT_ADD, 0));
  zxv_export("RemoveAction",
             u_bind(scene_action_new, zxv_string("Remove"), ACT_REMOVE_ACTION, 0));
  zxv_export("DelayAction",
             u_bind(scene_action_new, zxv_string("Delay"), ACT_DELAY, 0));
  zxv_export("TimeScaleAction",
             u_bind(scene_action_new, zxv_string("TimeScale"), ACT_TIME_SCALE, 0));
  zxv_export("AfterAction",
             u_bind(scene_action_new, zxv_string("After"), ACT_AFTER, 0));
  zxv_export("Actions", scene_factories());
  zx_value cache = zxv_array();
  zx_value values = layout_values(cache);
  zx_value fixed = zxv_bind(layout_fixed_new, zxv_null());
  u_set(fixed, "valueOf", zxv_bind(layout_fixed_new, cache));
  zxv_export("Value", values);
  zxv_export("Fixed", fixed);
  zxv_export("Cell", layout_cell_constructor(cache, values));
  zxv_export("Widget", u_bind(widget_new, modes, 0, 0));
  zxv_export("WidgetGroup", u_bind(widget_new, modes, 1, 0));
  zxv_export("Container", zxv_bind(container_new, zxv_list(modes, values, cache)));
  zxv_export("HorizontalGroup", u_bind(flow_new, modes, 0, 0));
  zxv_export("VerticalGroup", u_bind(flow_new, modes, 1, 0));
}
