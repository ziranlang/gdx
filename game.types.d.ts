import type { Element, Resource } from "ziran";
import type { Vector2 } from "./gdx";

export interface ApplicationListener {
  create(): void;
  resize(width: number, height: number): void;
  render(): void;
  pause(): void;
  resume(): void;
  dispose(): void;
}

export interface Screen {
  show(): void;
  hide(): void;
  render(delta: number): void;
  resize(width: number, height: number): void;
  pause(): void;
  resume(): void;
  dispose(): void;
}

export interface Game extends ApplicationListener {
  setScreen(screen: Screen | null): void;
  getScreen(): Screen | null;
}

export interface Services {
  graphics: { getWidth(): number; getHeight(): number; getDeltaTime(): number };
  input: {
    getX(): number;
    getY(): number;
    isTouched(): boolean;
    justTouched(): boolean;
  };
}

export interface Host {
  frame(timeMillis: number, width: number, height: number): boolean;
  pointer(x: number, y: number, pressed: boolean): void;
  pause(): void;
  resume(): void;
  dispose(): void;
}

export interface FitViewport {
  update(width: number, height: number, centerCamera?: boolean): void;
  getWorldWidth(): number;
  getWorldHeight(): number;
  getScreenX(): number;
  getScreenY(): number;
  getScreenWidth(): number;
  getScreenHeight(): number;
  project(point: Vector2): Vector2;
  unproject(point: Vector2): Vector2;
}

export interface Texture {
  getWidth(): number;
  getHeight(): number;
  dispose(): void;
}

export interface SpriteBatch {
  begin(): void;
  draw(texture: Texture, x: number, y: number, width?: number, height?: number): void;
  flush(): void;
  end(): void;
  isDrawing(): boolean;
  dispose(): void;
  view(): Element;
}
