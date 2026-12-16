import type { Vector2 } from "./gdx.types.d.ts";

export interface Circle {
  x: number;
  y: number;
  radius: number;
  set(x: number | Vector2 | Circle, y?: number | Vector2, radius?: number): void;
  setPosition(x: number | Vector2, y?: number): void;
  setX(x: number): void;
  setY(y: number): void;
  setRadius(radius: number): void;
  contains(x: number | Vector2 | Circle, y?: number): boolean;
  overlaps(circle: Circle): boolean;
  area(): number;
  circumference(): number;
  equals(other: unknown): boolean;
  hashCode(): number;
}

export interface Ellipse {
  x: number;
  y: number;
  width: number;
  height: number;
  set(
    x: number | Vector2 | Circle | Ellipse,
    y?: number | Vector2,
    width?: number,
    height?: number
  ): void;
  setPosition(x: number | Vector2, y?: number): Ellipse;
  setSize(width: number, height: number): Ellipse;
  contains(x: number | Vector2, y?: number): boolean;
  area(): number;
  circumference(): number;
  equals(other: unknown): boolean;
  hashCode(): number;
}

export interface GridPoint2 {
  x: number;
  y: number;
  set(x: number | GridPoint2, y?: number): GridPoint2;
  add(x: number | GridPoint2, y?: number): GridPoint2;
  sub(x: number | GridPoint2, y?: number): GridPoint2;
  cpy(): GridPoint2;
  dst(x: number | GridPoint2, y?: number): number;
  dst2(x: number | GridPoint2, y?: number): number;
  equals(other: unknown): boolean;
  hashCode(): number;
}

export interface GridPoint3 {
  x: number;
  y: number;
  z: number;
  set(x: number | GridPoint3, y?: number, z?: number): GridPoint3;
  add(x: number | GridPoint3, y?: number, z?: number): GridPoint3;
  sub(x: number | GridPoint3, y?: number, z?: number): GridPoint3;
  cpy(): GridPoint3;
  dst(x: number | GridPoint3, y?: number, z?: number): number;
  dst2(x: number | GridPoint3, y?: number, z?: number): number;
  equals(other: unknown): boolean;
  hashCode(): number;
}
