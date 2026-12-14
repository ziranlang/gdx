export interface Vector2 {
  x: number;
  y: number;
  set(value: Vector2 | number, y?: number): Vector2;
  cpy(): Vector2;
  add(value: Vector2 | number, y?: number): Vector2;
  sub(value: Vector2 | number, y?: number): Vector2;
  scl(value: Vector2 | number, y?: number): Vector2;
  nor(): Vector2;
  len(): number;
  len2(): number;
  dst(value: Vector2 | number, y?: number): number;
  dst2(value: Vector2 | number, y?: number): number;
  dot(value: Vector2 | number, y?: number): number;
  crs(value: Vector2 | number, y?: number): number;
  isZero(): boolean;
  setZero(): Vector2;
  lerp(target: Vector2, alpha: number): Vector2;
  rotateRad(radians: number): Vector2;
  rotateDeg(degrees: number): Vector2;
  mulAdd(value: Vector2, scalar: number): Vector2;
}

export interface Rectangle {
  x: number;
  y: number;
  width: number;
  height: number;
  set(x: Rectangle | number, y?: number, width?: number, height?: number): Rectangle;
  setPosition(x: Vector2 | number, y?: number): Rectangle;
  setSize(width: number, height?: number): Rectangle;
  setCenter(x: Vector2 | number, y?: number): Rectangle;
  getCenter(out: Vector2): Vector2;
  contains(x: Vector2 | Rectangle | number, y?: number): boolean;
  overlaps(other: Rectangle): boolean;
  area(): number;
  perimeter(): number;
  getX(): number;
  getY(): number;
  getWidth(): number;
  getHeight(): number;
  setX(x: number): Rectangle;
  setY(y: number): Rectangle;
  setWidth(width: number): Rectangle;
  setHeight(height: number): Rectangle;
}
