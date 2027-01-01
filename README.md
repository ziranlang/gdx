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

`Vector2`, `Vector3` and `Vector4` expose shared axis, `Zero` and `One` objects. Call
`cpy()` before changing a shared vector. Static `len`, `len2`, `dot`, `dst`
and `dst2` accept individual coordinates. `Vector2` also provides static
`angleDeg` and `angleRad`. Components round to Java float precision on assignment.
`idt` compares numeric values while `equals` and `hashCode` use Java float bits.

`Scaling` in `gdx.c` implements `fit`, `contain`, `fill`, `fillX`, `fillY`,
`stretch`, `stretchX`, `stretchY` and `none`. These modes share one mutable
`Vector2`. Use `Scaling.fit.apply(8, 4, 32, 12).cpy()` to retain a size across
subsequent calls. `contain` caps the scale at one.

`MathUtils.random.setSeed(seed)` controls the stream shared by all three
`setToRandomDirection()` methods and the boolean, sign and triangular draws.
Construct `RandomXS128` for an independent stream. Seeds and bounds must be
exact integers in the ZX number range (up to 2⁵³ − 1 in magnitude). The stream
retains all 128 state bits between draws. `getState(index)` and unbounded
`nextLong()` reject results outside the exact integer range. A draw advances the
stream even when its result is too large. Use bounded `nextLong(n)` for a
representable result on every draw. `MathUtils.random` takes one or two bounds.
ZX numbers carry no primitive tags, so fractional bounds select float arithmetic,
integers outside the signed 32-bit range select long arithmetic and other
integers select the inclusive int overload.

`vector3.c` also exports `Vector4`, `Plane`, `Sphere`, `Segment`, `Ray`,
`BoundingBox`, `OrientedBoundingBox` and `Frustum`. `Frustum.update()` accepts
an inverse projection-view matrix and updates the existing planes and corners.
For `boundsInFrustum` the vector overload takes full dimensions, while the
six-number overload takes half extents. `OrientedBoundingBox.setTransform()`
refreshes the cached inverse, axes and vertices after a transform change.
`BoundingBox.set` accepts a Java list or an array of points. Containment of
an oriented box checks each of its eight transformed corners.

`OrthographicCamera` and `PerspectiveCamera` implement `Camera` transforms
including projection, unprojection and picking with explicit bounds or the
current graphics dimensions. The picking ray is reused. Call `update()` after moving a
camera. `update(false)` refreshes the view, projection and combined matrices
while preserving the previous inverse matrix and frustum.

`DirectionalLight`, `PointLight` and `SpotLight` retain their color and vector
objects when updated. The combined `set` methods normalize directions, while
`setDirection` stores the supplied components. `AmbientCubemap.add` accumulates
light across the six faces. `SphericalHarmonics` stores 27 RGB coefficients.

Constructors copy input vectors. Ray directions are normalized on construction and `set()`.
After editing `box.min` or `box.max` directly, call `box.update()` to refresh the
cached center and dimensions. Tangent spheres do not overlap. Boxes can intersect
at a shared boundary.

Vector operations include length limiting and clamping, angles in degrees and
radians, rotation around a point, and tolerance and direction comparisons.
`Rectangle.fromString("[1.5,-3,4,5]")` parses four Java floats and returns the
same rectangle. Invalid text leaves all four fields unchanged. Rectangle and
ellipse `toString()` use square brackets. Circles print `x,y,radius` and grid
points use parentheses with spaces after commas.

Rectangle merging and fitting mutate the receiver; `getPosition`, `getSize`
and `getCenter` write into the supplied vector. The adapter preserves libGDX's
float boundary and defaults while calling the shared vector core for arithmetic.

`Vector2`, `Vector3` and `Vector4` parse parenthesized, comma-separated coordinates with
`fromString`. Parsing validates every coordinate before changing the receiver.
`Vector3.rotate` accepts an axis and an angle in degrees or an angle followed
by the three axis components. `rotateRad` and `setFromSpherical` take radians.
`Vector3.slerp` uses linear interpolation for nearly parallel or opposite inputs.

`Vector4` accepts four scalars, a float array, a copy, a `Vector2` with two
more coordinates or a `Vector3` with a fourth coordinate. `isOnLine` compares
the ratios for the nonzero coordinates, using the supplied tolerance.

`Matrix3` in `math.c` stores its nine values in column-major order. `getValues()`
returns the live `val` array. `trn` adds a translation directly and `translate`
postmultiplies the matrix. Both vector classes accept `mul(matrix)`.

`Matrix4` keeps a live, column-major array of 16 values. `setAsAffine` changes
only the six 2D coefficients. `Vector3.mul` includes translation and `rot` uses
only the linear part. A transformed ray normalizes its new direction. A box
transforms all eight corners before reporting its new axis-aligned bounds.
`scale` multiplies whole columns, while `scl` changes the three diagonal
entries. `translate` uses the current basis. Orthographic and perspective
projections overwrite the matrix, including its fourth row. The static
`mulVec`, `prj` and `rot` methods transform a single triple or a strided
range of triples in a flat array. The stride and offset count floats.
`setToLookAt` builds a view from a direction or from an eye and a target.
`setToWorld` stores the supplied position. `rotateTowardTarget` keeps the
current translation. `avg` blends translation, rotation and scale separately.
For two matrices the weight applies to the receiver. For an array each weight
applies to the corresponding element.
`mul` and `mulLeft` compose on opposite sides and allow either input to alias
the result. `inv()` throws on a singular matrix. `Matrix4.inv(values)` returns
false and keeps the array intact. `toNormalMatrix()` clears the translation
before computing the inverse transpose.

`Quaternion` uses `(x, y, z, w)` order and angles in degrees unless the method
ends in `Rad`. `mul` multiplies on the right and `mulLeft` on the left.
`transform` updates the supplied vector. `Matrix4` accepts a quaternion or a
position, orientation and scale. `getRotation` writes into an existing
quaternion, with optional normalization of the input matrix rows.

`Affine2` in `math.c` composes 2D transforms. `mul` postmultiplies, `preMul`
premultiplies, and `applyTo` changes the supplied point in place. Inverting
a singular matrix throws before changing any of its coefficients.

`math.c` exposes the libGDX 1.14.2 `Interpolation` presets and custom
`Pow`, `Exp`, `Elastic`, `Swing` and `Bounce` curves with their `In` and `Out`
variants. Import nested Java classes such as `com.badlogic.gdx.math.Interpolation.PowIn`
by name. Each curve accepts an alpha or a start, end and alpha. `Vector2` and
`Vector3` interpolate in place.

```ts
import { Interpolation, PowIn } from "./math.c";
import { Vector2 } from "./gdx.c";

const halfway = Interpolation.smooth.apply(10, 20, 0.5);
const point = new Vector2(0, 0).interpolate(new Vector2(8, 4), 0.5, new PowIn(2));
```

`CumulativeDistribution<T>` in `math.c` supports raw, normalized and uniform
frequencies. Call a generation method after changing weights. `value()` uses
`MathUtils.random`, and `value(p)` searches the stored frequencies. Numeric
arguments to `setInterval` select an index. For object keys the first matching
reference is updated. ZX cannot distinguish a boxed numeric key from an index
or separate string objects with identical text.

`WindowedMean` and `FloatCounter` in `math.c` track samples and streaming
statistics. `getWindowValues()` returns an independent array ordered from oldest
to newest. Windows report zero mean and deviation until full. A counter with a
window size of one or less uses the latest raw sample directly.
`FloatCounter.toString()` prints all seven numeric fields in libGDX order.

These operations were checked against the Apache-2.0 libGDX 1.14.2
`Vector2.java` and `Rectangle.java` sources. No Java implementation or external
math backend is bundled. Existing BSD-3-Clause Ziran math primitives remain the
algorithm owner; overloads, mutation and libGDX defaults stay in this adapter.

The SDK reads `java.bindings` at compile time. Import the listed fully
qualified class names in Java to use these same C exports. Each line maps a
class to a module source relative to this directory. Entries ending in `.d.ts`
provide interfaces such as `ApplicationListener` for type checking only.

`game.c` connects an application listener to the host frame and pointer events.
`getJavaHeap()` and `getNativeHeap()` both return the managed heap size in
bytes, following the headless backend’s single-heap convention. DOM pages
read `performance.memory.usedJSHeapSize` and report an error if the browser
does not expose it. Other hosts use the ZX collector’s estimate.
Its `Game` delegates to a `Screen`. `Host.frame` accepts logical dimensions
and an optional pair of physical back-buffer dimensions. `FitViewport`,
`FillViewport`, `StretchViewport`, `ScalingViewport`, `ScreenViewport` and
`ExtendViewport` update camera matrices and screen bounds. Pass `true` to
`update` to center the camera. `HdpiUtils` and `ScissorStack` issue scaled
viewport and clipping commands through the installed GL driver. An unbound
ZX batch uses the viewport's screen bounds directly.

`Texture` wraps an imported image and its dimensions, and
`SpriteBatch` uses the shared math module's affine transforms to produce ordered
ZX image elements. See `game.d.ts` for the API and the
[Petal Catch launcher](https://git.waozi.xyz/ziran/ziran/src/branch/master/examples/gdx/main.tsx)
for the frame loop and lifecycle.

For an installed GL driver, `new Texture(new GLOnlyTextureData(...))`
allocates uninitialized texture storage. `GLTexture` exposes binding, wrap,
filter and upload operations. This path handles unmanaged custom data.
It does not supply CPU pixels, a drawable ZX image or a managed reload queue.

An explicit `ApplicationType.HeadlessDesktop` application installs libGDX's
silent audio contract for its lifetime. Sounds return voice ID zero, music
has no playback clock, output lists are empty and recorder reads leave sample
arrays unchanged. Disposal restores the previous audio service unless the
application replaced it. This mode never opens an audio device.

`audio.c` provides `audio.newSound(source)` and `audio.newMusic(source)` through the
existing audio provider. A source is a `FileHandle`, a sound of the program or a loaded
sound. Voices take volume, pitch and pan at any time. Music tells its completion listener
once per frame of `createApplication`. `newAudioDevice` plays your own samples and waits
like the one of libGDX; `newAudioRecorder` reads the microphone. Both need an app that is
not a web page, as in libGDX. Music is decoded whole, so a file may have 16 MiB and about
11 minutes. Use `dispose()` to stop all voices of a resource. See `audio.d.ts` and the [SDK guide](https://git.waozi.xyz/ziran/ziran/src/branch/master/docs/libgdx.md)
for the supported subset and host requirements.


`gdx.c` also exports `Polygon`, `Polyline` and `GeometryUtils`. Shapes retain
the supplied vertex array. After editing its coordinates directly, call `dirty()`
to refresh the world vertices. On a polyline, call `calculateLength()` and
`calculateScaledLength()` to invalidate the two independently cached lengths.
`getBoundingRectangle()` returns the same mutable rectangle on successive calls.

`Bresenham2` includes both endpoints and reuses the internal array and its
points on the next call. Pass a pool and an output array to append a line
without clearing the output. `ConvexHull` returns a closed boundary or its
vertex indices. `EarClippingTriangulator` returns clockwise triples of vertex
indices. Copy results that must survive another call on the same instance.

`Intersector` in `geometry.c` handles 2D point tests, projections, distances,
line and segment crossings, and overlaps. Supply a `Vector2` for the computed
intersection or `null` to test for a crossing alone. A miss leaves the output
unchanged. `intersectSegmentCircle` takes the squared radius.

For 3D picking, pass a `Ray` and a `Vector3` output to the plane, sphere,
triangle or box query. A `null` output requests only the hit flag. For a
triangle buffer, pass packed XYZ triples or a vertex array, short indices and
a stride in floats. You can also supply a list of `Vector3` points. Each
query selects the nearest hit. `intersectLinePlane`
returns the line parameter, including hits beyond the segment endpoints.
`intersectSegmentPlane` and `intersectPlanes` require a writable output.
`splitTriangle` clips interleaved vertices against a plane and interpolates
all extra attributes. Reuse a `SplitTriangle` with the same stride and read
`numFront` and `numBack` before using the output buffers.

`intersectPolygons` can write the clipped area to a polygon. The `FloatArray`
overload checks containment and edge crossings. For the displacement needed
to separate convex shapes, supply a `MinimumTranslationVector` to
`overlapConvexPolygons` or `intersectSegmentCircle`.

Additional portable entries expose `Vector3` (`vector3.c`), `IntArray`,
`LongArray`, `FloatArray`, `ByteArray` and `ShortArray` (`arrays.c`), circle/ellipse/grid
geometry (`geometry.c`) and deterministic libGDX `MathUtils` (`math.c`).
Generated declarations list the supported operations. Array adapters preserve
backing storage, capacity, mutating state, primitive narrowing and ordering;
storage, slicing, sorting and overlap-safe moves use the shared portable core.

`geometry.c` also provides `Bezier`, `CatmullRomSpline` and `BSpline` through
`Path<T>`. Use two to four points for Bezier curves and degree three for
B-splines. The splines support open and continuous paths. `valueAt` and
`derivativeAt` update the supplied output vector. Reapply `set` after editing
B-spline control points to recompute the knots used for nearest-point queries.

`gl.c` exports numeric GL20, GL30, GL31 and GL32 tokens, including inheritance.
The matching profiling interceptors forward calls to a supplied GL driver,
count texture binds, program changes, draw calls and vertices, and check
for errors after forwarding. `getVertexCount()` returns a live counter.
`reset()` clears the statistics in place. These calls require a supplied
GL driver. They do not create a GPU context.

Install the driver through `Gdx.graphics.setGL20` or a higher version before
creating `new GLProfiler(Gdx.graphics)`. `enable()` selects the highest
version present at construction and updates `Gdx.gl` and the versioned aliases.
By default, GL errors go to `Gdx.app.error`. A caller can supply a listener or
select `GLErrorListener.THROWING_LISTENER`. With independent provider slots,
libGDX 1.14.2 restores the higher slots on `disable()` but leaves the GL20
interceptor installed when the selected driver was GL30 or higher.

The SDK's `tests/coverage/libgdx/RESEARCH.md` records source versions and reuse.
Token contracts and MathUtils approximation rules follow libGDX core 1.14.2,
Copyright 2011 the libGDX authors, Apache-2.0; see `LIBGDX-LICENSE`. Adapter
code is BSD-3-Clause except where this upstream attribution applies.

`collections.c` provides `Queue<T>`, `QueueIterator<T>` and `QueueIterable<T>`.
Enqueue or remove at either end, reserve capacity, or remove a logical index.
`LongQueue` shares those operations and supports exact integers through
±(2⁵³ − 1). Its searches use numeric equality and take no identity flag.
Arrays expose `ArrayIterator<T>` and `ArrayIterable<T>`. Each array, queue,
iterable or map view alternates between two cached iterators. Acquiring the
second invalidates the first until reuse. Set `Collections.allocateIterators`
to `true` for independent nested traversals, or construct a separate array or
queue iterator. Map entry iterators reuse one mutable entry with Java-style
`key=value` formatting. Array supplier and reflection constructors remain
outside this binding.

`SnapshotArray.begin()` returns the current backing array. Save the size at
that point, since an append can still use spare capacity. Edits to existing
elements detach the storage. Call `end()` before discarding the snapshot,
which can then be cleared and reused. `DelayedRemovalArray` defers removals
until the outermost `end()`. During iteration, `clear()` marks only the
current elements, additions remain visible and other edits throw.

`ObjectSet`, `IntSet` and `LongSet` share portable Set storage and support
bulk insertion, copying, removal and iterator projections. Use `hasNext()` on object cursors
and `hasNext` on primitive cursors. Java object cursors also have a mutable
`hasNext` field, called `hasNextValue` in TypeScript.

Maps and sets give their entries in the order of libGDX's hash tables, in every
language, also after growing, `shrink`, `clear(maximum)` and removals while walking.
Keys without a `hashCode` of their own, such as enums, and the keys of `IdentityMap`
have no fixed order in Java. They come in the order of insertion here.

`OrderedMap.orderedKeys()` and `OrderedSet.orderedItems()` expose their live
order. Reversing or sorting that array changes traversal and formatting.
Use `alter` or `alterIndex` to change a key while keeping its position.
Map entries expose the current value when `next()` runs.

`ArrayMap<K, V>` stores keys and values in two public arrays. `insert` and
`putAll` can create duplicate keys. `get` reads the last matching entry, while
`put` replaces the first. Use `entries()` for pairs. Import `ArrayMap.Keys`
and `ArrayMap.Values` in Java or `Keys` and `Values` in TypeScript to construct
independent cursors. `toArray()` leaves the cursor position unchanged. Java `keys()` and
`values()` provide reusable cursors alongside the backing fields. TypeScript
calls these methods `keyIterator()` and `valueIterator()`. The predicate
lookahead and cached cursor fields are `nextValue` and `cachedIterator` in TypeScript.

`DefaultPool<T>` obtains new objects from a supplier. `ReflectionPool<T>` uses
registered no-argument constructors. Both return the most recently freed object
first and reset poolable glyph layouts and runs even when the pool is full.
`fill` adds objects up to `max`. `clear` releases the free objects and preserves
`peak`. Register each exact class with `PoolManager` before using `obtain` or
`free`. Clearing the manager leaves its registrations in place.

`PooledLinkedList<T>` accepts a maximum number of reusable nodes. Call `iter()`
then `next()` to move forward, or `iterReverse()` then `previous()` to move
backward. `remove()` unlinks the last item visited. Like libGDX, `clear()`
stops when traversal returns null, including a null payload.

`SortedIntList` exposes mutable nodes in signed index order. Replacing a value
keeps its node and returns null. Clearing the list recycles nodes. Its single
cached cursor resets on each acquisition unless independent iteration is enabled.

`collections.c` exports `Bits` for Java and TypeScript. `length()` reports the
highest set index plus one, or zero when empty. `numBits()` reports allocated
capacity in multiples of 64. Clearing bits retains capacity. `new Bits(other)`
copies the contents and capacity so each instance can change independently.

`collections.c` adapts eight libGDX maps and the generic `Array`. Core portable
maps and arrays own storage, copying, iteration and sorting. The adapter owns
libGDX equality, primitive conversion, iterator invalidation and return values.
`LongMap` and `ObjectLongMap` preserve keys and values through ±(2⁵³ − 1).
Long keys and values project into `LongArray`. An increment outside that exact
range raises an error before the value changes.
Generic and primitive arrays use the shared `MathUtils.random` stream for
`random()` and `shuffle()`. Shuffling preserves the backing array and unused
capacity. Empty arrays return the element type's default value without drawing.
`Sort` accepts an array, a comparator and an optional half-open range.
`Select` and the generic array's `selectRanked` methods use one-based ranks.
The minimum and maximum scans preserve order. Interior ranks and `QuickSelect`
partition the active prefix in place, leaving unused storage untouched.

`arrays.c` also supplies `BooleanArray` and UTF-16 `CharArray`, including text
ranges, appending, searching and backing-storage ownership. `LongArray` supports
exact integers through ±(2⁵³ − 1), matching the Java frontend. Array operations
reject an inexact result instead of storing a rounded number. `CharArray` supports
case-insensitive search, joins from arrays and iterators, radix character
counts and integer appends with a minimum width. For `append`, `appendln` and `insert`, integers
from 0 to 65535 denote UTF-16 units. Other numbers are formatted as text.
Fractional values exactly representable in binary32 use Java float formatting.
Other fractions use ZX decimal formatting, which may differ from Java for
exponents. Numeric arguments lose the Java overload
identity, so padded −2147483648 uses `Integer.MIN_VALUE` semantics.

`color.c` provides mutable float RGBA colors, copying, interpolation, arithmetic,
hex strings and packed pixel conversion through shared math and IEEE-754 bytes.
`Color.toFloatBits` treats whole channels from 0 to 255 as bytes when at
least one exceeds 1. All-zero and one combinations use normalized channels.
`NumberUtils.doubleToLongBits` rejects bit patterns that cannot be represented
exactly as ZX numbers. Pass only exact signed integer values to `longBitsToDouble`.
HSV conversion remains unsupported. `contracts.c` exposes public tokens, enum
identity/lookup, key names, alignment flags and version comparison. `HttpStatus` stores
a signed status code without sending a request. `Format` converts pixmap formats
to and from Gdx2D codes. Both `Intensity` and `Alpha` decode as `Alpha` after a
round trip. `Format` and `Gdx2DPixmap` expose GL layout and element types.
Texture filters and wraps, cubemap face indices and GL targets, shape primitives and
atlas image extensions can be queried without a GL context. Each cubemap face
owns mutable `direction` and `up` vectors. `getDirection(out)` and `getUp(out)`
copy into the supplied `Vector3` and return it. `Justify`
classifies lines and matches code points. `OutputType` quotes names and values
in JSON, JavaScript and minimal syntax. At the object boundary, characters and
integer-valued doubles have no separate Java boxing information. Numeric GL
constants continue to be provided separately by `gl.c`.

`ClassReflection` supports the enum classes exported by `contracts.c` and
its typed map objects and layers, plus model records, font glyphs, socket hints
and Scene2D styles in `records.c`. Math values, cameras and colors also
retain their class identity. Collections, maps, tile sets and cells support
reflection and typed aliases. Ordered maps and sets retain their base type,
as do snapshot and delayed-removal arrays and tiled maps. `PooledLinkedList`
requires a capacity and cannot be constructed through `newInstance`.
For the classes listed in `member_metadata.h`, `ClassReflection` also exposes
member signatures, modifiers, implemented interfaces and runtime annotation
types. Generate descriptors with `tests/coverage/libgdx/MemberMetadata.java`
on the pinned core JAR. Field access and calls require a corresponding ZX
property or callable. Annotation property values are unavailable. Classes
without descriptors raise a reflection error for member queries.

The classes of a Java program need no descriptors: their fields, methods and
constructors can be listed, read, set and called, with the checks and the
messages of libGDX. Pools, actions, event listeners and particle controllers
find these classes as well. Exceptions of a called method arrive unwrapped.

An interpolation supports membership checks
against its own class and each ancestor, including `BounceOut` for both
`Bounce` and `BounceIn`. The API accepts Java class literals or their ZX
exports for identity, assignability, simple names, member and static checks,
enum constant copies and public no-argument construction. An unregistered
class or unavailable no-argument constructor raises a reflection error.

`contracts.c` also provides map properties, layers, geometric objects, cells,
static tiles, tile sets and image layers. `TiledMapTileMapObject` copies and
flips its tile's texture region at construction. Changing a flag or replacing
the tile leaves that copy intact. `TiledMapImageLayer` stores the initial
texture's transparency support separately from its current region.
`getByType` accepts a Java class literal or the
corresponding constructor in TypeScript. An output array is cleared and reused.
When tile sets overlap, name lookup starts at the first set and tile lookup
starts at the last. `TiledMap.dispose()` visits the current owned resource
array in order on each call. The base map keeps its layers and properties.
These APIs operate on map data in memory. They do not load TMX or draw tiles.

`Base` exposes the LZMA state transitions and length-to-position mapping.
This API operates on individual integer states and does not process streams.

`ParticleChannels` exposes shared descriptors with mutable `id` and `count`
fields. `newGlobalId()` reserves a global ID. Each new instance starts its own
`newId()` sequence at the next global ID available at construction. Descriptor
array suppliers and component class tokens are still unsupported.

`contracts.c` exposes the 3D particle values separately from the nested 2D
emitter values in `records.c`. Configure offsets and dimensions before calling
`start()` to sample the low and high ranges. `spawn(out, percent)` applies the
curves and active offsets to the supplied vector. `spawnAux` skips the offsets.
Point, line, rectangle, cylinder and ellipse shapes use the shared
`MathUtils.random` stream. `Triangle.pick` samples from three supplied vertices.
`GradientColorValue.getColor` accepts an output array and an offset. Its
single-argument overload returns a shared three-component scratch array.

`records.c` supplies headless model data, glyph fields, network configuration
records, style copying, vertex attribute metadata and loader parameters.
`VertexAttributes` copies the list of attributes and sets each supplied
attribute’s byte offset. `vertexSize` is the byte stride. `getOffset` returns
the first matching offset in four-byte units. The read-only iterator reuses
two cursors unless `Collections.allocateIterators` is enabled.

Set glyphs on a `BitmapFontData` to measure text without a texture. `getGlyphs`
appends glyphs and horizontal advances to a `GlyphRun`. It applies kerning,
handles escaped brackets in markup and uses the configured missing glyph.
Use `getWrapIndex` with the populated glyph array to locate a line break.
`GlyphRun.reset()` keeps its position and width. `GlyphLayout.reset()` clears
all runs, colors and layout dimensions. Pass the data and existing texture
regions to `BitmapFont` to bind glyph coordinates to each page. Its cache
accepts text or a populated `GlyphLayout`, keeps vertex arrays per texture,
and submits quads to the supplied `Batch`. Colors use the same packed float
conversion as `Color`. The caller retains ownership of the textures unless
`setOwnsTexture(true)` is used. `GlyphLayout.setText` handles line breaks,
wrapping, justification, truncation and inline colors. `Colors.getColors()`
returns the live map used for named tags. Clearing the cache resets layouts
it created from text, leaving caller-supplied layouts intact.

Texture, model, atlas and tiled map settings can be edited before loading.
`TextureAtlas` accepts existing textures through `addRegion` or populated
`TextureAtlasData` pages. It creates sprites and nine-patches using the same
region, quad and patch operations as the standalone classes. Trimmed sprites
retain their original image coordinates through resizing and flipping.
`findRegion` returns the stored region. `findRegions` makes copies that retain
the named integer arrays returned by `findValue`. Pack file parsing and image
loading are outside this in-memory path.
`BufferFormat` describes the requested framebuffer. These records allocate no
GPU resources. Font file loading, rasterization, Scene2D widget drawing,
model rendering and live sockets require their respective host capabilities.
The SDK reference suite compares observable field mutation and deep-copy versus
shared-reference ownership against libGDX, rather than crediting export presence.

Use `Vector<T>` with a concrete vector type for dimension-safe arithmetic.
`Layout` accepts widgets and widget groups. `Drawable` exposes layout metrics
and padding. `setPadding(top, left, bottom, right)` also accepts one uniform
value or another drawable whose padding is copied. These metric operations
work without a renderer.

Material attributes register type bits on first use of each class. Reading an
alias string leaves the registry unchanged. Use `Attribute.getAttributeType`
and `Attribute.getAttributeAlias` to look up registered color, float, integer,
blending, depth, light, texture and cubemap attributes. Color copies own their
channels. Light lists copy the array and share the lights. Texture copies own
their sampler settings and share the texture. Descriptor hashes and ordering
for bound textures require a GL target and object handle.

`Attributes` stores one entry per registered type, supports mask queries and
iterates in type order. `Material.copy()` copies its attributes and keeps the
material ID. `Environment` groups lights by kind and removes a group when its
last light is removed.

Use `DefaultShader.Inputs` to read shared `Uniform` descriptors. A uniform
can require separate material and environment masks and a combined mask.
`validate` checks all three against the renderable. Missing attribute sets
contribute no bits. These checks run before any shader is compiled.

`new Mesh(true, vertices, indices, attributes)` keeps its data in buffer objects of the
installed driver, with a vertex array object when `Gdx.gl30` is set. Call `render` with
a shader, and `enableInstancedRendering` to draw many copies. `ziran/gdx/buffers` has
`BufferUtils` and the direct buffers that a driver receives.
`FileHandle.map()` and `map(MapMode.READ_ONLY)` return read-only snapshots.
Slices, duplicates and typed views share the same protection. `MapMode.PRIVATE`
allows local writes to a snapshot of an existing file. Shared writable mappings
are unavailable.

`ziran/gdx/rendering` draws 3D models. Make a `Model` with `ModelBuilder`, place it with
`ModelInstance`, and pass it to `ModelBatch.render` between `begin(camera)` and `end()`.
`DefaultShader` reads colors, textures, fog and lights from the material and the
`Environment`, and `DepthShader` writes depth. Use `ModelCache` to join parts that do not
move, and `ShapeCache` for lines and simple shapes. To write a shader or a provider of
your own, create a `BaseShader` or `BaseShaderProvider` and assign its `init`,
`canRender`, `compareTo` or `createShader`; C classes cannot be extended.

`ziran/gdx/pixmaps` holds images in memory. Draw on a `Pixmap`, load one from a PNG, JPEG
or BMP file, and store it with `PixmapIO`. `new Texture(pixmap)` and
`new Texture(Gdx.files.internal("hero.png"))` send an image to the graphics driver, with
mipmaps if you ask for them. `ETC1TextureData` and `KTXTextureData` load compressed
images. `ziran/gdx/textures` has `Cubemap`, `TextureArray` and `Texture3D`.
`Texture.invalidateAllTextures(Gdx.app)` loads every managed texture again after the
driver lost them. TGA, GIF and PSD files do not load.

`ziran/gdx/framebuffers` draws to textures instead of the screen. Call `begin` on a
`FrameBuffer`, draw, call `end`, and use `getColorBufferTexture()` like any other image.
`FrameBufferBuilder` adds more textures, depth, stencil and multisample buffers.
`FrameBuffer.invalidateAllFrameBuffers(app)` builds each buffer again once; in Java this
call never returns for the running app. `ScreenUtils` clears the screen or reads it back.
`ziran/gdx/pixmap_packer` puts many small images on a few large pages with `PixmapPacker`,
makes a `TextureAtlas` of them, and stores that with `PixmapPackerIO`.

`new TextureAtlas(Gdx.files.internal("game.atlas"))` loads a packed atlas,
`new BitmapFont(Gdx.files.internal("title.fnt"))` a font, and
`effect.load(file, atlasOrFolder)` a particle effect. `new BitmapFont()` is the small font
that comes with libGDX. `DistanceFieldFont` stays sharp at any size. Import
`ziran/gdx/game` in programs that load images this way.

`ziran/gdx/assets` loads and counts shared assets with `AssetManager`: `load` a
file with its class, call `update()` each frame or `finishLoading()`, then `get`
it and `unload` it. Loaders cover textures, cubemaps, pixmaps, fonts, atlases,
2D particles, polygon regions, shaders, sounds, music, translations and 3D models
(`.g3dj`, `.g3db` and `.obj` with its `.mtl`), and `setLoader` adds your own.
`new G3dModelLoader(new JsonReader()).loadModel(file)` and `new ObjLoader()` read a
model without a manager. Work that libGDX moves to another thread runs in the
`update()` call here. An asset loads from a file, so import `ziran/gdx/files`.

`ziran/gdx/i18n` reads translations: `I18NBundle.createBundle(file, locale)`
picks the closest `name_de_AT.properties` file, and `format` fills the numbers,
percentages and choices of a message. Dates and times are not formatted.

`ziran/gdx/decals` draws flat images in 3D scenes. Add them to a `DecalBatch` with a
`CameraGroupStrategy` and call `flush`. Opaque images are grouped by texture, so their
order can differ from Java. `DirectionalShadowLight` draws what a light sees, and
`RepeatablePolygonSprite` fills a polygon with copies of an image.

For a client-side `Mesh`, choose `VertexDataType.VertexArray` and pass the
vertex and index capacities and a `VertexAttributes` layout. Whole-mesh
bounds include every vertex. Ranged bounds follow the index order when
indices exist. Position and UV transforms preserve other interleaved data.
Drawing sends these arrays to the driver on each call. Call `dispose()` when finished.

`MeshBuilder` in `records.c` stages interleaved vertices and indices for
lines, triangles and rectangles. Call `begin` with a usage mask or vertex
layout, then read the staging arrays with `getVertices` and `getIndices`.
Starting a new part finalizes the previous part's bounds and index range.
Use `MeshPartBuilder` or the static shape builders for patches, boxes,
spheres, circles, ellipses, cylinders, cones, arrows and capsules. For 11-number ellipse calls, a fractional
inner width selects a ring and a fractional center Y selects an arc. Use a vector
center and normal when both numbers are integral. For `ShapeRenderer.ellipse`,
a fractional fifth argument rotates the ellipse with automatic tessellation.
Supply a segment count as the sixth argument for whole-degree rotations.
`addMesh` accepts a mesh, an indexed slice or a matching `MeshPart`. It copies
vertices in order of first use. `end(mesh)` checks the destination layout and
capacity before writing the staged data and assigning the mesh to each part.
Call `MeshPart.update()` to recalculate bounds after changing the mesh.
Without an argument, `end()` makes a static mesh of the size that it needs.

Use `VertexInfo` to interpolate position, normal, color and texture coordinates
that are present on both vertices. `MeshPart`, `NodePart` and `Renderable`
store geometry ranges, bounds and draw inputs. Renderable copies preserve
material and environment references and copy transform and mesh metadata.
`Animation`, `NodeAnimation` and `NodeKeyframe` describe model animation tracks.
`Node` manages parent links and updates local, global and bone transforms.
`Model` owns root nodes, animations, materials and managed disposables. Model
lookups search nodes recursively by default and ignore case by default for
materials and animations.
`ModelInstance` copies selected roots and their materials, redirects animation
tracks to the copied nodes and shares keyframes by default. Instance animation
lookups are case sensitive by default. `getRenderable` combines instance and
node transforms for unskinned parts.

`InputAdapter` leaves events unhandled by default. `InputMultiplexer` visits
its processors in order and stops at the first one that handles the event.
`InputEventQueue` coalesces pending mouse moves and per-pointer drags. Its
`drain` method sends the remaining events with their original timestamps.

`HttpRequest` and `HttpRequestBuilder` hold request metadata and body references.
They perform no network I/O. The standalone environment has no `Gdx.app`, so
disabling redirects triggers the same missing-application error as upstream.

`Base64Coder` accepts byte arrays and UTF-8 strings. A `CharMap` selects the
last two characters in the encoding alphabet. `JsonString` accumulates text
in memory and `JsonWriter` sends text to a caller-provided writer. Neither
exposes `setQuoteLongValues`, which requires Java numeric type information.

`NativeInputConfiguration` stores the keyboard type, text wrapper, input
validator, completion options and close callback. Its fluent setters retain
the supplied objects. `validate()` checks the combination before use. Opening
a keyboard is a host operation and is outside this record.

`XmlReader.Element` (exported as `Element` in `records.c`) edits in-memory
XML trees. `getAttributes` and `getChildren` expose live collections after
first use. Typed getters try an attribute before the first matching child.
The recursive searches visit children in depth-first order. `toString` uses
libGDX indentation and emits text verbatim, without XML escaping.

`JsonValue` in `records.c` builds and edits JSON trees. Use `ValueType` from
`contracts.c` for the node kind and `OutputType` for serialization. `get` and
`remove` return null for a missing key. `require` throws. The copy constructor
copies descendants, while `set` copies just the scalar state. Numeric arguments
that are exact safe integers use the long overload. Other numbers use double.
Use `setType(ValueType.doubleValue)` to retain a whole number as a double.
Long conversions are limited to the exact portable integer range.
`prettyPrint` accepts an output type and column limit or a `PrettyPrintSettings`
object. Numeric arrays stay on one line unless `wrapNumericArrays` is enabled.
`toString()` includes the node name and uses minimal syntax for containers.

`ParticleEmitter` in `records.c` exposes the editor settings for 2D particle
systems. Edit ranges, interpolate tint and scale along a timeline, copy emitter
settings or match another emitter’s size and motion. `getColor` reuses a shared
result array. Copy its components to retain a sample. Particle simulation,
sprite drawing and descriptor file I/O are outside this entry.

`CharArray` can read, count, append and reverse Unicode code points. Use
`drainChars` to copy a range into a caller-owned array and remove only the
units that fit. Text replacement skips the new text. Indices and widths
are UTF-16 code units. `offsetByCodePoints` walks either direction, counting
an unpaired surrogate as one unit. Fixed-width fields truncate on the padded
side. `appendln` uses the same numeric character convention as `append`.
Java `appendSeparator(char, char)` appends the second character when the array
is empty. TypeScript uses `appendSeparatorOrDefault` for this overload and
`appendSeparator` for the numeric loop index.

`UBJsonWriter` preserves the Java byte, short and char tags for scalars and
arrays. TypeScript callers select these via `valueByte`, `valueShort`,
`valueChar` or the corresponding `set` methods. Other numeric arguments
use the smallest of int, long, float and double that keeps the value.

### Binary heaps

`BinaryHeap` in `arrays.c` maintains either a minimum or maximum heap of
`BinaryHeap.Node` values. Use `setValue` to restore heap order after a
priority change. The TypeScript entry exports the node constructor as `Node`.

### Spatial queries

`QuadTreeFloat` in `contracts.c` stores value and coordinate triples in each
leaf. Call `setBounds` before adding points. Rectangle queries append triples
to a `FloatArray`. Circular queries also append the squared distance.
`nearest` clears its output and returns whether it found a point. `reset`
returns the children to the shared pool and preserves the root bounds.

### 3D decals

`Decal` in `contracts.c` stores a live 24-float quad. Position, size, scale,
rotation, facing and the transformation offset affect its four corners.
Changing tint or the texture region updates the packed colors or UVs without
rebuilding cached positions. `DecalMaterial` tracks texture identity and blend
factors. The GL recorder tests also check texture binding and blend commands.
Device rendering and decal batches remain unverified.

### Sprites

`TextureRegion` supports pixel rectangles, subregions, flipped spans, scrolling
and row-major tile splitting. Numeric rectangles take integer pixels. The
float-only UV overloads need distinct dispatch and remain unsupported.
`Sprite` in `contracts.c` builds a quad from a texture or region, or without a
texture, and supports copying,
position, origin, scale, rotation, packed color and bounds. `getVertices()`
returns the live array of four corners. Each holds x, y, ABGR color, u and v.
The coordinate operations can use texture dimensions without drawing.
`PolygonRegion` retains the points and triangle indices and computes texture
coordinates when constructed. `PolygonSprite` caches transformed vertices,
updates packed color and recomputes bounds from the polygon's actual points.
`Sprite.draw` submits quad vertices to a supplied batch and restores the alpha
after a modulated draw. Polygon sprite drawing remains outside this entry.

`NinePatch` accepts textures, regions, nine region slots or another patch.
It retains the source texture, captures UVs and computes edge sizes and
padding independently of the stretched middle. Drawing submits tinted,
optionally transformed quads to the supplied batch. The caller owns rendering.

`ShaderProgram` takes vertex and fragment source strings. Install a GL20
implementation on `Gdx.gl20` before constructing a program. The driver
compiles and links the stages and supplies symbol names, sizes, types and
locations. Programs retain the log, cache lookups, forward uniform and
attribute values and support invalidation by application. The file and
NIO buffer overloads are outside this entry.

### Scene2D

`NinePatchDrawable`, `SpriteDrawable` and `TextureRegionDrawable` wrap a
source object and capture its layout dimensions. `Image.draw` applies
actor tint and parent alpha, then submits the region or vertices to the
supplied batch. Rotated or scaled images use `TransformDrawable` dispatch.

`scene.c` provides headless `Actor` and `Group` trees, `Event`, `InputEvent`
and the input `Type` enum. Coordinate conversions mutate the supplied vector.
Hit testing visits visible children from front to back in their own coordinates.
Groups use `SnapshotArray` from `collections.c`, colors use `color.c` and
`Touchable` comes from `contracts.c`. `Actor.fire` captures an event from the
root, delivers it to the actor and bubbles it back along the original path.
`InputListener`, `ClickListener` and `DragListener` use local coordinates for
pointer dispatch. Disable touch focus on manually supplied press events when
there is no Stage. The entry provides no window focus or Stage rendering.

Actors advance numeric, move, size, scale, rotation, color, visibility,
touchability and removal actions through `act(delta)`. A group advances its
own actions before visiting a snapshot of its children. Absolute transforms
sample their starting state on the first tick. Relative transforms apply the
change since the previous tick so intervening edits are preserved.

Parallel actions tick their children together. Sequences advance one child
per call. Delay actions pass the excess time from the first tick crossing the
delay to their child. `AfterAction` tracks the actions already attached to
its target, while `TimeScaleAction` scales its child's delta.

`Actions` creates reusable actions. Once a factory action is detached, the
pool can issue the same object to another caller. Directly constructed actions
stay with their caller and can be restarted after removal.

`Cell` stores size, spacing, padding, alignment and expansion constraints.
A numeric constraint uses `Fixed.valueOf`, which shares integral values from
−10 through 100. A percentage bound to an actor reads its current size each
time the constraint is evaluated. `Cell.defaults()` supplies the initial
constraints for new and reset cells.

`Table` lays out actors, empty cells and stacks. Table, column and row defaults
combine in that order. Spacing collapses at shared edges. Uniform sizing,
column spans, expansion and alignment determine the final actor bounds.
Background drawables supply padding unless the table sets its own padding. Clipping affects hit testing. Skin-based labels and drawing are outside
this layout implementation.

`ScrollPane` accepts an actor with an optional `ScrollPaneStyle`. It measures the
scrollable area, updates child culling, scrolls to regions and processes wheel,
single-pointer pan, scrollbar and fling input. `act(delta)` advances visual
scrolling, fades and overscroll recovery. Skin loading, multi-touch, stage
focus management and rendering are outside this implementation.

`Stack` measures its children and lays them out at the full stack size.
`ProgressBar` applies range limits and step rounding, fires cancellable changes,
and advances the displayed value through `act(delta)`. Supply an explicit
`ProgressBarStyle`. These controls support headless layout and state changes.

`Image` sizes and aligns an explicit drawable with `Scaling`. `SplitPane`
places two children, clamps the divider to their minimum sizes, and handles
hover and pointer drags. Both widgets support headless layout. Drawing and
skin lookups are outside this entry.

`UIUtils` reports the executing host platform. On macOS, Ctrl queries and
selection shortcuts use the Command key. Web hosts report all five OS flags as false.

`Selection<T>` exposes its live ordered set and sends cancellable changes to
an actor. The headless probes use toggle mode for `choose`, which works
without a keyboard. Non-toggle choice needs a host with key state queries.

`Widget` and `WidgetGroup` track layout changes until `validate()` runs.
Resizing a widget invalidates it. Changing a group's children invalidates its
layout and its layout-aware parents. `setFillParent(true)` adopts the parent's
size during validation. `pack()` uses the preferred dimensions.

`Container` owns one child. Replace or detach it with `setActor`. Padding,
size constraints, fill and alignment determine its bounds. Rounding floors
the position and rounds the dimensions up. A background can supply padding
and minimum preferred dimensions. Clipping limits hit tests to the container,
and a child group receives its culling rectangle in local coordinates.

`HorizontalGroup` lays out children from left to right and `VerticalGroup`
from top to bottom. `reverse()` changes the child order. `wrap()` uses the
available width or height to break lines. Read `getRows()` or `getColumns()`
after validation. Each line has its own alignment within the group. Call
`invalidate()` after changing spacing or padding on a measured group.
