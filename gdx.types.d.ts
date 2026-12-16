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
  isZero(margin?: number): boolean;
  setZero(): Vector2;
  lerp(target: Vector2, alpha: number): Vector2;
  rotateRad(radians: number): Vector2;
  rotateDeg(degrees: number): Vector2;
  mulAdd(value: Vector2, scalar: number | Vector2): Vector2;
  limit(length: number): Vector2;
  limit2(lengthSquared: number): Vector2;
  clamp(min: number, max: number): Vector2;
  setLength(length: number): Vector2;
  setLength2(lengthSquared: number): Vector2;
  angle(reference?: Vector2): number;
  angleDeg(reference?: Vector2): number;
  angleRad(reference?: Vector2): number;
  setAngle(degrees: number): Vector2;
  setAngleDeg(degrees: number): Vector2;
  setAngleRad(radians: number): Vector2;
  rotate(degrees: number): Vector2;
  rotateAround(reference: Vector2, degrees: number): Vector2;
  rotateAroundDeg(reference: Vector2, degrees: number): Vector2;
  rotateAroundRad(reference: Vector2, radians: number): Vector2;
  rotate90(direction: number): Vector2;
  epsilonEquals(
    value: Vector2 | number | null,
    yOrEpsilon?: number,
    epsilon?: number
  ): boolean;
  isUnit(margin?: number): boolean;
  isOnLine(other: Vector2, epsilon?: number): boolean;
  isCollinear(other: Vector2, epsilon?: number): boolean;
  isCollinearOpposite(other: Vector2, epsilon?: number): boolean;
  isPerpendicular(other: Vector2, epsilon?: number): boolean;
  hasSameDirection(other: Vector2): boolean;
  hasOppositeDirection(other: Vector2): boolean;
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
  getPosition(out: Vector2): Vector2;
  getSize(out: Vector2): Vector2;
  getAspectRatio(): number;
  merge(value: Rectangle | Vector2 | number, y?: number): Rectangle;
  fitInside(other: Rectangle): Rectangle;
  fitOutside(other: Rectangle): Rectangle;
  getX(): number;
  getY(): number;
  getWidth(): number;
  getHeight(): number;
  setX(x: number): Rectangle;
  setY(y: number): Rectangle;
  setWidth(width: number): Rectangle;
  setHeight(height: number): Rectangle;
}
