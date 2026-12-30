# Changelog

## Unreleased

- Add `ArraySupplier`, `Predicate`, `AtomicQueue`, `FlushablePool`, `IdentityMap`, `IdentitySet` and `Pools`. Pass capacities, suppliers and classes to the containers that take them, and subclass `Pool` and `Scaling`.
- Triangulate points with `DelaunayTriangulator`, test orientation exactly with `ShewchukExactPredicates`, search 3D space with `Octree`, step through `Animation` frames, and use `Logger`, `TimeUtils`, `PerformanceCounters` and `ScreenUtils.clear`.
- Read, write, list, copy and delete files with `FileHandle` and `Files` from `ziran/gdx/files`, which sets `Gdx.files`. Read JSON from text, streams or files with `JsonReader`, stream it with `JsonSkimmer`, and capture parts of it with `JsonMatcher` patterns; write a `JsonValue` to a writer. Read and write XML with `XmlReader` and `XmlWriter`. Store settings with `Preferences`, pick files with the `FileHandleResolver` classes, copy streams with `StreamUtils`, read and write UBJSON with `UBJsonReader` and `UBJsonWriter`, compact binary data with `DataInput` and `DataOutput`, and property files with `PropertiesUtils`, pack and unpack `.lzma` data with `Lzma` from `ziran/gdx/compression` and code single bits with `ziran/gdx/rangecoder`, and switch a `Game` between `ScreenAdapter` screens.
- Load, share and unload assets with `AssetManager` and its loaders from `ziran/gdx/assets`, with your own `AssetLoader` classes, dependencies and progress, read 3D models with `G3dModelLoader` and `ObjLoader`, and translate messages with `I18NBundle` from `ziran/gdx/i18n`. Simulate and draw 2D particles with `ParticleEmitter`, `ParticleEffect` and `ParticleEffectPool`, read and write their effect files, and play effects on a stage with `ParticleEffectActor`.
- Compile and link shader sources through GL20, inspect uniforms and attributes, update shader parameters and validate default shader uniform masks.
- Extend `ClassReflection` to viewport, shader attribute, light, input, HTTP, asset parameter, particle value, math, color, camera, array, collection, enum, tiled map, model, socket, glyph and Scene2D styles, actions, actors, widgets, events and pointer listeners.
- Support camera picking, viewport scaling and gutters, logical and physical display sizes, and nested GL clipping. Subdivide point data and search by rectangle, radius or nearest neighbor with `QuadTreeFloat`.
- Convert packed ABGR colors and float bits with `NumberUtils`, transform sprites and decals, split and scroll texture regions, and submit atlas sprites, nine-patches and Scene2D images to a batch. Measure bitmap font glyph advances with kerning, scale line metrics and draw cached glyph runs from texture pages.
- Draw on images in memory with `Pixmap` and `Gdx2DPixmap`, load PNG, JPEG, BMP, CIM, ETC1 and KTX files and write PNG, CIM and ETC1 with `ziran/gdx/pixmaps`. Make a `Texture` from a file, a `Pixmap` or a size, and load `Cubemap`, `TextureArray` and `Texture3D` from `ziran/gdx/textures`; managed textures load again after a lost context. `Gdx2DPixmap` moved there from `ziran/gdx/contracts`. Allocate GL-only textures, change filters and wrapping, bind texture units, reload custom data and dispose handles. Install `GLProfiler` on GL20 through GL32 drivers, track calls and vertices, and log or throw GL errors. Draw to textures with `FrameBuffer` and read the screen with `ScreenUtils`, both in `ziran/gdx/framebuffers` (`ScreenUtils` was in `ziran/gdx/records`), and join images to an atlas with `PixmapPacker` from `ziran/gdx/pixmap_packer`. Load `BitmapFont`, `TextureAtlas` and `ParticleEffect` from files, use the built-in font with `new BitmapFont()`, keep text sharp with `DistanceFieldFont`, fill polygons with `RepeatablePolygonSprite`, draw flat images in 3D with `DecalBatch` from `ziran/gdx/decals`, and shadows with `DirectionalShadowLight`.
- Add packed vertex layouts, 3D vertex interpolation, vertex, index and instance buffers, direct buffers and `BufferUtils` from `ziran/gdx/buffers`, meshes that draw through GL20 or GL30, client-side vertex arrays with indexed bounds and transforms, mesh assembly from indexed slices, 3D shape builders, mesh part bounds, renderable inputs, model hierarchies, bone transforms, model instances and animation keyframes. Draw 3D models with `ModelBatch`, `DefaultShader`, `DepthShader`, `ModelBuilder`, `ModelCache` and `ShapeCache` from `ziran/gdx/rendering`; `DefaultTextureBinder` moved there from `ziran/gdx/contracts`.
- Support typed Vector, Layout and Drawable calls, including padding and minimum-size setters.
- Draw Scene2D stages with transformed and culled groups and clipped containers. Add stage updates, hover events, pointer capture, keyboard and scroll focus, actor transforms, group ordering, hit testing, focus events, event propagation, click and drag listeners, timed, runnable, repeating, countdown, listener and layout actions, sequences, action pools, scroll panes, table layout, bitmap-font labels, text field rendering, password masking, keyboard editing, focus traversal, selection, filters, clipboard and undo history, selectable lists and drop-downs with keyboard and pointer input, expandable trees with icons and range selection, movable and resizable windows, modal dialogs, delayed and text tooltips, text areas, drag and drop, edge scrolling, tap, pan, fling, pinch and long press gestures, custom actions, change and focus listeners, shared action pools, cell constraints, containers, wrapping groups, stacks, typed skin resources, scaled sprites, tiled backgrounds, tinted drawable copies and widget styles, touchpads, buttons with images and text, checkboxes and button groups, progress bars, draggable sliders with snapping, image layout, draggable split panes, keyboard range selections and UIUtils modifier and mouse button queries.
- Draw textures, regions and polygons through GL20 with `SpriteBatch`, `CpuSpriteBatch`, `PolygonSpriteBatch` and `SpriteCache` from `ziran/gdx/batches`, and create stages that own their batch. Java imports of `SpriteBatch` now use this class instead of the image batch in `ziran/gdx/game`.
- Draw points, lines, curves, polygons, arcs, ellipses, boxes and cones with `ShapeRenderer` and `ImmediateModeRenderer20`, and Scene2D debug outlines with `setDebug`.
- Set `Gdx.app` in `createApplication` with posted runnables, lifecycle listeners, logging and exit, so stages and text fields work in running apps. Cancel presses on children once a `ScrollPane` starts scrolling. Add `Timer` tasks between frames, input multiplexing, timed event queues, HTTP request builders, Base64 coding and JSON writers.
- Add native input settings and validation, 3D particle channel IDs and layouts, curves and seeded spawn shapes, asset settings, atlas metadata, repeating tiled image layers, flipped tile objects, 3D materials, texture descriptors, environment lights, ambient cubemaps and spherical harmonics.
- Add cubemap orientations, pixmap formats, graphics metadata, HTTP status codes, Justify, JSON tree editing and pretty printing, and XML element editing.
- Add binary heaps, object and primitive sets, ordered maps and sets, ArrayMap, long collections and Java array formatting. Encode forms with `HttpParametersUtils`, and set form content and basic authentication with `HttpRequestBuilder`. Create `Entries`, `Keys`, `Values` and `Entry` of a map on their own, as in `new ObjectMap.Entries(map)`. Play, blend, queue and loop model animations with `AnimationController`, and move cameras with `CameraInputController` and `FirstPersonCameraController`, from `ziran/gdx/controllers`. Hold 3D particles in `ParallelArray` channels and sort them by distance with `ParticleSorter`, from `ziran/gdx/particles3d`. Emit, move, color and draw them with `ParticleController`, `RegularEmitter` and the influencers and renderers of libGDX, and group controllers in `ParticleEffect` and `ParticleSystem`.
- Add Vector4 arithmetic, quaternion rotations, vector and rectangle parsing, shape and counter formatting and seeded random directions. Preserve one-argument `RandomXS128` seeds in typed clients.
- Add affine, Matrix3 and Matrix4 transforms, camera views, inverses and strided vector operations.
- Add Bezier curves, cubic B-splines, Catmull-Rom splines, grid lines, convex hulls, ear clipping, polygons, polylines, 2D polygon clipping and separation, 3D ray picking, triangle splitting, plane and volume tests, triangle geometry, orthographic and perspective cameras, frustum tests, oriented boxes, spheres, planes, segments and rays.
- Preserve full grid coordinates and match rectangle bounds, float fields, shared temporaries, equality and hashes.
- Speed up `CharArray` text conversion and support object insertion, Unicode traversal, editing, draining, joins, case-insensitive search and integer padding. Read and write one as a stream with `reader`, `writer`, `readFrom` and `appendTo`.
- Add supplier and reflection pools, class-based pool management, pooled linked lists, sorted integer lists, range sorting and ranked array selection.
- Add array and queue iterators, SnapshotArray, DelayedRemovalArray and map entry formatting.
- Add double-ended queues and LongQueue with indexed removal.
- Support vector constants, static geometry, float field writes, equality, hashing and Java Vector2 array stores.
- Add `Bits` for mutable bit sets, searches, set operations and copying.
- Support weighted sampling with raw, uniform and normalized cumulative distributions, rolling sample statistics and explicitly typed Java `Array<T>` variables.
- Add interpolation curves, custom easing parameters and vector interpolation.
- Restore the TypeScript types of every entry: constructors, overloads and
  optional parameters. Java imports of the audio and listener types work again.
- Publish ambient TypeScript declarations for the exported constants in GDX
  modules. Describe the sound and music factories and their distinct playback
  controls in the portable C99 entry.
- Add object and primitive maps, UTF-16 text operations, array sampling and shuffling.
- Add mutable colors and packed pixel conversion, enum/key/alignment/version contracts, headless model/style records and vertex attribute metadata.
- Extend functional reference probes for mutation, copies, aliasing, errors, UTF-16 code units and iterator state; preserve the pinned API inventory.
- Add portable `Vector3`, four primitive array classes, circles, ellipses,
  integral grid points and deterministic `MathUtils` operations. Reuse shared
  math, IEEE-754 byte conversion and the portable array storage/search/sort core.
- Expose the numeric GL20/30/31/32 token contracts, including inherited tokens.
  This entry implements enum values, with graphics entry points still unsupported.
- Check Java and TypeScript against pinned libGDX core 1.14.2 on ZX, native,
  portable C and Chromium; add six-frontend examples for each new entry.
- Extend portable vectors with length limiting, clamping, angle queries and setters, pivot rotation, tolerance comparisons, direction predicates and
  componentwise multiply-add. Extend rectangles with output-vector getters,
  aspect ratio, point/rectangle merging and inside/outside fitting.
- Use `ziran/gdx` for the module repository and package name.
- Bind the Java interfaces `ApplicationListener`, `Screen`, `Sound` and `Music`.
- Add application and screen callbacks, graphics and pointer services, a fit
  viewport, texture and sprite drawing, and optional sound and music controls.
- Declare BSD-3-Clause in the package manifest and include the license in the package.
- Add portable `Vector2` and `Rectangle` bindings with shared vector arithmetic,
  mutable coordinates, chaining, overlap and containment operations.
