# Changelog

## Unreleased

- Add portable `Vector3`, four primitive array classes, circles, ellipses,
  integral grid points and deterministic `MathUtils` operations. Reuse shared
  math, IEEE-754 byte conversion and the portable array storage/search/sort core.
- Expose the numeric GL20/30/31/32 token contracts, including inherited tokens.
  This entry implements enum values, with graphics entry points still unsupported.
- Check Java and TypeScript against pinned libGDX core 1.14.2 on ZX, native,
  portable C and Chromium; add six-frontend examples for each new entry.

- Extend portable vectors with length limiting, clamping, angle queries and
  setters, pivot rotation, tolerance comparisons, direction predicates and
  componentwise multiply-add. Extend rectangles with output-vector getters,
  aspect ratio, point/rectangle merging and inside/outside fitting.

- Use `ziran/gdx` for the module repository and package name.

- Bind the Java interfaces `ApplicationListener`, `Screen`, `Sound` and `Music`.

- Add application and screen callbacks, graphics and pointer services, a fit
  viewport, texture and sprite drawing, and optional sound and music controls.

- Declare BSD-3-Clause in the package manifest and include the license in the package.

- Add portable `Vector2` and `Rectangle` bindings with shared vector arithmetic,
  mutable coordinates, chaining, overlap and containment operations.
