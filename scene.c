#include "value.h"
#include "type_registry.h"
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
  return zxv_method0(value, "__sceneActor");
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

/* The same for all objects of a class. */
static void scene_share_read(zx_value methods, const char *key, const char *getter) {
  gdx_share_with(methods, getter, scene_get, zxv_list(zxv_string(key)));
}

static void scene_share_set(zx_value methods, const char *key, const char *setter,
                            int kind) {
  gdx_share_with(methods, setter, scene_set,
                 zxv_list(zxv_string(key), zxv_number(kind)));
}

static void scene_share_property(zx_value methods, const char *key, const char *getter,
                                 const char *setter, int kind) {
  scene_share_read(methods, key, getter);
  scene_share_set(methods, key, setter, kind);
}

#define SCENE_BASE "com.badlogic.gdx.scenes.scene2d."
#include "scene_event.h"
#include "scene_dispatch.h"
#include "scene_click.h"
#include "scene_hooks.h"
#include "scene_transform.h"
#include "scene_actions.h"
#include "scene_factories.h"
#include "scene_ticks.h"
/* Constructors install these draw methods, which scene_draw.h defines once every
 * widget helper is available. */
#define DRAW_METHOD(name) static zx_value name(zx_value self, zx_value args)
DRAW_METHOD(actor_draw);
DRAW_METHOD(group_draw);
DRAW_METHOD(widget_draw);
DRAW_METHOD(table_draw);
DRAW_METHOD(button_draw);
DRAW_METHOD(bar_draw);
DRAW_METHOD(pane_draw);
DRAW_METHOD(scroll_draw);
DRAW_METHOD(select_pane_draw);
DRAW_METHOD(stage_draw);
DRAW_METHOD(scene_clip);
DRAW_METHOD(actor_first_ascendant);
DRAW_METHOD(actor_draw_debug);
DRAW_METHOD(stage_dispose);
static void stage_draw_debug(zx_value stage);
static void debug_table_rects(zx_value self, zx_value cols, zx_value rows, float x,
                              float y);
static zx_value value_new(zx_value unused, zx_value args);
#include "scene_group.h"
#include "scene_values.h"
#include "scene_cells.h"
#include "scene_widgets.h"
#include "scene_container.h"
#include "scene_flow.h"

static zx_value scene_change(zx_value actor) {
  zx_value event = scene_event_new(zxv_boolean(0), zxv_array());
  gdx_identify(event, SCENE_BASE "utils.ChangeListener.ChangeEvent");
  return zxv_method1(actor, "fire", event);
}

#include "scene_skin.h"
#include "scene_controls.h"
#include "scene_touchpad.h"
#include "scene_stage.h"
#include "scene_label.h"
#include "scene_table.h"
#include "scene_button.h"
#include "scene_panels.h"
#include "scene_image_button.h"
#include "scene_text_button.h"
#include "scene_scroll.h"
#include "scene_selection.h"
#include "scene_slider.h"
#include "scene_array_selection.h"
#include "scene_list.h"
#include "scene_select_box.h"
#include "scene_text_field.h"
#include "scene_draw.h"
#include "scene_debug_draw.h"
#include "scene_tree.h"
#include "scene_window.h"
#include "scene_dialog.h"
#include "scene_tooltip.h"
#include "scene_gesture.h"
#include "scene_drag_drop.h"
#include "scene_particle.h"
#include "scene_interfaces.h"
#include "scene_hook_table.h"

static void zx_module_init(void) {
  scene_hooks_fill();
  action_hooks_fill();
  control_hooks_fill();
  pane_hooks_fill();
  field_hooks_fill();
  zxv_type_source(
      "import type { CharArray, FloatArray } from \"./arrays.c\";\n"
      "import type { DelayedRemovalArray } from \"./collections.c\";\n"
      "import type { GdxArray, PoolManager } from \"./collections.c\";\n"
      "import type { OrderedSet } from \"./collections.c\";\n"
      "import type { SnapshotArray } from \"./collections.c\";\n"
      "import type { Color } from \"./color.c\";\n"
      "import type { Justify } from \"./contracts.c\";\n"
      "import type { Matrix4 } from \"./math.c\";\n"
      "import type { ShapeRenderer } from \"./shapes.c\";\n"
      "import type { Batch, TextureAtlas } from \"./contracts.c\";\n"
      "import type { NinePatch } from \"./contracts.c\";\n"
      "import type { Sprite } from \"./contracts.c\";\n"
      "import type { TextureRegion } from \"./contracts.c\";\n"
      "import type { Rectangle } from \"./gdx.c\";\n"
      "import type { Camera } from \"./vector3.c\";\n"
      "import type { Drawable } from \"./records.c\";\n"
      "import type { ButtonStyle, TextButtonStyle, ImageButtonStyle, "
      "ImageTextButtonStyle, CheckBoxStyle, SliderStyle } from \"./records.c\";\n"
      "import type { BitmapFont, BitmapFontCache, GlyphLayout, LabelStyle } from "
      "\"./records.c\";\n"
      "import type { TiledDrawable } from \"./records.c\";\n"
      "export interface Skin extends TableSkin "
      "{dispose():void;getJsonLoader(file:any):any;getJsonClassTags():any;add(name:"
      "string,resource:unknown,type?:"
      "unknown):void;remove(name:string,type:"
      "unknown):void;get(type:unknown):any;get(name:string,type:unknown):any;optional("
      "name:string,type:unknown):any;has(name:string,type:unknown):boolean;getAll(type:"
      "unknown):any;find(resource:unknown):string|null;getColor(name:string):"
      "Color;getTiledDrawable(name:string):TiledDrawable;getPatch(name:string):"
      "NinePatch;getSprite(name:string):Sprite;"
      "newDrawable(source:string|SceneDrawable,tint?:SceneColor):Drawable;"
      "newDrawable(source:string|SceneDrawable,r:number,g:number,b:number,a:number):"
      "Drawable;getFont(name:string):any;scale(d:SceneDrawable):void;setScale(v:"
      "number):void;setEnabled(actor:Actor|Styleable,enabled:boolean):void;"
      "setEnabledReflection("
      "actor:Actor,enabled:boolean):void;getAtlas():TextureAtlas|null;addRegions(atlas:"
      "unknown):"
      "void; load(file:unknown):void; getRegion(name:string):TextureRegion; "
      "getRegions(name:string):GdxArray<TextureRegion>|null;} export interface "
      "SkinTile extends SceneDrawable "
      "{getScale():number;getAlign():number;getName():string|null;} export interface "
      "SkinSprite {getWidth():number;getHeight():number;} export interface SkinRegion "
      "extends ImageRegion {getTexture():unknown;} export declare const "
      "Skin:{new(atlas?:unknown):Skin;new(file:unknown,atlas:unknown):Skin;}; "
      "export declare const "
      "UIUtils:{readonly isMac:boolean; readonly isLinux:boolean; readonly "
      "isWindows:boolean; readonly isAndroid:boolean; readonly isIos:boolean; "
      "left(button?:number):boolean; "
      "right(button?:number):boolean; middle(button?:number):boolean; "
      "alt(key?:number):boolean; shift(key?:number):boolean; ctrl(key?:number):"
      "boolean;}; "
      "export interface "
      "SelectionArray<T>{size:number;get(i:number):T;add(v:T):void;peek():T;"
      "swap(a:number,b:number):void;toString():"
      "string;} "
      "export interface "
      "SelectionIterator<T>{next():T;remove():void;hasNext():boolean;} export "
      "interface "
      "SelectionItems<T>{size:number;add(v:T):boolean;remove(v:T):boolean;contains(v:T)"
      ":boolean;first():T;clear():void;orderedItems():SelectionArray<T>;iterator():"
      "SelectionIterator<T>;} "
      "export interface "
      "Selection<T>{"
      "changed():void;"
      "items():OrderedSet<T>;iterator():SelectionIterator<T>;toString("
      "):string;toArray(array?:GdxArray<T>):GdxArray<T>;size():number;"
      "isEmpty():boolean;notEmpty():boolean;hasItems():boolean;first():T|null;"
      "getLastSelected():T|null;contains(item:T|null):boolean;add(item:T|null):void;"
      "remove(item:T|null):void;choose(item:T|null):void;set(item:T|null):void;addAll("
      "items:SelectionArray<T>):void;setAll(items:SelectionArray<T>):void;removeAll("
      "items:SelectionArray<T>):void;clear():void;setActor(actor:Actor|null):void;"
      "fireChangeEvent():boolean;isDisabled():boolean;setDisabled(value:boolean):void;"
      "getToggle():boolean;setToggle(value:boolean):void;getMultiple():boolean;"
      "setMultiple(value:boolean):void;getRequired():boolean;setRequired(value:boolean)"
      ":void;getProgrammaticChangeEvents():boolean;setProgrammaticChangeEvents(value:"
      "boolean):void;} "
      "export declare const Selection:{new<T>():Selection<T>}; "
      "export interface ArraySelection<T> extends "
      "Selection<T>{getRangeSelect():boolean;setRangeSelect(enabled:boolean):void;"
      "validate():void;} "
      "export declare const "
      "ArraySelection:{new<T>(items:SelectionArray<T>):ArraySelection<T>}; "
      "export interface ImageScaling { "
      "apply(w:number,h:number,tw:number,th:number):{x:number;y:number}; } "
      "interface ImageRegion {getRegionWidth():number;getRegionHeight():number;} "
      "interface ImageTexture {getWidth():number;getHeight():number;dispose():void;} "
      "interface ImagePatch {getTotalWidth():number;getTotalHeight():number;} "
      "export interface Image extends Widget { "
      "draw(batch:unknown,parentAlpha:number):void; "
      "getDrawable():Drawable|null; "
      "setDrawable(d:SceneDrawable|null):void; setDrawable(skin:TableSkin,name:"
      "string):void; getAlign():number; "
      "setAlign(a:number):void; setScaling(s:ImageScaling|null):void; "
      "getImageX():number; getImageY():number; getImageWidth():number; "
      "getImageHeight():number; } export declare const "
      "Image:{new(skin:Skin,name:string):Image;new(source:ImageTexture|ImagePatch|"
      "ImageRegion):Image;new(d?:"
      "SceneDrawable|null,s?:ImageScaling,align?:number):Image}; "
      "export interface PaneStyle {handle:SceneDrawable|null;} export "
      "interface SplitPane extends WidgetGroup {"
      "clampSplitAmount():void;"
      " getStyle():PaneStyle; "
      "setStyle(s:PaneStyle):void; setFirstWidget(a:Actor|null):void; "
      "setSecondWidget(a:Actor|null):void; setSplitAmount(x:number):void; "
      "getSplitAmount():number; setMinSplitAmount(x:number):void; "
      "getMinSplitAmount():number; setMaxSplitAmount(x:number):void; "
      "getMaxSplitAmount():number; setVertical(v:boolean):void; "
      "isVertical():boolean; isCursorOverHandle():boolean; } export declare "
      "const "
      "SplitPane:{new(a:Actor|null,b:Actor|null,v:boolean,s:PaneStyle|Skin,name?:"
      "string):SplitPane}; "
      "export interface ScrollStyle { background: SceneDrawable|null; corner: "
      "SceneDrawable|null; hScroll:SceneDrawable|null; hScrollKnob:SceneDrawable|null; "
      "vScroll:SceneDrawable|null; vScrollKnob:SceneDrawable|null; }\n"
      "export interface ScrollPane extends WidgetGroup {"
      "addCaptureListener():void;addCaptureListener("
      "listener:EventListener):boolean;getFlickScrollListener("
      "):ActorGestureListener;addScrollListener():void;drawScrollBars(batch:Batch,"
      "r:number,g:number,b:number,a:number):void;scrollX(pixels:number):void;"
      "scrollY(pixels:number):void;visualScrollX(pixels:number):void;visualScrollY("
      "pixels:number):void;getMouseWheelX():number;getMouseWheelY():number;"
      "smoothScroll(difference:number,delta:number):number;"
      " getActor():Actor|null; "
      "setActor(actor:Actor|null):void; getWidget():Actor|null; "
      "cancelTouchFocus():void; setCancelTouchFocus(cancel:boolean):void; "
      "setWidget(actor:Actor|null):void; getStyle():ScrollStyle; "
      "setStyle(style:ScrollStyle):void; "
      "getScrollX():number; getScrollY():number; setScrollX(amount:number):void; "
      "setScrollY(amount:number):void; getMaxX():number; getMaxY():number; "
      "getScrollWidth():number; getScrollHeight():number; getScrollBarWidth():number; "
      "getScrollBarHeight():number; "
      "getScrollPercentX():number; getScrollPercentY():number; "
      "setScrollPercentX(amount:number):void; setScrollPercentY(amount:number):void; "
      "getVisualScrollX():number; getVisualScrollY():number; "
      "getVisualScrollPercentX():number; getVisualScrollPercentY():number; "
      "updateVisualScroll():void; "
      "setScrollingDisabled(x:boolean,y:boolean):void; isScrollingDisabledX():boolean; "
      "isScrollingDisabledY():boolean; isScrollX():boolean; isScrollY():boolean; "
      "isLeftEdge():boolean; isRightEdge():boolean; isTopEdge():boolean; "
      "isBottomEdge():boolean; "
      "setForceScroll(x:boolean,y:boolean):void; isForceScrollX():boolean; "
      "isForceScrollY():boolean; setOverscroll(x:boolean,y:boolean):void; "
      "setupOverscroll(distance:number,min:number,max:number):void; "
      "getOverscrollDistance():number; "
      "setFadeScrollBars(value:boolean):void; getFadeScrollBars():boolean; "
      "setupFadeScrollBars(alpha:number,delay:number):void; "
      "setScrollbarsVisible(value:boolean):void; "
      "setScrollbarsOnTop(value:boolean):void; "
      "setScrollBarPositions(bottom:boolean,right:boolean):void; "
      "setScrollBarTouch(value:boolean):void; "
      "setVariableSizeKnobs(value:boolean):void; getVariableSizeKnobs():boolean; "
      "setFlickScroll(value:boolean):void; "
      "setFlickScrollTapSquareSize(value:number):void; "
      "setSmoothScrolling(value:boolean):void; setClamp(value:boolean):void; "
      "setFlingTime(value:number):void; "
      "fling(time:number,x:number,y:number):void; isFlinging():boolean; "
      "isDragging():boolean; isPanning():boolean; cancel():void; "
      "setVelocityX(value:number):void; setVelocityY(value:number):void; "
      "getVelocityX():number; getVelocityY():number; "
      "scrollTo(x:number,y:number,width:number,height:number,centerX?:boolean,centerY?:"
      "boolean):void; }\n"
      "export declare const ScrollPane: {new(actor: Actor|null, "
      "style?:ScrollStyle|Skin,name?:string):ScrollPane};\n"
      "export interface Stack extends WidgetGroup { add(actor:Actor):void; } "
      "export declare const "
      "Stack:{new(...actors:Actor[]):Stack;new(actors:Actor[]):Stack}; export "
      "interface SceneBarStyle { background:SceneDrawable|null; "
      "knob:SceneDrawable|null; disabledBackground:SceneDrawable|null; "
      "disabledKnob:SceneDrawable|null; knobBefore:SceneDrawable|null; "
      "disabledKnobBefore:SceneDrawable|null; knobAfter:SceneDrawable|null; "
      "disabledKnobAfter:SceneDrawable|null; } export interface ProgressBar "
      "extends Widget {"
      "getBackgroundDrawable():Drawable|null;getKnobDrawable():Drawable|null;"
      "getKnobBeforeDrawable():Drawable|null;getKnobAfterDrawable():Drawable|null;"
      "getKnobPosition():number;round(value:number):number;clamp("
      "value:number):number;"
      " getMinValue():number; getMaxValue():number; "
      "getValue():number; setValue(value:number):boolean; "
      "getStepSize():number;setStepSize(step:number):void;setRange(min:number,max:"
      "number):void; "
      "getStyle():SceneBarStyle;setStyle(style:SceneBarStyle):void; "
      "isVertical():boolean;isDisabled():boolean;setDisabled(disabled:boolean):void;"
      "setRound(round:boolean):void;"
      "getProgrammaticChangeEvents():boolean;setProgrammaticChangeEvents(events:"
      "boolean):void; "
      "getVisualValue():number; getPercent():number; "
      "getVisualPercent():number; isAnimating():boolean; "
      "updateVisualValue():void; "
      "setAnimateInterpolation(interpolation:SceneCurve|null):void;"
      "setVisualInterpolation("
      "interpolation:SceneCurve):void;setAnimateDuration(duration:number):void; "
      "} export declare const "
      "ProgressBar:{new(min:number,max:number,step:number,vertical:boolean,style:"
      "SceneBarStyle|Skin,name?:string):ProgressBar}; "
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
      "export type Type = SceneEnum;\n"
      "export type TextFieldFilter = SceneFieldFilter;\n"
      "export type UIUtils = object;\n"
      "export declare const Type: TypeEnum;\n"
      "export interface Event { "
      "handle(): void; stop(): void; cancel(): void; "
      "reset(): void; getTarget(): Actor | null; setTarget(actor: Actor | null): "
      "void; getListenerActor(): Actor | null; setListenerActor(actor: Actor | "
      "null): void; getBubbles(): boolean; setBubbles(value: boolean): void; "
      "isHandled(): boolean; isStopped(): boolean; isCancelled(): boolean; "
      "isCapture(): boolean; setCapture(value: boolean): void; "
      "getStage():Stage|null;setStage(stage:Stage|null):void; }\n"
      "export interface FocusEvent extends Event { isFocused(): boolean; "
      "setFocused(value: boolean): void; "
      "getType(): SceneEnum | null; setType(type: SceneEnum | null): void; "
      "getRelatedActor(): Actor | null; "
      "setRelatedActor(actor: Actor | null): void; }\n"
      "export declare const FocusEvent: { new(): FocusEvent; readonly Type: { readonly "
      "keyboard: SceneEnum; "
      "readonly scroll: SceneEnum; values(): SceneEnum[]; valueOf(name: string): "
      "SceneEnum; }; };\n"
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
      "interface DebugColor extends SceneColor { set(color: SceneColor): SceneColor; "
      "set(r: number, g: number, b: number, a: number): SceneColor; }\n"
      "export interface Actor { clear():void; "
#include "scene_actor_types.h"
      "}\n"
      "export interface SceneChildren { readonly size: number; get(index: "
      "number): Actor; indexOf(actor: Actor, identity: boolean): number; begin(): "
      "Actor[]; end(): void; }\n"
      "export interface SceneBounds { x: number; y: number; width: number; "
      "height: number; }\n"
      "export interface Group { clear(unfocus?: boolean): void; "
#include "scene_actor_types.h"
      "getChildren(): SnapshotArray<Actor>; hasChildren(): boolean; getChild(index: "
      "number): Actor; addActor(actor: Actor): void; addActorAt(index: number, "
      "actor: Actor): void; addActorBefore(before: Actor, actor: Actor): void; "
      "addActorAfter(after: Actor, actor: Actor): void; removeActor(actor: Actor, "
      "unfocus?: boolean): boolean; removeActorAt(index: number, unfocus: "
      "boolean): Actor; clearChildren(unfocus?: boolean): void; findActor(name: "
      "string): Actor | null; swapActor(first: number, second: number): boolean; "
      "swapActor(first: Actor, second: Actor): boolean; setTransform(value: "
      "boolean): void; isTransform(): boolean; getCullingArea(): Rectangle | "
      "null; setCullingArea(area: SceneBounds | null): void; "
      "localToDescendantCoordinates<T extends SceneVector>(actor: Actor, point: "
      "T): T; setDebug(value: boolean, recursive?: boolean): void; debugAll(): "
      "Group; drawChildren(batch: Batch, parentAlpha: number): void; "
      "drawDebugChildren(shapes: ShapeRenderer): void; computeTransform(): Matrix4; "
      "applyTransform(target: Batch | ShapeRenderer, transform: Matrix4): void; "
      "resetTransform(target: Batch | ShapeRenderer): void; childrenChanged(): void; "
      "}\n"
      "export declare const Actor: { new(): Actor; POOLS: any; };\n"
      "export declare const Group: { new(): Group; };\n"
      "export interface Stage {pools:PoolManager;"
      "actorRemoved(actor:Actor):void;isInsideViewport(screenX:number,"
      "screenY:number):boolean;"
      " act(delta?:number):void; draw():void; dispose():void; "
      "getActionsRequestRendering():boolean; "
      "setActionsRequestRendering(v:boolean):void; setDebugAll(v:boolean):void; "
      "setDebugInvisible(v:boolean):void; "
      "isDebugAll():boolean; setDebugUnderMouse(v:boolean):void; "
      "setDebugParentUnderMouse(v:boolean):void; "
      "setDebugTableUnderMouse(v:boolean|SceneEnum|null):void; "
      "getDebugColor():Color; "
      "calculateScissors(local:SceneBounds,scissors:SceneBounds):void; "
      "touchDown(x:number,y:number,pointer:number,button:number):boolean; "
      "touchUp(x:number,y:number,pointer:number,button:number):boolean; "
      "touchDragged(x:number,y:number,pointer:number):boolean; "
      "touchCancelled(x:number,y:number,pointer:number,button:number):boolean; "
      "mouseMoved(x:number,y:number):boolean; scrolled(x:number,y:number):boolean; "
      "keyDown(code:number):boolean; keyUp(code:number):boolean; "
      "keyTyped(c:number|string):boolean; "
      "addTouchFocus(l:EventListener,a:Actor,t:Actor,p:number,b:number):void; "
      "removeTouchFocus(l:EventListener,a:Actor,t:Actor,p:number,b:number):void; "
      "cancelTouchFocus(actor?:Actor):void; "
      "cancelTouchFocusExcept(l:EventListener|null,a:Actor|null):void; "
      "getRoot():Group; setRoot(root:Group):void; "
      "getActors():GdxArray<Actor>; addActor(actor:Actor):void; "
      "addAction(action:SceneAction):void; getKeyboardFocus():Actor|null; "
      "getScrollFocus():Actor|null; setKeyboardFocus(actor:Actor|null):boolean; "
      "setScrollFocus(actor:Actor|null):boolean; unfocus(actor:Actor):void; "
      "unfocusAll():void; clear():void; "
      "hit(x:number,y:number,touchable:boolean):Actor|null; getWidth():number; "
      "getHeight():number; getBatch():Batch; getCamera():Camera; getViewport():any; "
      "setViewport(view:any):void; stageToScreenCoordinates<T extends "
      "SceneVector>(v:T):T; screenToStageCoordinates<T extends SceneVector>(v:T):T; "
      "toScreenCoordinates<T extends SceneVector>(v:T,m:unknown):T; "
      "addListener(l:EventListener):boolean; removeListener(l:EventListener):boolean; "
      "addCaptureListener(l:EventListener):boolean; "
      "removeCaptureListener(l:EventListener):boolean;} export declare const "
      "Stage:{new(viewport?:any,batch?:unknown):Stage;}; "
      "export interface SceneAction { actor: any; target: any; act(delta: number): "
      "boolean; restart(): "
      "void; reset(): void; setActor(actor: Actor | null): void; getActor(): "
      "Actor | null; setTarget(actor: Actor | null): void; getTarget(): Actor | "
      "null; toString(): string; getPool(): any; setPool(pool: unknown): void; }\n"
      "export interface SceneActionList { readonly size: number; get(index: "
      "number): SceneAction; }\n"
      "export interface SceneCurve { apply(alpha: number): number; }\n"
      "export interface SceneTemporal extends SceneAction { finish(): void; "
      "getDuration(): number; setDuration(value: number): void; getTime(): "
      "number; setTime(value: number): void; getInterpolation(): SceneCurve | "
      "null; setInterpolation(value: SceneCurve | null): void; isReverse(): "
      "boolean; setReverse(value: boolean): void; isComplete(): boolean; begin(): "
      "void; end(): void; update(percent: number): void; }\n"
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
      "setAlpha(value: number): void;  getColor(): Color | null; "
      "setColor(color: SceneColor | null): void; }\n"
      "export declare const AlphaAction: { new(): AlphaAction; };\n"
      "export interface ColorAction extends SceneTemporal { getEndColor(): "
      "Color; setEndColor(color: SceneColor): void; getColor(): Color | "
      "null; setColor(color: SceneColor | null): void; }\n"
      "export declare const ColorAction: { new(): ColorAction; };\n"
      "export interface MoveByAction extends SceneTemporal { updateRelative(change: "
      "number): void; getAmountX(): "
      "number; setAmountX(value: number): void; getAmountY(): number; "
      "setAmountY(value: number): void; setAmount(x: number, y: number): void; }\n"
      "export declare const MoveByAction: { new(): MoveByAction; };\n"
      "export interface SizeByAction extends SceneTemporal { updateRelative(change: "
      "number): void; getAmountWidth(): "
      "number; setAmountWidth(value: number): void; getAmountHeight(): number; "
      "setAmountHeight(value: number): void; setAmount(width: number, height: "
      "number): void; }\n"
      "export declare const SizeByAction: { new(): SizeByAction; };\n"
      "export interface ScaleByAction extends SceneTemporal { updateRelative(change: "
      "number): void; getAmountX(): "
      "number; setAmountX(value: number): void; getAmountY(): number; "
      "setAmountY(value: number): void; setAmount(x: number, y?: number): void; }\n"
      "export declare const ScaleByAction: { new(): ScaleByAction; };\n"
      "export interface RotateByAction extends SceneTemporal { updateRelative(change: "
      "number): void; getAmount(): "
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
      "GdxArray<Action>; addAction(action: SceneAction): void; }\n"
      "export declare const ParallelAction: { new(): ParallelAction; new(a0: "
      "SceneAction): ParallelAction; new(a0: SceneAction, a1: SceneAction): "
      "ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction): "
      "ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: SceneAction, a3: "
      "SceneAction): ParallelAction; new(a0: SceneAction, a1: SceneAction, a2: "
      "SceneAction, a3: SceneAction, a4: SceneAction): ParallelAction; };\n"
      "export interface SequenceAction extends SceneAction { getActions(): "
      "GdxArray<Action>; addAction(action: SceneAction): void; }\n"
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
      "export interface DelayAction extends SceneAction { child: any; delegate(delta: "
      "number): "
      "boolean; getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; finish(): "
      "void; getTime(): number; setTime(time: number): void; getDuration(): "
      "number; setDuration(duration: number): void; }\n"
      "export declare const DelayAction: { new(duration?: number): DelayAction; "
      "};\n"
      "export interface TimeScaleAction extends SceneAction { child: any; "
      "delegate(delta: number): "
      "boolean; getAction(): "
      "SceneAction | null; setAction(value: SceneAction | null): void; "
      "getScale(): number; setScale(value: number): void; }\n"
      "export declare const TimeScaleAction: { new(): TimeScaleAction; };\n"
      "export interface AddListenerAction extends SceneAction { getCapture(): boolean; "
      "setCapture(capture: boolean): void; getListener(): EventListener | null; "
      "setListener(listener: EventListener | null): void; }\n"
      "export declare const AddListenerAction: { new(): AddListenerAction; };\n"
      "export interface RemoveListenerAction extends SceneAction { getCapture(): "
      "boolean; setCapture(capture: boolean): void; getListener(): EventListener | "
      "null; setListener(listener: EventListener | null): void; }\n"
      "export declare const RemoveListenerAction: { new(): RemoveListenerAction; };\n"
      "export interface SceneRunnable {run():void;} export interface RunnableAction "
      "extends SceneAction "
      "{run():void;setRunnable(task:SceneRunnable|(()=>void)|null):void;getRunnable():"
      "SceneRunnable|(()=>void)|"
      "null;} export declare const RunnableAction:{new():RunnableAction;}; "
      "export interface LayoutAction extends SceneAction { isEnabled(): boolean; "
      "setLayoutEnabled(enabled: boolean): void; }\n"
      "export declare const LayoutAction: { new(): LayoutAction; };\n"
      "export interface CountdownEventAction<T = any> extends SceneAction { "
      "handle(event: "
      "Event): boolean; "
      "setActive(active: boolean): void; isActive(): boolean; }\n"
      "export declare const CountdownEventAction: { new<T = any>(eventClass: unknown, "
      "count: "
      "number): CountdownEventAction<T>; };\n"
      "export interface RepeatAction extends SceneAction { child: any; delegate(delta: "
      "number): "
      "boolean; getAction(): SceneAction | "
      "null; "
      "setAction(action: SceneAction | null): void; finish(): void; getCount(): "
      "number; setCount(count: number): void; }\n"
      "export declare const RepeatAction: { new(): RepeatAction; readonly FOREVER: "
      "number; };\n"
      "export interface AfterAction extends SceneAction { child: any; delegate(delta: "
      "number): "
      "boolean; getAction(): "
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
      "parallel(...actions: SceneAction[]): ParallelAction; parallel(actions: "
      "SceneAction[]): ParallelAction; sequence(...actions: SceneAction[]): "
      "SequenceAction; sequence(actions: SceneAction[]): SequenceAction; show(): "
      "VisibleAction; "
      "hide(): VisibleAction; visible(show: boolean): VisibleAction; "
      "touchable(mode: SceneEnum): TouchableAction; removeActor(): "
      "RemoveActorAction; removeActor(actor: Actor): RemoveActorAction; "
      "addListener(listener: EventListener, capture: boolean, target?: Actor | null): "
      "AddListenerAction; "
      "removeListener(listener: EventListener, capture: boolean, target?: Actor | "
      "null): RemoveListenerAction; "
      "run(task:SceneRunnable|(()=>void)):RunnableAction;layout(enabled: boolean): "
      "LayoutAction; "
      "repeat(count: number, child: SceneAction): RepeatAction; forever(child: "
      "SceneAction): RepeatAction; "
      "delay(seconds: number): DelayAction; delay(seconds: number, child: "
      "SceneAction): DelayAction; timeScale(scale: number, child: SceneAction): "
      "TimeScaleAction; after(child: SceneAction): AfterAction; addAction(child: "
      "SceneAction): AddAction; addAction(child: SceneAction, target: Actor): "
      "AddAction; removeAction(child: SceneAction): RemoveAction; "
      "removeAction(child: SceneAction, target: Actor): RemoveAction; "
      "targeting(actor: Actor, child: SceneAction): SceneAction; }\n"
      "export declare const Actions: Actions & {new(): unknown; ACTION_POOLS: any; "
      "action(type: unknown): any; registerAction(type: unknown, supplier: unknown): "
      "void;};\n"
      "export interface Action extends SceneAction {} export declare const "
      "Action:{new():"
      "Action}; export interface FinishableAction {finish():void;} export declare "
      "const "
      "FinishableAction:{}; "
      "export interface TemporalAction extends SceneTemporal {} export declare const "
      "TemporalAction:{new(duration?:"
      "number,curve?:SceneCurve|null):TemporalAction}; "
      "export interface RelativeTemporalAction extends TemporalAction {updateRelative("
      "change:number):void;} export declare const RelativeTemporalAction:{new():"
      "RelativeTemporalAction}; "
      "export interface EventAction<T = any> extends SceneAction "
      "{handle(event:any):boolean;"
      "isActive():boolean;setActive(active:boolean):void;} export declare const "
      "EventAction:{new<T = any>(type:unknown):EventAction<T>}; "
      "export interface DelegateAction extends SceneAction "
      "{child:any;delegate(delta:number):"
      "boolean;getAction():SceneAction|null;setAction(action:SceneAction|null):void;} "
      "export declare const DelegateAction:{new():DelegateAction}; "
      "export interface ChangeEvent extends Event {} export declare const ChangeEvent:"
      "{new():ChangeEvent}; export interface ChangeListener extends EventListener {"
      "handle(event:Event|null):boolean;"
      "changed(event:ChangeEvent,actor:Actor):void;} export declare const "
      "ChangeListener:{new():ChangeListener}; "
      "export interface FocusListener extends EventListener "
      "{keyboardFocusChanged(event:"
      "FocusEvent,actor:Actor,focused:boolean):void;scrollFocusChanged(event:"
      "FocusEvent,"
      "actor:Actor,focused:boolean):void;} export declare const FocusListener:{new():"
      "FocusListener}; "
      "export interface TouchFocus {reset():void;} export declare const "
      "TouchFocus:{new()"
      ":TouchFocus}; export interface DebugRect extends Rectangle {} export declare "
      "const DebugRect:{new():DebugRect}; "
      "export interface TintedDrawable {name:string|null;color:any;} export declare "
      "const TintedDrawable:{new():TintedDrawable}; "
      "export declare const EventListener:{}; export declare const Layout:{}; export "
      "declare const TextFieldFilter:{}; export interface TextFieldListener {keyTyped("
      "field:any,ch:number):void;} export declare const TextFieldListener:{}; export "
      "interface Styleable<T = any> "
      "{getStyle():any;"
      "setStyle(style:any):void;} export declare const Styleable:{}; export interface "
      "Disableable {isDisabled():boolean;setDisabled(disabled:boolean):void;} export "
      "declare const Disableable:{}; export interface Cullable "
      "{setCullingArea(area:any):"
      "void;} export declare const Cullable:{};\n"
      "export interface Value { get(): number; get(context: Actor | null): "
      "number; }\n"
      "export interface Fixed extends Value { toString(): string; }\n"
      "export declare const Fixed: { new(value: number): Fixed; valueOf(value: "
      "number): Fixed; };\n"
      "export declare const Value: { new(): Value; readonly zero: Fixed; minWidth: "
      "Value; "
      "minHeight: Value; prefWidth: Value; prefHeight: Value; maxWidth: Value; "
      "maxHeight: Value; percentWidth(percent: number): Value; "
      "percentWidth(percent: number, actor: Actor): Value; percentHeight(percent: "
      "number): Value; percentHeight(percent: number, actor: Actor): Value; };\n"
      "export interface ButtonGroup<T extends Button> "
      "{canCheck(button:T,checked:boolean):boolean;add(...buttons:T[]):void; "
      "add(buttons:T[]):void; remove(buttons:T[]):void; remove(...buttons:T[]):void; "
      "clear():void; uncheckAll():void; "
      "setChecked(text:string|null):void;getChecked():T|null; "
      "getCheckedIndex():number; "
      "getAllChecked():GdxArray<T>; getButtons():GdxArray<T>; "
      "setMinCheckCount(n:number):void; setMaxCheckCount(n:number):void; "
      "setUncheckLast(v:boolean):void;} export declare const ButtonGroup:{new<T "
      "extends Button>(...buttons:T[]):ButtonGroup<T>;new<T extends "
      "Button>(buttons:T[]):ButtonGroup<T>;}; "
      "export interface ScenePadStyle {background: SceneDrawable|null; knob: "
      "SceneDrawable|null;} export interface Touchpad extends Widget { "
      "setStyle(style:ScenePadStyle|null):void; getStyle():ScenePadStyle; "
      "draw(batch:unknown,parentAlpha:number):void; isTouched():boolean; "
      "getResetOnTouchUp():boolean; setResetOnTouchUp(reset:boolean):void; "
      "setDeadzone(radius:number):void; getKnobX():number; getKnobY():number; "
      "getKnobPercentX():number; getKnobPercentY():number;} export declare const "
      "Touchpad:{new(radius:number,style:ScenePadStyle|Skin,name?:string):Touchpad;}; "
      "export interface SceneSliderStyle extends SceneBarStyle "
      "{backgroundDown:any;backgroundOver:any;knobDown:any;knobOver:any;} export "
      "interface Slider extends ProgressBar "
      "{"
      "snap(value:number):number;"
      "getStyle():SliderStyle;setButton(button:number):void;isDragging():boolean;"
      "isOver():boolean;getSnapToValues():number[]|null;getSnapToValuesThreshold():"
      "number;setSnapToValues(values:number[]|null,threshold:number):void;"
      "setSnapToValues(threshold:number,values:number[]|null):void;setSnapToValues("
      "threshold:number,...values:number[]):void;setVisualInterpolationInverse(curve:"
      "SceneCurve):void;setVisualPercent(percent:number):void;} export declare const "
      "Slider:{new(min:number,max:number,step:number,vertical:boolean,style:"
      "SceneSliderStyle|Skin,name?:string):Slider;}; "
      "export interface SceneButtonStyle {up: any; down: any; checked: any;} "
      "export interface SceneImageStyle extends SceneButtonStyle "
      "{imageUp:any;imageDown:any;imageChecked:any;imageOver:any;imageDisabled:any;"
      "imageCheckedDown:any;imageCheckedOver:any;} export interface ImageButton "
      "extends Button "
      "{"
      "newImage():Image;getImageDrawable():Drawable|null;updateImage():void;"
      "getImage():Image;getImageCell():Cell;getStyle():ImageButtonStyle;} export "
      "declare const "
      "ImageButton:{new(skin:Skin,name?:string):ImageButton;new(style:SceneImageStyle):"
      "ImageButton;new(up:SceneDrawable|null,down?:SceneDrawable|null,checked?:"
      "SceneDrawable|null):ImageButton;}; "
      "export interface SceneTextStyle extends SceneButtonStyle "
      "{font:any;fontColor:any;} "
      "export interface SceneCheckStyle extends SceneTextStyle "
      "{checkboxOn:any;checkboxOff:any;} "
      "export interface SceneImageTextStyle extends SceneTextStyle,SceneImageStyle {} "
      "export interface TextButton extends Button "
      "{"
      "newLabel(text:string|null,style:LabelStyle):Label;getFontColor():Color|null;"
      "getStyle():TextButtonStyle;getLabel():Label;setLabel(label:Label):void;"
      "getLabelCell():Cell;getText():CharArray;setText(text:string|null):void;} export "
      "declare const "
      "TextButton:{new(text:string|null,style:Skin|SceneTextStyle,name?:string):"
      "TextButton;}; "
      "export interface ImageTextButton extends Button "
      "{"
      "newImage():Image;newLabel(text:string|null,style:LabelStyle):Label;"
      "getImageDrawable():Drawable|null;updateImage():void;getFontColor("
      "):Color|null;"
      "getImage():Image;getImageCell():Cell;getStyle():ImageTextButtonStyle;getLabel()"
      ":"
      "Label;setLabel(label:Label):void;getLabelCell():Cell;getText():CharArray;"
      "setText(text:string|LabelText|null):void;} export declare const "
      "ImageTextButton:{new(text:string|null,style:Skin|SceneImageTextStyle,name?:"
      "string):ImageTextButton;}; "
      "export interface CheckBox extends TextButton "
      "{"
      "newImage():Image;getImageDrawable():Drawable|null;"
      "getImage():Image;getImageCell():Cell;getStyle():CheckBoxStyle;getLabel():"
      "Label;setLabel(label:Label):void;getLabelCell():Cell;getText():CharArray;"
      "setText(text:string|null):void;} export declare const "
      "CheckBox:{new(text:string|null,style:Skin|SceneCheckStyle,name?:string):"
      "CheckBox;}; "
      "export interface Button extends Table {"
      "getBackgroundDrawable():Drawable|null;"
      " setChecked(v:boolean):void; "
      "toggle():void; isChecked():boolean; isPressed():boolean; isOver():boolean; "
      "getClickListener():ClickListener; isDisabled():boolean; "
      "setDisabled(v:boolean):void; setProgrammaticChangeEvents(v:boolean):void; "
      "getProgrammaticChangeEvents():boolean; "
      "setStyle(style:SceneButtonStyle|null):void; getStyle():ButtonStyle; "
      "getButtonGroup():ButtonGroup<Button>|null; } "
      "export declare const Button: {new():Button; new(skin:Skin,name?:string):Button; "
      "new(child:Actor,skin:Skin,name?:string):Button; "
      "new(style:SceneButtonStyle):Button; "
      "new(child:Actor,style:SceneButtonStyle):Button; "
      "new(up:SceneDrawable|null,down?:SceneDrawable|null,checked?:SceneDrawable|null):"
      "Button;}; "
      "export interface TableCells { readonly size: number; get(index: number): Cell; "
      "peek(): Cell; }\n"
      "export interface TableSkin { getDrawable(name: string): Drawable; }\n"
      "export interface SceneFieldStyle "
      "{font:any;fontColor:any;focusedFontColor:any;disabledFontColor:any;background:"
      "any;focusedBackground:any;disabledBackground:any;cursor:any;selection:any;"
      "messageFont:any;messageFontColor:any;} export interface SceneClipboard "
      "{setContents(text:string):void;getContents():string|null;hasContents():boolean;}"
      " export interface SceneKeyboard {show(field:TextField):void;close():void;} "
      "export interface SceneFieldFilter "
      "{acceptChar(field:TextField|null,ch:number|string):boolean;} export declare "
      "const DigitsOnlyFilter:{new():SceneFieldFilter;}; export type "
      "DigitsOnlyFilter=SceneFieldFilter; export declare const "
      "DefaultOnscreenKeyboard:{new():SceneKeyboard;}; export type "
      "DefaultOnscreenKeyboard=SceneKeyboard; export interface TextField extends "
      "Widget "
      "{getText():string;setText(text:string|null):void;appendText(text:string|null):"
      "void;setOnlyFontChars(value:boolean):void;getStyle():SceneFieldStyle;setStyle("
      "style:SceneFieldStyle|null):void;getSelection():string;setSelection(from:number,"
      "to:number):void;selectAll():void;clearSelection():void;getSelectionStart():"
      "number;getCursorPosition():number;setCursorPosition(cursor:number):void;"
      "setClipboard(clipboard:SceneClipboard):void;copy():void;cut():void;undo():void;"
      "redo():void;getMaxLength():number;setMaxLength(n:number):void;getMessageText():"
      "string|null;setMessageText(message:string|null):void;"
      "getProgrammaticChangeEvents():boolean;setProgrammaticChangeEvents(v:boolean):"
      "void;getFocusTraversal():boolean;setFocusTraversal(v:boolean):void;getAlignment("
      "):number;setAlignment(v:number):void;isDisabled():boolean;setDisabled(v:boolean)"
      ":void;isPasswordMode():boolean;setPasswordMode(v:boolean):void;"
      "draw(batch:unknown,parentAlpha:number):void;setBlinkTime(seconds:number):void;"
      "setPasswordCharacter(ch:number|string):void;"
      "setKeyboardType(type:unknown):void;setPreventAutoCorrection(prevent:boolean):"
      "void;setAutocompleteOptions(options:string[]|null):void;"
      "getDefaultInputListener():InputListener;setTextFieldListener(listener:{keyTyped("
      "field:TextField,ch:number):void;}|null):void;next(up:boolean):TextField|null;"
      "getTextFieldFilter():SceneFieldFilter|null;setTextFieldFilter(filter:"
      "SceneFieldFilter|null):void;getOnscreenKeyboard():SceneKeyboard;"
      "setOnscreenKeyboard(keyboard:SceneKeyboard):void;text:string;cursor:number;"
      "selectionStart:number;hasSelection:boolean;writeEnters:boolean;glyphLayout:"
      "GlyphLayout;glyphPositions:FloatArray;displayText:string;fontOffset:number;"
      "textHeight:number;textOffset:number;visibleTextStart:number;visibleTextEnd:"
      "number;initialize():void;createInputListener():InputListener;letterUnderCursor("
      "x:number):number;isWordCharacter(c:number):boolean;wordUnderCursor(at:number):"
      "number[];calculateOffsets():void;getBackgroundDrawable():Drawable|null;getTextY("
      "font:BitmapFont,background:Drawable|null):number;drawBackground(background:"
      "Drawable,batch:unknown,x:number,y:number,width:number,height:number):void;"
      "drawSelection(selection:Drawable,batch:unknown,font:BitmapFont,x:number,y:"
      "number):void;drawText(batch:unknown,font:BitmapFont,x:number,y:number):void;"
      "drawMessageText(batch:unknown,font:BitmapFont,x:number,y:number,maxWidth:"
      "number):void;drawCursor(cursor:Drawable,batch:unknown,font:BitmapFont,x:number,"
      "y:number):void;updateDisplayText():void;moveCursor(forward:boolean,jump:"
      "boolean):void;continueCursor(index:number,offset:number):boolean;} export "
      "declare const "
      "TextField:{new(text:string|null,style:SceneFieldStyle|Skin,name?:string):"
      "TextField;undoMax:number;keyRepeatInitialTime:number;keyRepeatTime:number;"
      "readonly BACKSPACE:number;readonly TAB:number;readonly NEWLINE:number;readonly "
      "CARRIAGE_RETURN:number;readonly DELETE:number;readonly BULLET:number;"
      "DEFAULT_ONSCREEN_KEYBOARD:SceneKeyboard;}; "
      "export interface TextArea extends TextField {getCursorLine():number;"
      "getFirstLineShowing():number;getLines():number;getLinesShowing():number;"
      "newLineAtEnd():boolean;getCursorX():number;getCursorY():number;moveCursorLine("
      "line:number):void;setPrefRows(rows:number):void;} export declare const TextArea:"
      "{new(text:string|null,style:SceneFieldStyle|Skin,name?:string):TextArea}; "
      "export interface TextFieldClickListener extends ClickListener "
      "{setCursorPosition(x:number,y:number):void;goHome(jump:boolean):void;goEnd(jump:"
      "boolean):void;scheduleKeyRepeatTask(keycode:number):void;checkFocusTraversal("
      "character:number):boolean;} export declare const TextFieldClickListener:{new("
      "field:TextField):TextFieldClickListener}; export type TextAreaListener="
      "TextFieldClickListener; export declare const TextAreaListener:{new(area:"
      "TextArea):TextAreaListener}; export type OnscreenKeyboard=SceneKeyboard; export "
      "declare const OnscreenKeyboard:{}; export type NativeOnscreenKeyboard="
      "SceneKeyboard; export declare const "
      "NativeOnscreenKeyboard:{new():SceneKeyboard}; "
      "export interface SceneSelectStyle "
      "{font:any;fontColor:any;background:any;listStyle:SceneListStyle|null;"
      "scrollStyle:"
      "ScrollStyle|null;overFontColor:any;disabledFontColor:any;backgroundDisabled:any;"
      "backgroundOver:any;backgroundOpen:any;} export interface SelectBox<T> extends "
      "Widget "
      "{"
      "newScrollPane():SelectBoxScrollPane<T>;getBackgroundDrawable("
      "):Drawable|null;getFontColor():Color;drawItem(batch:Batch,font:BitmapFont,"
      "item:T,x:number,y:number,width:number):GlyphLayout;toString(item?:T):string;"
      "onShow(pane:Actor,below:boolean):void;onHide(pane:Actor):void;"
      "getStyle():SceneSelectStyle;setStyle(st:SceneSelectStyle|null):void;getItems():"
      "GdxArray<T>;setItems(...items:T[]):void;setItems(items:T[]):void;setItems(items:"
      "SelectionArray<T>):"
      "void;clearItems():void;getSelection():ArraySelection<T>;getSelected():T|null;"
      "setSelected(item:T|null):void;getSelectedIndex():number;setSelectedIndex(i:"
      "number):void;getMaxSelectedPrefWidth():number;getSelectedPrefWidth():boolean;"
      "setSelectedPrefWidth(enabled:boolean):void;getList():List<T>;getScrollPane():"
      "SelectBoxScrollPane<T>;getClickListener():ClickListener;setAlignment(align:"
      "number):void;isOver():boolean;setDisabled(v:boolean):void;isDisabled():boolean;"
      "setMaxListCount(n:number):void;getMaxListCount():number;setScrollingDisabled(y:"
      "boolean):void;showList():void;hideList():void;showScrollPane():void;"
      "hideScrollPane():void;draw(batch:unknown,parentAlpha:number):void;} export "
      "declare const "
      "SelectBox:{new<T>(style:SceneSelectStyle|Skin,name?:string):SelectBox<T>;}; "
      "export interface SelectBoxScrollPane<T> extends ScrollPane "
      "{"
      "newList():List<T>;"
      "getList():List<T>;getSelectBox():SelectBox<T>;show(stage:Stage):void;hide():"
      "void;} export declare const "
      "SelectBoxScrollPane:{new<T>(box:SelectBox<T>):SelectBoxScrollPane<T>;}; "
      "export interface SceneListStyle "
      "{font:any;fontColorSelected:any;fontColorUnselected:any;selection:any;down:any;"
      "over:any;background:any;} "
      "export interface List<T> extends Widget "
      "{"
      "drawBackground(batch:Batch,parentAlpha:number):void;drawSelection("
      "batch:Batch,drawable:Drawable|null,x:number,y:number,width:number,"
      "height:number):void;drawItem(batch:Batch,font:BitmapFont,index:number,"
      "item:T,x:number,y:number,width:number):GlyphLayout;"
      "setItems(...items:T[]):void;setItems(items:T[]):void;setItems(items:"
      "SelectionArray<T>):void;getItems():"
      "GdxArray<T>;clearItems():void;setStyle(style:SceneListStyle|null):void;"
      "getStyle():SceneListStyle;getSelected():T|null;getSelectedIndex():number;"
      "setSelected(item:T|null):void;setSelectedIndex(index:number):void;getSelection()"
      ":ArraySelection<T>;setSelection(selection:ArraySelection<T>):void;getItemAt(y:"
      "number):T|null;getItemIndexAt(y:number):number;getOverItem():T|null;"
      "getPressedItem():T|null;getItemHeight():number;getKeyListener():InputListener;"
      "setTypeToSelect(enabled:boolean):void;setCullingArea(area:SceneBounds|null):"
      "void;getCullingArea():Rectangle|null;getAlignment():number;setAlignment(align:"
      "number):void;toString(item?:T):string;draw(batch:unknown,parentAlpha:number):"
      "void;} export declare const "
      "List:{new<T>(style:SceneListStyle|Skin,name?:string):List<T>;}; "
      "export interface SceneText {toString():string;} export interface LabelText "
      "{size:number;append(v:unknown):LabelText;clear():void;toString():string;} "
      "export interface LabelGlyphs "
      "{width:number;height:number;glyphCount:number;runs:SelectionArray<any>;} export "
      "interface SceneLabelStyle {font:any;fontColor:any;background:any;} export "
      "interface Label extends Widget "
      "{"
      "computePrefSize(layout:GlyphLayout):void;getBitmapFontCache("
      "):BitmapFontCache;"
      "setStyle(style:SceneLabelStyle|null):void;getStyle():SceneLabelStyle;getText():"
      "CharArray;setText(text:number):boolean;setText(text:string|SceneText|null):void;"
      "textEquals(text:string|SceneText):boolean;getGlyphLayout():GlyphLayout;"
      "getFontScaleX():number;getFontScaleY():number;setFontScale(x:number,y?:number):"
      "void;setFontScaleX(x:number):void;setFontScaleY(y:number):void;setAlignment("
      "label:number,line?:number):void;getLabelAlign():number;getLineAlign():number;"
      "getWrap():boolean;setWrap(v:boolean):void;setEllipsis(text:string|boolean|null):"
      "void;getJustify():Justify;setJustify(mode:SceneEnum|null):void;draw(batch:"
      "unknown,parentAlpha:number):void;} export declare const "
      "Label:{new(text:string|SceneText|null,style:SceneLabelStyle|Skin,name?:string,"
      "color?:string|SceneColor):Label;}; "
      "export interface Table extends WidgetGroup {"
      "drawBackground(batch:Batch,parentAlpha:number,x:number,y:number):void;"
      " "
      "add(text:string,style?:string,color?:string|SceneColor):Cell;add(actor?: Actor "
      "| null): Cell; "
      "add(actors:Actor[]):Table; add(first:Actor, "
      "second:Actor,...actors:Actor[]):Table; stack(...actors:Actor[]):Cell; "
      "stack(actors:Actor[]):Cell; "
      "getCell(actor:Actor): Cell|null; getCells():GdxArray<Cell>; row():Cell; "
      "defaults():Cell; columnDefaults(column:number):Cell; reset():void; "
      "getRows():number; getColumns():number; getRow(y:number):number; "
      "getColumnWidth(column:number):number; getColumnMinWidth(column:number):number; "
      "getColumnPrefWidth(column:number):number; getRowHeight(row:number):number; "
      "getRowMinHeight(row:number):number; getRowPrefHeight(row:number):number; "
      "getSkin():Skin|null; setSkin(skin:TableSkin|null):void; "
      "getBackground():Drawable|null; setBackground(drawable: "
      "SceneDrawable|string|null):void; background(drawable: "
      "SceneDrawable|string|null):Table; "
      "pad(value: number|Value):Table; "
      "pad(top:number|Value,left:number|Value,bottom:number|Value,right:number|Value):"
      "Table; "
      "padTop(value:number|Value):Table; padLeft(value:number|Value):Table; "
      "padBottom(value:number|Value):Table; padRight(value:number|Value):Table; "
      "getPadTopValue():Value; getPadLeftValue():Value; getPadBottomValue():Value; "
      "getPadRightValue():Value; getPadTop():number; getPadLeft():number; "
      "getPadBottom():number; getPadRight():number; getPadX():number; "
      "getPadY():number; "
      "align(value:number):Table; getAlign():number; center():Table; left():Table; "
      "top():Table; right():Table; bottom():Table; setRound(value:boolean):void; "
      "setClip(enabled:boolean):void; clip(enabled?:boolean):Table; getClip():boolean; "
      "debug(mode?:SceneEnum):Table; debugTable():Table; debugCell():Table; "
      "debugActor():Table; debugAll():Table; getTableDebug():SceneEnum; }\n"
      "export declare const Table: { new(skin?:TableSkin|null):Table; "
      "backgroundTop:Value; backgroundLeft:Value; backgroundBottom:Value; "
      "backgroundRight:Value; debugTableColor:Color; debugCellColor:Color; "
      "debugActorColor:Color; };\n"
      "export interface Cell<T = Actor> { getTable():Table|null; "
      "setTable(table:Table|null):void; "
      "getActor():T|null; setActor<A = Actor>(actor:A|null):Cell<A>; "
      "clearActor():Cell<T>; "
      "hasActor():boolean; row():void; getRow():number; getColumn():number; "
      "isEndRow():boolean; "
      "getComputedPadTop():number; getComputedPadLeft():number; "
      "getComputedPadBottom():number; getComputedPadRight():number; toString():string; "
      "minWidth(value: number | Value): Cell<T>; "
      "getMinWidth(): number; getMinWidthValue(): Value; minHeight(value: number "
      "| Value): Cell<T>; getMinHeight(): number; getMinHeightValue(): Value; "
      "prefWidth(value: number | Value): Cell<T>; getPrefWidth(): number; "
      "getPrefWidthValue(): Value; prefHeight(value: number | Value): Cell<T>; "
      "getPrefHeight(): number; getPrefHeightValue(): Value; maxWidth(value: "
      "number | Value): Cell<T>; getMaxWidth(): number; getMaxWidthValue(): Value; "
      "maxHeight(value: number | Value): Cell<T>; getMaxHeight(): number; "
      "getMaxHeightValue(): Value; spaceTop(value: number | Value): Cell<T>; "
      "getSpaceTop(): number; getSpaceTopValue(): Value; spaceLeft(value: number "
      "| Value): Cell<T>; getSpaceLeft(): number; getSpaceLeftValue(): Value; "
      "spaceBottom(value: number | Value): Cell<T>; getSpaceBottom(): number; "
      "getSpaceBottomValue(): Value; spaceRight(value: number | Value): Cell<T>; "
      "getSpaceRight(): number; getSpaceRightValue(): Value; padTop(value: number "
      "| Value): Cell<T>; getPadTop(): number; getPadTopValue(): Value; "
      "padLeft(value: number | Value): Cell<T>; getPadLeft(): number; "
      "getPadLeftValue(): Value; padBottom(value: number | Value): Cell<T>; "
      "getPadBottom(): number; getPadBottomValue(): Value; padRight(value: number "
      "| Value): Cell<T>; getPadRight(): number; getPadRightValue(): Value; "
      "width(value: number | Value): Cell<T>; height(value: number | Value): Cell<T>; "
      "size(value: number | Value): Cell<T>; size(width: number, height: number): "
      "Cell<T>; size(width: Value, height: Value): Cell<T>; minSize(value: number | "
      "Value): Cell<T>; minSize(width: number, height: number): Cell<T>; "
      "minSize(width: "
      "Value, height: Value): Cell<T>; prefSize(value: number | Value): Cell<T>; "
      "prefSize(width: number, height: number): Cell<T>; prefSize(width: Value, "
      "height: Value): Cell<T>; maxSize(value: number | Value): Cell<T>; "
      "maxSize(width: "
      "number, height: number): Cell<T>; maxSize(width: Value, height: Value): "
      "Cell<T>; "
      "space(value: number | Value): Cell<T>; space(top: number, left: number, "
      "bottom: number, right: number): Cell<T>; space(top: Value, left: Value, "
      "bottom: Value, right: Value): Cell<T>; pad(value: number | Value): Cell<T>; "
      "pad(top: number, left: number, bottom: number, right: number): Cell<T>; "
      "pad(top: Value, left: Value, bottom: Value, right: Value): Cell<T>; fill(): "
      "Cell<T>; fillX(): Cell<T>; fillY(): Cell<T>; fill(both: boolean): Cell<T>; "
      "fill(x: "
      "number, y: number): Cell<T>; fill(x: boolean, y: boolean): Cell<T>; expand(): "
      "Cell<T>; expandX(): Cell<T>; expandY(): Cell<T>; expand(x: number, y: number): "
      "Cell<T>; expand(x: boolean, y: boolean): Cell<T>; grow(): Cell<T>; growX(): "
      "Cell<T>; "
      "growY(): Cell<T>; uniform(): Cell<T>; uniformX(): Cell<T>; uniformY(): Cell<T>; "
      "uniform(both: boolean): Cell<T>; uniform(x: boolean, y: boolean): Cell<T>; "
      "getPadX(): number; getFillX(): number; getExpandX(): number; "
      "getUniformX(): boolean | null; getPadY(): number; getFillY(): number; "
      "getExpandY(): number; getUniformY(): boolean | null; center(): Cell<T>; "
      "left(): Cell<T>; top(): Cell<T>; right(): Cell<T>; bottom(): Cell<T>; "
      "align(align: "
      "number): Cell<T>; getAlign(): number; colspan(columns: number): Cell<T>; "
      "getColspan(): number; setActorBounds(x: number, y: number, width: number, "
      "height: number): void; setActorX(value: number): void; getActorX(): "
      "number; setActorY(value: number): void; getActorY(): number; "
      "setActorWidth(value: number): void; getActorWidth(): number; "
      "setActorHeight(value: number): void; getActorHeight(): number; reset(): "
      "void; }\n"
      "export declare const Cell: { new<T = Actor>(): Cell<T>; defaults(): Cell; };\n"
      "export interface Layout { getMinWidth(): number; "
      "getMinHeight(): number; getPrefWidth(): number; getPrefHeight(): number; "
      "getMaxWidth(): number; getMaxHeight(): number; layout(): void; "
      "setLayoutEnabled(enabled: boolean): void; setFillParent(fill: boolean): "
      "void; validate(): void; invalidate(): void; invalidateHierarchy(): void; "
      "pack(): void; }\n"
      "export interface Widget extends Actor, Layout { needsLayout(): boolean; }\n"
      "export interface WidgetGroup extends Group, Layout { needsLayout(): boolean; }\n"
      "export declare const Widget: { new(): Widget; };\n"
      "export interface ParticleEffectActor extends Actor {running:boolean;"
      "lastDelta:number;ownsEffect:boolean;"
      " start():void; "
      "cancel():void; allowCompletion():void; dispose():void; isRunning():boolean; "
      "getEffect():any; isResetOnStart():boolean; setResetOnStart(reset:boolean):"
      "ParticleEffectActor; isAutoRemove():boolean; setAutoRemove(remove:boolean):"
      "ParticleEffectActor; } export declare const ParticleEffectActor:{new(effect:"
      "any,resetOnStart:boolean):ParticleEffectActor;new(particleFile:any,images:"
      "any):ParticleEffectActor;};\n"
      "export declare const WidgetGroup: { new(): WidgetGroup; new(actors: "
      "Actor[]): WidgetGroup; new(...actors: Actor[]): WidgetGroup; };\n"
      "export interface SceneDrawable { getMinWidth(): number; getMinHeight(): "
      "number; getTopHeight(): number; getBottomHeight(): number; getLeftWidth(): "
      "number; getRightWidth(): number; }\n"
      "export interface Container<T = Actor> extends WidgetGroup { "
      "drawBackground(batch: Batch, parentAlpha: number, x: number, y: number): void; "
      "getActor(): T | "
      "null; "
      "setActor(actor: T | null): void; getBackground(): Drawable | "
      "null; setBackground(background: SceneDrawable | null): void; "
      "setBackground(background: SceneDrawable | null, adjustPadding: boolean): "
      "void; background(background: SceneDrawable | null): Container<T>; clip(): "
      "Container<T>; clip(enabled: boolean): Container<T>; getClip(): boolean; "
      "setClip(enabled: boolean): void; setRound(round: boolean): void; "
      "minWidth(value: number | Value): Container<T>; minHeight(value: number | "
      "Value): Container<T>; getMinHeightValue(): Value; prefWidth(value: number | "
      "Value): Container<T>; getPrefWidthValue(): Value; prefHeight(value: number | "
      "Value): Container<T>; getPrefHeightValue(): Value; maxWidth(value: number | "
      "Value): Container<T>; getMaxWidthValue(): Value; maxHeight(value: number | "
      "Value): Container<T>; getMaxHeightValue(): Value; padTop(value: number | "
      "Value): Container<T>; getPadTop(): number; getPadTopValue(): Value; "
      "padLeft(value: number | Value): Container<T>; getPadLeft(): number; "
      "getPadLeftValue(): Value; padBottom(value: number | Value): Container<T>; "
      "getPadBottom(): number; getPadBottomValue(): Value; padRight(value: number "
      "| Value): Container<T>; getPadRight(): number; getPadRightValue(): Value; "
      "width(value: number | Value): Container<T>; height(value: number | Value): "
      "Container<T>; size(value: number | Value): Container<T>; size(width: number, "
      "height: number): Container<T>; size(width: Value, height: Value): Container<T>; "
      "minSize(value: number | Value): Container<T>; minSize(width: number, height: "
      "number): Container<T>; minSize(width: Value, height: Value): Container<T>; "
      "prefSize(value: number | Value): Container<T>; prefSize(width: number, "
      "height: number): Container<T>; prefSize(width: Value, height: Value): "
      "Container<T>; maxSize(value: number | Value): Container<T>; maxSize(width: "
      "number, height: number): Container<T>; maxSize(width: Value, height: Value): "
      "Container<T>; pad(value: number | Value): Container<T>; pad(top: number, left: "
      "number, bottom: number, right: number): Container<T>; pad(top: Value, left: "
      "Value, bottom: Value, right: Value): Container<T>; fill(): Container<T>; "
      "fillX(): Container<T>; fillY(): Container<T>; fill(both: boolean): "
      "Container<T>; "
      "fill(x: number, y: number): Container<T>; fill(x: boolean, y: boolean): "
      "Container<T>; getPadX(): number; getFillX(): number; getPadY(): number; "
      "getFillY(): number; center(): Container<T>; left(): Container<T>; top(): "
      "Container<T>; right(): Container<T>; bottom(): Container<T>; align(align: "
      "number): "
      "Container<T>; getAlign(): number; }\n"
      "export declare const Container: { new<T = Actor>(): Container<T>; new<T = "
      "Actor>(actor: T | "
      "null): Container<T>; };\n"
      "export interface Node<N=any,V=any,A extends Actor=Actor> "
      "{"
      "addToTree(tree:Tree<N,V>,actorIndex:number):number;removeFromTree("
      "tree:Tree<N,V>,actorIndex:number):void;"
      "setExpanded(expanded:boolean):void;isExpanded():boolean;add(node:N):void;"
      "addAll(nodes:SelectionArray<N>):void;insert(index:number,node:N):void;remove():"
      "void;remove(node:N):void;clearChildren():void;getTree():Tree<N,V>|null;setActor("
      "actor:A):void;getActor():A;getChildren():GdxArray<N>;hasChildren():"
      "boolean;updateChildren():void;getParent():N|null;setIcon(icon:SceneDrawable|"
      "null):void;getIcon():Drawable|null;getValue():V|null;setValue(value:V|null)"
      ":void;getLevel():number;findNode(value:V|null):N|null;collapseAll():void;"
      "expandAll():void;expandTo():void;isSelectable():boolean;setSelectable("
      "selectable:boolean):void;findExpandedValues(values:SelectionArray<V>):void;"
      "restoreExpandedValues(values:SelectionArray<V>):void;getHeight():number;"
      "isAscendantOf(node:N|null):boolean;isDescendantOf(node:N|null):boolean;} export "
      "declare const Node:{new<N=any,V=any,A extends "
      "Actor=Actor>(actor?:A|null):Node<N,"
      "V,A>}; "
      "export interface SceneTreeStyle "
      "{plus:any;minus:any;plusOver:any;minusOver:any;over:any;selection:any;"
      "background:any;} "
      "export interface Tree<N=any,V=any> extends WidgetGroup "
      "{"
      "drawBackground(batch:Batch,parentAlpha:number):void;drawIcons(batch:Batch,"
      "r:number,g:number,b:number,a:number,parent:N|null,nodes:GdxArray<N>,"
      "indent:number,plusMinusWidth:number):number;drawSelection(node:N,"
      "selection:Drawable,batch:Batch,x:number,y:number,width:number,"
      "height:number):void;drawOver(node:N,over:Drawable,batch:Batch,x:number,"
      "y:number,width:number,height:number):void;drawExpandIcon(node:N,"
      "icon:Drawable,batch:Batch,x:number,y:number):void;drawIcon(node:N,"
      "icon:Drawable,batch:Batch,x:number,y:number):void;getExpandIcon(node:N,"
      "iconX:number):Drawable;"
      "setStyle(style:SceneTreeStyle|null):void;getStyle():SceneTreeStyle;add(node:N):"
      "void;insert(index:number,node:N):void;remove():boolean;remove(node:N):void;"
      "getNodeAt(y:number):N|null;getSelection():Selection<N>;getSelectedNode():N|null;"
      "getSelectedValue():V|null;getRootNodes():GdxArray<N>;getNodes():"
      "GdxArray<N>;updateRootNodes():void;getOverNode():N|null;getOverValue():V|"
      "null;setOverNode(node:N|null):void;setPadding(padding:number):void;setPadding("
      "left:number,right:number):void;setIndentSpacing(spacing:number):void;"
      "getIndentSpacing():number;setYSpacing(spacing:number):void;getYSpacing():number;"
      "setIconSpacing(left:number,right:number):void;findExpandedValues(values:"
      "SelectionArray<V>):void;restoreExpandedValues(values:SelectionArray<V>):void;"
      "findNode(value:V|null):N|null;collapseAll():void;expandAll():void;"
      "getClickListener():ClickListener;} export declare const Tree:{new<N=any,V=any>("
      "style:SceneTreeStyle|Skin,name?:string):Tree<N,V>}; "
      "export interface SceneWindowStyle "
      "{background:any;titleFont:any;titleFontColor:any;stageBackground:any;} "
      "export interface Window extends Table "
      "{"
      "edge:number;dragging:boolean;newLabel(text:string,style:LabelStyle):Label;"
      "drawStageBackground(batch:Batch,parentAlpha:number,x:number,y:number,"
      "width:number,height:number):void;"
      "setStyle(style:SceneWindowStyle|null):void;getStyle():SceneWindowStyle;"
      "keepWithinStage():void;setKeepWithinStage(keep:boolean):void;isMovable():"
      "boolean;setMovable(movable:boolean):void;isModal():boolean;setModal(modal:"
      "boolean):void;isResizable():boolean;setResizable(resizable:boolean):void;"
      "setResizeBorder(size:number):void;isDragging():boolean;getTitleTable():Table;"
      "getTitleLabel():Label;} export declare const Window:{new(title:string|null,"
      "style:SceneWindowStyle|Skin,name?:string):Window}; "
      "export interface Dialog extends Window "
      "{"
      "ignoreTouchDown:InputListener;"
      "getContentTable():Table;getButtonTable():Table;text(label:Label):Dialog;text("
      "text:string|null,style?:SceneLabelStyle):Dialog;button(button:Button,result?:"
      "unknown):Dialog;button(text:string|null,result?:unknown,style?:"
      "SceneTextStyle):Dialog;show(stage:Stage,action?:SceneAction|null):Dialog;hide("
      "action?:SceneAction|null):void;setObject(actor:Actor,value:unknown):void;key("
      "code:number,value:unknown):Dialog;result(value:unknown):void;cancel():void;} "
      "export declare const Dialog:{new(title:string|null,style:SceneWindowStyle|Skin,"
      "name?:string):Dialog}; "
      "interface ScenePoint {x:number;y:number;} "
      "export interface ActorGestureListener extends EventListener {touchDown(event:"
      "InputEvent,x:number,y:number,pointer:number,button:number):void;touchUp(event:"
      "InputEvent,x:number,y:number,pointer:number,button:number):void;tap(event:"
      "InputEvent,x:number,y:number,count:number,button:number):void;longPress(actor:"
      "Actor,x:number,y:number):boolean;fling(event:InputEvent,velocityX:number,"
      "velocityY:number,button:number):void;pan(event:InputEvent,x:number,y:number,"
      "deltaX:number,deltaY:number):void;panStop(event:InputEvent,x:number,y:number,"
      "pointer:number,button:number):void;zoom(event:InputEvent,initial:number,"
      "distance:number):void;pinch(event:InputEvent,initial1:ScenePoint,initial2:"
      "ScenePoint,pointer1:ScenePoint,pointer2:ScenePoint):void;getGestureDetector():"
      "any;getTouchDownTarget():Actor|null;} export declare const ActorGestureListener:"
      "{new(halfTapSquare?:number,tapInterval?:number,longPress?:number,maxFlingDelay?:"
      "number):ActorGestureListener}; "
      "export interface Source {getActor():Actor;dragStart(event:InputEvent,x:number,y:"
      "number,pointer:number):Payload|null;drag(event:InputEvent,x:number,y:number,"
      "pointer:number):void;dragStop(event:InputEvent,x:number,y:number,pointer:number,"
      "payload:Payload|null,target:Target|null):void;} export declare const Source:{"
      "new(actor:Actor|null):Source}; "
      "export interface Target {getActor():Actor;drag(source:Source,payload:Payload,x:"
      "number,y:number,pointer:number):boolean;drop(source:Source,payload:Payload,x:"
      "number,y:number,pointer:number):void;reset(source:Source,payload:Payload):void;}"
      " "
      "export declare const Target:{new(actor:Actor|null):Target}; "
      "export interface DragAndDrop {addSource(source:Source):void;removeSource(source:"
      "Source):void;addTarget(target:Target):void;removeTarget(target:Target):void;"
      "clear():void;cancelTouchFocusExcept(source:Source):void;setTapSquareSize(half:"
      "number):void;setButton(button:number):void;setDragActorPosition(x:number,y:"
      "number):void;setTouchOffset(x:number,y:number):void;isDragging():boolean;"
      "getDragActor():Actor|null;getDragPayload():Payload|null;getDragSource():Source|"
      "null;setDragTime(millis:number):void;getDragTime():number;isDragValid():boolean;"
      "setCancelTouchFocus(cancel:boolean):void;setKeepWithinStage(keep:boolean):void;}"
      " "
      "export declare const DragAndDrop:{new():DragAndDrop;Source:{new(actor:Actor|"
      "null):Source};Target:{new(actor:Actor|null):Target}}; "
      "export interface DragScrollListener extends DragListener {setup(minSpeed:number,"
      "maxSpeed:number,tickSeconds:number,rampSeconds:number):void;setPadding(top:"
      "number,bottom:number):void;isAbove(y:number):boolean;isBelow(y:number):boolean;"
      "scroll(y:number):void;} export declare const DragScrollListener:{new(pane:"
      "ScrollPane):DragScrollListener}; "
      "export interface TooltipManager {initialTime:number;subsequentTime:number;"
      "resetTime:number;maxWidth:number;offsetX:number;offsetY:number;edgeDistance:"
      "number;enabled:boolean;animations:boolean;touchDown(tip:Tooltip):void;enter("
      "tip:Tooltip):void;hide(tip:Tooltip):void;hideAll():void;instant():void;"
      "showAction(tip:Tooltip):void;hideAction(tip:Tooltip):void;} export declare "
      "const TooltipManager:{new():TooltipManager;getInstance():TooltipManager}; "
      "export interface Tooltip<T extends Actor=Actor> extends InputListener "
      "{getManager():TooltipManager;getContainer():Container;setActor(actor:T|null):"
      "void;getActor():T;setInstant(instant:boolean):void;setAlways(always:"
      "boolean):void;setTouchIndependent(independent:boolean):void;hide():void;} "
      "export declare const Tooltip:{new<T extends Actor=Actor>(contents:T|null,"
      "manager?:TooltipManager):Tooltip<T>}; "
      "export interface SceneTooltipStyle {label:any;background:any;wrapWidth:number;} "
      "export interface TextTooltip extends Tooltip<Label> {"
      "newLabel(text:string|null,style:LabelStyle):Label;"
      "setStyle(style:"
      "SceneTooltipStyle|null):void;getStyle():SceneTooltipStyle;} export declare "
      "const TextTooltip:{new(text:string|null,style:SceneTooltipStyle|Skin,name?:"
      "string):TextTooltip;new(text:string|null,manager:TooltipManager,style:"
      "SceneTooltipStyle|Skin,name?:string):TextTooltip}; "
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
  zxv_export("Event", gdx_register(zxv_bind(scene_event_new, zxv_boolean(0)),
                                   "com.badlogic.gdx.scenes.scene2d.Event",
                                   GDX_DEFAULT_CTOR, 0));
  scene_input_type =
      gdx_register(zxv_bind(scene_event_new, zxv_boolean(1)), SCENE_BASE "InputEvent",
                   GDX_DEFAULT_CTOR, SCENE_BASE "Event");
  zxv_export("InputEvent", scene_input_type);
  zx_value focus = focus_event_class();
  scene_focus_type = focus;
  zxv_export("FocusEvent", focus);
  zx_value input_types = scene_input_types();
  zxv_export("Type", gdx_register(input_types, SCENE_BASE "InputEvent.Type",
                                  GDX_ENUM | GDX_STATIC | GDX_MEMBER, 0));
  zxv_export("InputListener",
             gdx_register(u_bind(listener_new, zxv_null(), INPUT_BASE, 0),
                          "com.badlogic.gdx.scenes.scene2d.InputListener",
                          GDX_DEFAULT_CTOR, 0));
  zxv_export("DragListener",
             gdx_register(u_bind(listener_new, zxv_null(), INPUT_DRAG, 0),
                          "com.badlogic.gdx.scenes.scene2d.utils.DragListener",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.InputListener"));
  zx_value listener_config = zxv_object();
  zx_value click = u_bind(listener_new, listener_config, INPUT_CLICK, 0);
  u_set(listener_config, "click", click);
  u_number(click, "visualPressedDuration", 0.1f);
  zxv_export("ClickListener",
             gdx_register(click, "com.badlogic.gdx.scenes.scene2d.utils.ClickListener",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.InputListener"));
  zxv_export("Payload",
             gdx_register(zxv_bind(payload_new, zxv_null()),
                          "com.badlogic.gdx.scenes.scene2d.utils.DragAndDrop.Payload",
                          GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC, 0));
  zx_value modes = zxv_import("./contracts.c", "Touchable");
  scene_stage_type = gdx_register(
      zxv_bind(stage_new, zxv_list(modes, u_get(focus, "Type"), input_types)),
      SCENE_BASE "Stage", 0, 0);
  u_set(scene_stage_type, "debug", zxv_boolean(0));
  zxv_export("Stage", scene_stage_type);
  zx_value actor = gdx_register(u_bind(scene_actor_new, modes, 0, 0),
                                SCENE_BASE "Actor", GDX_DEFAULT_CTOR, 0);
  zxv_export("Actor", actor);
  zx_value change =
      gdx_register(zxv_bind(change_event_new, zxv_null()), CHANGE_EVENT,
                   GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, SCENE_BASE "Event");
  zxv_export("ChangeEvent", change);
  zxv_export("ChangeListener",
             gdx_register(zxv_bind(plain_listener_new, zxv_boolean(0)), CHANGE_LISTENER,
                          0, 0));
  zxv_export("FocusListener", gdx_register(zxv_bind(plain_listener_new, zxv_boolean(1)),
                                           FOCUS_LISTENER, 0, 0));
  scene_touch_type =
      gdx_register(zxv_bind(touch_focus_new, zxv_null()), SCENE_BASE "Stage.TouchFocus",
                   GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, 0);
  zxv_export("TouchFocus", scene_touch_type);
  zxv_export("DebugRect", gdx_register(zxv_bind(debug_rect_new, zxv_null()),
                                       SCENE_BASE "ui.Table.DebugRect",
                                       GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR,
                                       "com.badlogic.gdx.math.Rectangle"));
  zxv_export("TintedDrawable",
             gdx_register(zxv_bind(tinted_new, zxv_null()),
                          SCENE_BASE "ui.Skin.TintedDrawable",
                          GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, 0));
  zxv_export("EventListener", scene_interface(SCENE_BASE "EventListener"));
  zxv_export("Styleable", scene_interface(SCENE_BASE "ui.Styleable"));
  zxv_export("Disableable", scene_interface(SCENE_BASE "utils.Disableable"));
  zxv_export("Cullable", scene_interface(SCENE_BASE "utils.Cullable"));
  zxv_export("Layout", scene_interface(SCENE_BASE "utils.Layout"));
  zxv_export("TextFieldFilter",
             gdx_register(zxv_object(), SCENE_BASE "ui.TextField.TextFieldFilter",
                          GDX_STATIC | GDX_MEMBER, 0));
  zxv_export("FinishableAction", scene_interface(SCENE_ACTIONS "FinishableAction"));
  zxv_export("Action", base_action_class(SCENE_BASE "Action", BASE_ACTION, 0));
  zxv_export("TemporalAction", base_action_class(SCENE_ACTIONS "TemporalAction",
                                                 BASE_TEMPORAL, SCENE_BASE "Action"));
  zxv_export("RelativeTemporalAction",
             base_action_class(SCENE_ACTIONS "RelativeTemporalAction", BASE_RELATIVE,
                               SCENE_ACTIONS "TemporalAction"));
  zxv_export("EventAction", base_action_class(SCENE_ACTIONS "EventAction", BASE_EVENT,
                                              SCENE_BASE "Action"));
  zxv_export("DelegateAction", base_action_class(SCENE_ACTIONS "DelegateAction",
                                                 BASE_DELEGATE, SCENE_BASE "Action"));
  zxv_export("Group",
             gdx_register(u_bind(scene_actor_new, modes, 1, 0),
                          "com.badlogic.gdx.scenes.scene2d.Group", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.Actor"));
  zxv_export("FloatAction", action_constructor("Float", ACT_FLOAT));
  zxv_export("IntAction", action_constructor("Int", ACT_INT));
  zxv_export("MoveToAction", action_constructor("MoveTo", ACT_MOVE));
  zxv_export("SizeToAction", action_constructor("SizeTo", ACT_SIZE));
  zxv_export("ScaleToAction", action_constructor("ScaleTo", ACT_SCALE));
  zxv_export("RotateToAction", action_constructor("RotateTo", ACT_ROTATE));
  zxv_export("AlphaAction", action_constructor("Alpha", ACT_ALPHA));
  zxv_export("ColorAction", action_constructor("Color", ACT_COLOR));
  zxv_export("MoveByAction", action_constructor("MoveBy", ACT_MOVE_BY));
  zxv_export("SizeByAction", action_constructor("SizeBy", ACT_SIZE_BY));
  zxv_export("ScaleByAction", action_constructor("ScaleBy", ACT_SCALE_BY));
  zxv_export("RotateByAction", action_constructor("RotateBy", ACT_ROTATE_BY));
  zxv_export("VisibleAction", action_constructor("Visible", ACT_VISIBLE));
  zxv_export("TouchableAction", action_constructor("Touchable", ACT_TOUCH));
  zxv_export("RemoveActorAction", action_constructor("RemoveActor", ACT_REMOVE));
  zxv_export("ParallelAction", action_constructor("Parallel", ACT_PARALLEL));
  zxv_export("SequenceAction", action_constructor("Sequence", ACT_SEQUENCE));
  zxv_export("AddAction", action_constructor("Add", ACT_ADD));
  zxv_export("RemoveAction", action_constructor("Remove", ACT_REMOVE_ACTION));
  zxv_export("DelayAction", action_constructor("Delay", ACT_DELAY));
  zxv_export("TimeScaleAction", action_constructor("TimeScale", ACT_TIME_SCALE));
  zxv_export("AfterAction", action_constructor("After", ACT_AFTER));
  zxv_export("AddListenerAction", action_constructor("AddListener", ACT_ADD_LISTENER));
  zxv_export("RemoveListenerAction",
             action_constructor("RemoveListener", ACT_REMOVE_LISTENER));
  zxv_export("RunnableAction", action_constructor("Runnable", ACT_RUN));
  zxv_export("LayoutAction", action_constructor("Layout", ACT_LAYOUT));
  zxv_export("CountdownEventAction",
             gdx_register(u_bind(scene_action_new, zxv_string("CountdownEvent"),
                                 ACT_COUNTDOWN, 0),
                          action_class(ACT_COUNTDOWN), 0,
                          action_parent(ACT_COUNTDOWN)));
  zx_value repeat = action_constructor("Repeat", ACT_REPEAT);
  u_number(repeat, "FOREVER", -1);
  zxv_export("RepeatAction", repeat);
  zx_value actions = scene_factories();
  zxv_export("Actions",
             gdx_register(actions, SCENE_ACTIONS "Actions", GDX_DEFAULT_CTOR, 0));
  zx_value cache = zxv_array();
  zx_value values = layout_values(cache);
  zx_value fixed = zxv_bind(layout_fixed_new, zxv_null());
  u_set(fixed, "valueOf", zxv_bind(layout_fixed_new, cache));
  zxv_export("Value", gdx_register(values, SCENE_BASE "ui.Value", 0, 0));
  zxv_export("Fixed", gdx_register(fixed, SCENE_BASE "ui.Value.Fixed",
                                   GDX_MEMBER | GDX_STATIC, SCENE_BASE "ui.Value"));
  zx_value pools = zxv_call0(zxv_import("./collections.c", "PoolManager"));
  pool_add(pools, zxv_import("./gdx.c", "Rectangle"));
  pool_add(pools, zxv_import("./collections.c", "Array"));
  pool_add(pools, zxv_import("./records.c", "GlyphLayout"));
  zxv_method2(pools, "addPool", change, change);
  u_set(actor, "POOLS", pools);
  zx_value cells = layout_cell_constructor(cache, values);
  zxv_export("Cell", gdx_register(cells, SCENE_BASE "ui.Cell", GDX_DEFAULT_CTOR, 0));
  zx_value table = table_constructor(modes, cache, cells);
  zxv_export("ButtonGroup",
             gdx_register(scene_extensible(zxv_bind(button_group_new, zxv_null())),
                          SCENE_BASE "ui.ButtonGroup", GDX_DEFAULT_CTOR, 0));
  zxv_export("Touchpad",
             gdx_register(u_bind(pad_new, modes, 0, 0), SCENE_BASE "ui.Touchpad", 0,
                          SCENE_BASE "ui.Widget"));
  zx_value field_binding = zxv_list(modes, click),
           field = zxv_bind(field_new, field_binding);
  u_push(field_binding, field);
  u_push(field_binding, zxv_number(0));
  zxv_export("TextArea",
             scene_extensible(gdx_register(
                 zxv_bind(field_new, zxv_list(modes, click, field, zxv_number(1))),
                 SCENE_BASE "ui.TextArea", 0, SCENE_BASE "ui.TextField")));
  zxv_export("TextFieldClickListener",
             gdx_register(u_bind(field_listener_new, click, 0, 0), FIELD_LISTENER,
                          GDX_MEMBER, SCENE_BASE "utils.ClickListener"));
  zxv_export("TextAreaListener",
             gdx_register(u_bind(field_listener_new, click, 1, 0), AREA_LISTENER,
                          GDX_MEMBER, FIELD_LISTENER));
  zxv_export("OnscreenKeyboard",
             gdx_register(zxv_object(), FIELD_KEYBOARD, GDX_STATIC | GDX_MEMBER, 0));
  zxv_export("NativeOnscreenKeyboard",
             gdx_register(zxv_bind(native_keyboard_new, zxv_null()), NATIVE_KEYBOARD,
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, 0));
  u_number(field, "undoMax", 10);
  static const char *const keys[] = {"BACKSPACE",       "TAB",    "NEWLINE",
                                     "CARRIAGE_RETURN", "DELETE", "BULLET"};
  static const int codes[] = {8, 9, 10, 13, 127, 0x2022};
  for (int i = 0; i < u_count(codes); i++) {
    u_number(field, keys[i], codes[i]);
  }
  u_number(field, "keyRepeatInitialTime", 0.4f);
  u_number(field, "keyRepeatTime", 0.1f);
  u_set(field, "DEFAULT_ONSCREEN_KEYBOARD",
        field_default_keyboard(zxv_null(), zxv_array()));
  zxv_export("TextFieldListener",
             gdx_register(zxv_object(), SCENE_BASE "ui.TextField.TextFieldListener",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("TextField",
             scene_extensible(gdx_register(field, SCENE_BASE "ui.TextField", 0,
                                           SCENE_BASE "ui.Widget")));
  zxv_export("DigitsOnlyFilter",
             gdx_register(zxv_bind(field_digits_new, zxv_null()), DIGITS_FILTER, 0, 0));
  zxv_export("DefaultOnscreenKeyboard",
             gdx_register(zxv_bind(field_default_keyboard, zxv_null()),
                          SCENE_BASE "ui.TextField.DefaultOnscreenKeyboard", 0, 0));
  zx_value select_binding = zxv_list(modes, click, actions);
  zxv_export("SelectBox", scene_extensible(gdx_register(
                              zxv_bind(select_box_new, select_binding),
                              SCENE_BASE "ui.SelectBox", 0, SCENE_BASE "ui.Widget")));
  zxv_export("SelectBoxScrollPane", scene_pane_type = scene_extensible(gdx_register(
                                        zxv_bind(select_pane_new, select_binding),
                                        SELECT_PANE, 0, SCENE_BASE "ui.ScrollPane")));
  zxv_export("List", scene_list_type = scene_extensible(gdx_register(
                         u_bind(list_new, modes, 0, 0), SCENE_BASE "ui.List", 0,
                         SCENE_BASE "ui.Widget")));
  zxv_export("Label", scene_label_type = scene_extensible(gdx_register(
                          u_bind(label_new, modes, 0, 0), SCENE_BASE "ui.Label", 0,
                          SCENE_BASE "ui.Widget")));
  zxv_export("TextButton", scene_extensible(gdx_register(
                               zxv_bind(text_button_new,
                                        zxv_list(table, click, modes, zxv_number(0))),
                               SCENE_BASE "ui.TextButton", 0, SCENE_BASE "ui.Button")));
  zxv_export(
      "ImageTextButton",
      scene_extensible(gdx_register(
          zxv_bind(text_button_new, zxv_list(table, click, modes, zxv_number(1))),
          SCENE_BASE "ui.ImageTextButton", 0, SCENE_BASE "ui.Button")));
  zxv_export("CheckBox", scene_extensible(gdx_register(
                             zxv_bind(text_button_new,
                                      zxv_list(table, click, modes, zxv_number(2))),
                             SCENE_BASE "ui.CheckBox", 0, SCENE_BASE "ui.TextButton")));
  zxv_export("ImageButton",
             scene_extensible(
                 gdx_register(zxv_bind(image_button_new, zxv_list(table, click, modes)),
                              SCENE_BASE "ui.ImageButton", 0, SCENE_BASE "ui.Button")));
  zxv_export("Button",
             scene_extensible(gdx_register(zxv_bind(button_new, zxv_list(table, click)),
                                           SCENE_BASE "ui.Button", GDX_DEFAULT_CTOR,
                                           SCENE_BASE "ui.Table")));
  zxv_export("Table", gdx_register(table, "com.badlogic.gdx.scenes.scene2d.ui.Table",
                                   GDX_DEFAULT_CTOR,
                                   "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup"));
  zxv_export("Widget",
             gdx_register(u_bind(widget_new, modes, 0, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.Widget", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.Actor"));
  zxv_export("ParticleEffectActor",
             gdx_register(u_bind(particle_actor_new, modes, 0, 0),
                          SCENE_BASE "ui.ParticleEffectActor", 0, SCENE_BASE "Actor"));
  zxv_export("WidgetGroup",
             gdx_register(u_bind(widget_new, modes, 1, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup",
                          GDX_DEFAULT_CTOR, "com.badlogic.gdx.scenes.scene2d.Group"));
  zxv_export("Container",
             gdx_register(zxv_bind(container_new, zxv_list(modes, values, cache)),
                          "com.badlogic.gdx.scenes.scene2d.ui.Container",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup"));
  zxv_export("Slider", scene_extensible(gdx_register(u_bind(slider_new, modes, 0, 0),
                                                     SCENE_BASE "ui.Slider", 0,
                                                     SCENE_BASE "ui.ProgressBar")));
  zxv_export("ProgressBar", scene_extensible(gdx_register(
                                u_bind(bar_new, modes, 0, 0),
                                "com.badlogic.gdx.scenes.scene2d.ui.ProgressBar", 0,
                                "com.badlogic.gdx.scenes.scene2d.ui.Widget")));
  zxv_export("Stack",
             gdx_register(u_bind(stack_new, modes, 1, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.Stack", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup"));
  zxv_export("Image", scene_image_type = gdx_register(
                          u_bind(image_new, modes, 0, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.Image", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.ui.Widget"));
  zxv_export("ScrollPane", scene_extensible(gdx_register(
                               u_bind(scroll_new, modes, 1, 0),
                               "com.badlogic.gdx.scenes.scene2d.ui.ScrollPane", 0,
                               "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup")));
  zxv_export("SplitPane", scene_extensible(gdx_register(
                              u_bind(pane_new, modes, 1, 0),
                              "com.badlogic.gdx.scenes.scene2d.ui.SplitPane", 0,
                              "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup")));
  zxv_export("Skin", gdx_register(scene_extensible(zxv_bind(skin_new, zxv_null())),
                                  SKIN_CLASS, GDX_DEFAULT_CTOR, 0));
  zxv_export("UIUtils",
             gdx_register(ui_utils(), "com.badlogic.gdx.scenes.scene2d.utils.UIUtils",
                          0, NULL));
  zxv_export("Selection",
             gdx_register(zxv_bind(selection_new, zxv_null()),
                          SCENE_BASE "utils.Selection", GDX_DEFAULT_CTOR, 0));
  zxv_export("ArraySelection", gdx_register(zxv_bind(array_selection_new, zxv_null()),
                                            SCENE_BASE "utils.ArraySelection", 0,
                                            SCENE_BASE "utils.Selection"));
  zx_value labels = u_bind(label_new, modes, 0, 0), window = zxv_list(table, labels),
           texts = zxv_bind(text_button_new,
                            zxv_list(table, click, modes, zxv_number(TEXT_ONLY)));
  zxv_export("Window",
             scene_extensible(gdx_register(zxv_bind(window_new, window), WINDOW_NAME, 0,
                                           SCENE_BASE "ui.Table")));
  zxv_export("Dialog", scene_extensible(gdx_register(
                           zxv_bind(dialog_new, zxv_list(window, texts, actions)),
                           SCENE_BASE "ui.Dialog", 0, WINDOW_NAME)));
  zx_value holder = zxv_bind(container_new, zxv_list(modes, values, cache)),
           managers = zxv_bind(tip_manager_new, actions),
           current = zxv_bind(tip_manager, zxv_list(actions, zxv_object())),
           tips = zxv_list(holder, current);
  u_set(managers, "getInstance", current);
  zx_value source = gdx_register(zxv_bind(drop_part_new, zxv_boolean(0)),
                                 DROP_NAME ".Source", GDX_STATIC | GDX_MEMBER, NULL),
           target = gdx_register(zxv_bind(drop_part_new, zxv_boolean(1)),
                                 DROP_NAME ".Target", GDX_STATIC | GDX_MEMBER, NULL),
           drops = zxv_bind(drop_new, zxv_null());
  u_set(drops, "Source", source);
  u_set(drops, "Target", target);
  zxv_export("Source", source);
  zxv_export("Target", target);
  zxv_export("DragAndDrop", gdx_register(drops, DROP_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("DragScrollListener", gdx_register(zxv_bind(drag_scroll_new, zxv_null()),
                                                SCENE_BASE "utils.DragScrollListener",
                                                0, SCENE_BASE "utils.DragListener"));
  zxv_export("ActorGestureListener",
             gdx_register(zxv_bind(gesture_listener_new, zxv_null()),
                          SCENE_BASE "utils.ActorGestureListener", GDX_DEFAULT_CTOR,
                          NULL));
  zxv_export("TooltipManager",
             gdx_register(managers, SCENE_BASE "ui.TooltipManager", 0, NULL));
  zxv_export("Tooltip", gdx_register(zxv_bind(tooltip_new, tips), TOOLTIP_NAME, 0,
                                     SCENE_BASE "InputListener"));
  zxv_export("TextTooltip", scene_extensible(gdx_register(
                                zxv_bind(text_tooltip_new, zxv_list(tips, labels)),
                                SCENE_BASE "ui.TextTooltip", 0, TOOLTIP_NAME)));
  zxv_export("Tree", gdx_register(zxv_bind(tree_new, zxv_list(modes, click)), TREE_NAME,
                                  0, SCENE_BASE "ui.WidgetGroup"));
  zxv_export("Node", gdx_register(zxv_bind(node_new, zxv_null()), TREE_NAME ".Node",
                                  GDX_STATIC | GDX_MEMBER, 0));
  zxv_export("HorizontalGroup",
             gdx_register(u_bind(flow_new, modes, 0, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.HorizontalGroup",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup"));
  zxv_export("VerticalGroup",
             gdx_register(u_bind(flow_new, modes, 1, 0),
                          "com.badlogic.gdx.scenes.scene2d.ui.VerticalGroup",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.scenes.scene2d.ui.WidgetGroup"));
}
