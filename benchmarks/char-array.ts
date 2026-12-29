// Validate every UTF-16 unit outside each timed interval, including the NUL
// and surrogate halves. Use the backing array directly to catch stale caches.
import { monotonicMilliseconds } from "../../time/clock.c";
import { CharArray } from "../arrays.c";

function measure(separator: string) {
  const pattern = "A\u0000é😀Z";
  const input = new CharArray(pattern.repeat(16384));
  const units = pattern.split("");
  const expected =
    (units.join(separator) + separator).repeat(16383) + units.join(separator);
  const times: number[] = [];
  for (let i = 0; i < 6; i++) {
    input.items[0] = 65 + i;
    const start = monotonicMilliseconds();
    const output = separator ? input.toString(separator) : input.toString();
    const elapsed = monotonicMilliseconds() - start;
    if (output !== String.fromCharCode(65 + i) + expected.slice(1)) {
      throw new Error("CharArray content mismatch");
    }
    if (i) {
      times.push(elapsed);
    }
  }
  times.sort((a, b) => a - b);
  console.log("units", expected.length, "median ms", times[2]);
}

measure("");
measure("|");
