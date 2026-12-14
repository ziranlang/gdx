# libGDX bindings for ZX

`gdx.c` is a portable C module. Ziran compiles it into the same linked program
as the client. The implementation shares `ziran_vector.h` with the physics
library and uses portable value helpers from `ui/components.h`. A headless
program can use vectors and rectangles without opening a window.

```ts
import { Rectangle, Vector2 } from "./gdx.c";

const velocity = new Vector2(3, 4).nor().scl(10);
const player = new Rectangle(0, 0, 16, 12);
player.setPosition(velocity);
```

See `gdx.d.ts` for the supported methods. Regenerate it in the Ziran checkout
with `npm run bindings -- modules/gdx`. Run `npm run coverage:libgdx` there to
compare supported operations to upstream. The upstream JAR and JDK are used
only in the reference process. The module neither loads Java bytecode nor
starts a JVM. The pinned upstream version is a measurement target, and the
bindings cover a subset of it.

The SDK reads `java.bindings` at compile time. Import the listed fully
qualified class names in Java to use these same C exports. Each line maps a
class to a module source relative to this directory. Entries ending in `.d.ts`
provide interfaces such as `ApplicationListener` for type checking only.

`game.c` connects an application listener to the host frame and pointer events.
Its `Game` delegates to a `Screen`. `FitViewport` handles letterboxing and
pointer conversion. `Texture` wraps an imported image and its dimensions, and
`SpriteBatch` uses the shared math module's affine transforms to produce ordered
ZX image elements. See `game.d.ts` for the API and the
[Petal Catch launcher](https://git.waozi.xyz/ziran/ziran/src/branch/master/examples/gdx/main.tsx)
for the frame loop and lifecycle.

`audio.c` provides `audio.newSound(resource)` and `audio.newMusic(resource)`
through the existing audio provider. Set looping on music before playback.
Use `dispose()` to stop all voices owned by either resource. See `audio.d.ts`
for voice controls and the [SDK guide](https://git.waozi.xyz/ziran/ziran/src/branch/master/docs/libgdx.md)
for the supported subset and host requirements.
