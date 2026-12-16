export interface Vector3 {
  x: number;
  y: number;
  z: number;
  set(value: Vector3 | number[] | number, y?: number, z?: number): Vector3;
  cpy(): Vector3;
  add(value: Vector3 | number, y?: number, z?: number): Vector3;
  sub(value: Vector3 | number, y?: number, z?: number): Vector3;
  scl(value: Vector3 | number, y?: number, z?: number): Vector3;
  nor(): Vector3;
  len(): number;
  len2(): number;
  dst(value: Vector3 | number, y?: number, z?: number): number;
  dst2(value: Vector3 | number, y?: number, z?: number): number;
  dot(value: Vector3 | number, y?: number, z?: number): number;
  crs(value: Vector3 | number, y?: number, z?: number): Vector3;
  setZero(): Vector3;
  lerp(target: Vector3, alpha: number): Vector3;
  mulAdd(value: Vector3, multiplier: Vector3 | number): Vector3;
  limit(length: number): Vector3;
  limit2(lengthSquared: number): Vector3;
  clamp(min: number, max: number): Vector3;
  setLength(length: number): Vector3;
  setLength2(lengthSquared: number): Vector3;
  isUnit(margin?: number): boolean;
  isZero(margin?: number): boolean;
  epsilonEquals(
    value: Vector3 | number | null,
    yOrEpsilon?: number,
    z?: number,
    epsilon?: number
  ): boolean;
  isOnLine(other: Vector3, epsilon?: number): boolean;
  isCollinear(other: Vector3, epsilon?: number): boolean;
  isCollinearOpposite(other: Vector3, epsilon?: number): boolean;
  isPerpendicular(other: Vector3, epsilon?: number): boolean;
  hasSameDirection(other: Vector3): boolean;
  hasOppositeDirection(other: Vector3): boolean;
}
