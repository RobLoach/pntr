# Changelog

All notable changes to *pntr* are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and *pntr* follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- `pntr_font_line_height()`, how far a newline moves down with the given font, which is the spacing `pntr_draw_text()` uses.
- `pntr_draw_image_flipped_tint()` and `pntr_draw_image_flipped_tint_rec()`, which draw an image flipped or transposed and tinted in one pass.
- `PNTR_PIXELFORMAT_RGB565`, a 16-bit pixel format with one `uint16_t` per pixel, for `pntr_image_to_pixelformat()` and `pntr_image_from_pixelformat()` ([#167]).
- `PNTR_MAX_ARC_SEGMENTS`, the most segments an arc picks for itself. Defaults to `64`.
- `pntr_image_get_width()`, `pntr_image_get_height()`, `pntr_image_get_pitch()` and `pntr_image_get_data()`, so bindings like JavaScript can read an image without knowing the layout of `pntr_image`. Each returns `0` or `NULL` for a `NULL` image.
- `examples/web`, which draws with pntr in WebAssembly and shows it on a canvas. CI builds it with Emscripten.

### Changed

- **Positive angles rotate images clockwise.** `pntr_image_rotate()`, `pntr_draw_image_rotated()`, `pntr_draw_image_rotated_rec()` and `pntr_draw_image_rotozoom()` turned positive angles counterclockwise on screen, although `pntr_image_rotate()` was documented as clockwise. They now turn clockwise, the same as the arcs and raylib's `DrawTexturePro()`, so `pntr_image_rotate(image, 90.0f, filter)` puts the top left corner at the top right. Negative angles turn counterclockwise. The pivot still lands on `posX`, `posY`.

  **What to do:** negate your angle to keep the old direction, or drop any negation you added to work around it. [pntr_tiled] passes Tiled's clockwise object rotation straight through, which now turns the right way.
- **pntr exports itself under Emscripten.** When `__EMSCRIPTEN__` is defined and `PNTR_API` isn't, `PNTR_API` is now `__attribute__((used))`, which is what `EMSCRIPTEN_KEEPALIVE` expands to, so every pntr function is callable from JavaScript as `Module._pntr_*()` without listing it in `EXPORTED_FUNCTIONS`. Nothing changes on other platforms.

  **What to do:** nothing, unless the larger build matters: every pntr function is now kept in it. Define `PNTR_API` as empty before including `pntr.h` to let the linker drop the ones you don't call.
- **Updated the vendored dependencies**: stb_image 2.34, stb_image_write 1.19, stb_truetype 1.28, cute_png 1.06 and the latest utf8.h. stb_image_write now fixes the JPEG encoder's signed shift itself, so pntr's local patch for it is gone; cute_png carries a new one, since 1.06 repeats a typedef that C99 rejects.
- **`pntr_draw_arc_thick()` and `pntr_draw_arc_fill()` reach `endAngle`.** `segments` is now the number of lines, through `segments + 1` points, so a thick `0` to `360` arc closes. `pntr_draw_arc()` stays half-open.
- **A `segments` of zero or less picks a count** in all three arc functions, capped at `PNTR_MAX_ARC_SEGMENTS`, rather than drawing nothing.

  **What to do:** drop any extra segment you added to reach the end angle.

### Fixed

- **Ellipses with large radii no longer overflow.** `pntr_draw_ellipse()`, `pntr_draw_ellipse_thick()` and `pntr_draw_ellipse_fill()` kept their squared radii in a `long`, which is 32-bit on Windows, where it overflowed from a radius of about 215. They're `int64_t` now, with the positions in `int`.
- **pntr compiles with clang under `-Werror`.** clang's `-Wimplicit-int-float-conversion` caught ints compared against floats in `_pntr_ceilf()`, the TrueType `pow()` fallback, `PNTR_FMODF()` and the rotated image drawing, and the `-Wmaybe-uninitialized` pragma for stb_image is now gcc-only.
- **Failed image allocations no longer dereference `NULL`.** `pntr_image_from_pixelformat()` checks the new image for the 32-bit formats like it does for the others, and `pntr_cute_png_save_image_to_memory()` and `pntr_cute_png_load_image_from_memory()` refuse `NULL` with `PNTR_ERROR_INVALID_ARGS`.
- **Image sizes can't overflow an int.** `pntr_new_image()`, `pntr_get_pixel_data_size()` and `pntr_load_font_ttf_from_memory()` refuse sizes over `INT_MAX` bytes with `PNTR_ERROR_INVALID_ARGS`, where `pntr_new_image(0x40000000, 1)` used to return an empty image.
- `pntr_image_resize()` with `PNTR_FILTER_NEARESTNEIGHBOR` no longer reads past the source image on large upscales, or overflows for images 32768 pixels or wider.
- **`pntr_image_to_pixelformat()` rejects an unknown pixel format** with `PNTR_ERROR_INVALID_ARGS` and returns `NULL`, rather than returning uninitialized memory. `pntr_get_pixel_data_size()` now returns `0` for one.
- **Release builds compile** ([#272]). gcc's `-Wmaybe-uninitialized` fired inside the vendored `stb_image.h` at `-O2`, which `-Werror` made fatal, so it is now silenced for that header like its other warnings.
- **Fills and lines are clipped before they are walked** ([#270]). `pntr_draw_polygon_fill()`, and `pntr_draw_triangle_fill()` through it, scanned every row of the polygon and left each span to be clipped by `pntr_draw_line_horizontal()`, and every line stepped through all of its points before any of them were clipped, which is what `pntr_draw_line_curve()` and the outlines build on. A shape reaching across the int range therefore cost billions of steps however little of it was on the canvas. The fill now scans only the rows and columns of the clip, and a line solves for the first and last of its points that can reach the clip and walks only those, with the same error term the full walk would have had at that point. Edge crossings and curve points too far out for an int are clamped rather than converted with undefined behavior.

  On a 20x20 image, `pntr_draw_triangle_fill(image, INT_MAX - 1, 0, 0, INT_MAX - 1, 0, 0, color)` took 94 seconds, a single line between those corners took 10, and a 16 segment curve through them did not finish in 15 minutes; all three return immediately. Rendered output is byte-identical, verified by hashing over 200,000 random lines, thick lines up to 300 pixels wide, triangle and polygon fills, outlines and curves against the previous implementation, with coordinates straddling each clip edge and corner, under the default clip, narrowed clips and clips a few pixels wide.
- **Coordinates and lengths near the ends of the int range no longer overflow.** UndefinedBehaviorSanitizer found signed overflow in `pntr_draw_line_horizontal()` and `pntr_draw_line_vertical()` given a length of `INT_MIN`, in lines whose endpoints are more than `INT_MAX` apart (`pntr_draw_line()`, `pntr_draw_line_thick()`, `pntr_draw_line_aa()` and the outlines built on them), in `pntr_draw_circle_fill()`, `pntr_draw_circle()` and the collapsed ellipses with a radius near `INT_MAX`, and in the scaled, rotated, tinted and text draws placed near `INT_MAX` or `INT_MIN`. They're widened to 64 bits or clamped once per call, and the far ends of such lines are clipped before they're stepped. `pntr_draw_circle_fill()`, `pntr_draw_circle()`, `pntr_draw_line_aa()` and the scaled and rotated draws also walk only the rows and columns that reach the clip, so `pntr_draw_circle_fill(image, 0, 0, INT_MAX, color)` finishes, and `pntr_draw_circle(image, 0, 0, 100000000, color)` returns immediately rather than after 12 seconds under the sanitizers.
- `pntr_draw_image_scaled()` and `pntr_draw_image_scaled_rec()` with `PNTR_FILTER_NEARESTNEIGHBOR` no longer overflow for sources 32768 pixels or wider, or read past the end of a source row on large upscales, the same as `pntr_image_resize()`.
- **Infinite and not-a-number floats are refused rather than cast.** `pntr_image_rotate()` and `pntr_image_scale()` return `NULL` with `PNTR_ERROR_INVALID_ARGS`, as does `pntr_font_scale()`, and `pntr_draw_image_rotated()`, `pntr_draw_image_rotated_rec()`, `pntr_draw_image_rotozoom()`, `pntr_draw_image_scaled()`, `pntr_draw_image_scaled_rec()` and the three arcs draw nothing. Finite values too large for an int are clamped before every cast, and the built-in `PNTR_FMODF()`, sine and cosine handle them without one, so `pntr_draw_arc_thick()` with an `endAngle` of `INFINITY` no longer spends 30 seconds on undefined behavior, and `pntr_draw_image_scaled()` at a scale of `1e9` returns immediately instead of after 25 seconds. `pntr_draw_line_aa()` lines that start off the clip can differ by one in a color channel, since the walk now starts at the clip.

## [0.1.0] - 2026-10-13

The first tagged release of *pntr*. Since there was no previous tag, the entries below are written against the untagged `master` history, so they are aimed at anyone who has been vendoring `pntr.h` directly or shipping one of the integrations.

### Breaking Changes

- **The drawing bounds convention was settled** ([#245], [#232]). Whether a shape covers its far edge now depends on how the shape is described, and every primitive follows the same rule:
  - **Point-valued parameters and radii are inclusive.** `pntr_draw_line(image, 0, 0, 10, 0, color)` paints 11 pixels, `x = 0` through `x = 10`. `pntr_draw_circle_fill(image, 50, 50, 10, color)` is 21 pixels across, and covers exactly the pixels that `pntr_draw_circle()` outlines for the same center and radius. The same holds for `pntr_draw_line_aa()`, `pntr_draw_line_thick()`, `pntr_draw_line_curve()`, `pntr_draw_polyline()`, `pntr_draw_polygon()`, `pntr_draw_triangle()`, their fills, and the ellipses.
  - **Extent-valued parameters stop short of the far edge.** `pntr_draw_rectangle(image, x, y, width, height, color)` paints columns `x` through `x + width - 1`, so `width` and `height` are pixel counts, not second coordinates. `pntr_draw_rectangle_fill()`, `pntr_draw_rectangle_rounded()`, `pntr_draw_line_horizontal()`, `pntr_draw_line_vertical()` and `pntr_image_set_clip()` read their sizes the same way.

  **What to do:** rendered output changed for lines, polygon and triangle fills, filled circles and ellipses, rounded rectangles, and line thicknesses 2 and 3. Nothing in the API signatures changed, so nothing stops compiling, but anything doing a pixel-exact comparison against *pntr* output (reference screenshots, golden-image tests, hashes) needs its baselines regenerated. A rounded rectangle now occupies the same pixels as a plain rectangle with the same `x`, `y`, `width` and `height`, and a thick line is the same length as the thin line through the same two endpoints. The full rule is written out under [Bounds](README.md#bounds).

- **The rotation offset became a pivot** ([#249], [#255]). `offsetX`/`offsetY` on `pntr_draw_image_rotated()` and `pntr_draw_image_rotated_rec()`, and `originX`/`originY` on `pntr_draw_image_rotozoom()`, are now a pivot expressed in unrotated, unscaled source pixels: the source pixel at that offset lands on `posX`, `posY`, at every angle. Previously an offset of `0, 0` effectively placed the rotated bounding box rather than a source pixel.

  **What to do:** any call passing `0, 0` with a non-zero rotation will see its sprite move. To rotate a sprite about its center, pass the center of the source in source pixels, `(width - 1) / 2.0f` and `(height - 1) / 2.0f`; to pin a sprite by its top-left source pixel, `0, 0` is now correct and stays correct as the sprite turns. This reaches the integrations that draw rotated sprites, including [pntr_app], [pntr_aseprite] and [pntr_tiled]. Rotozoom is now continuous through a rotation of zero and through the quarter turns, so sweeping an angle no longer jumps by a pixel as it crosses 0, 90, 180 or 270 degrees ([#249], [#255]).

### Added

- `pntr_image_get_color_bilinear()`, for sampling an image at a floating point coordinate with bilinear interpolation ([#231]).
- `pntr_draw_image_dest_rec()`, for drawing a source rectangle into an arbitrary destination rectangle, scaling and tinting to fit.
- `PNTR_VERSION`, `PNTR_VERSION_MAJOR`, `PNTR_VERSION_MINOR` and `PNTR_VERSION_PATCH`, so a consumer can report or `#if` on the version of `pntr.h` it was built against.
- `PNTR_ERROR_FAILED_TO_READ` and `PNTR_ERROR_INVALID_DATA`, which distinguish a file that opened but could not be read from data that is not what it claimed to be ([#242]).
- `PNTR_ERROR_STORAGE`, the storage class holding the last reported error. It defaults to `static`, which every thread shares; define it as a thread-local storage class, like `static _Thread_local`, to give each thread an error of its own ([#242]).
- `PNTR_NO_BMP`, to drop BMP loading and save roughly 6.5 KB. BMP saving is unaffected.
- `pntr_draw_image_rotozoom()`, which rotates, scales and tints a source rectangle in one pass ([#121], [#219]).
- A `tint` parameter on `pntr_draw_image_scaled_rec()` ([#217]).
- `pntr_draw_line_aa()`, for anti-aliased lines ([#212]).
- `pntr_color_grayscale()` and `pntr_image_color_grayscale()` ([#214]).
- `pntr_draw_text_aligned()`, with `PNTR_TEXT_ALIGN_LEFT`, `CENTER` and `RIGHT` ([#215]).
- A thickness variant for every primitive: `pntr_draw_line_thick()`, `pntr_draw_line_thick_vec()`, `pntr_draw_line_horizontal_thick()`, `pntr_draw_line_vertical_thick()`, `pntr_draw_line_curve_thick()`, `pntr_draw_rectangle_thick()`, `pntr_draw_rectangle_thick_rec()`, `pntr_draw_rectangle_thick_rounded()`, `pntr_draw_circle_thick()`, `pntr_draw_ellipse_thick()`, `pntr_draw_triangle_thick()`, `pntr_draw_triangle_thick_vec()`, `pntr_draw_arc_thick()`, `pntr_draw_polygon_thick()` and `pntr_draw_polyline_thick()`.
- Documentation for every public function, parameter, macro and configuration define, published at <https://robloach.github.io/pntr/>. The docs build now fails on Doxygen warnings, and no longer needs Graphviz ([#251]).

### Changed

- BMP loading is now enabled by default, matching the formats *pntr* can save. Opt out with `PNTR_NO_BMP`. JPEG loading still needs `PNTR_ENABLE_JPEG`, costing roughly 21 KB.
- `pntr_load_image()` no longer masks the underlying file error with a generic one, so a missing file, an unreadable file and a corrupt image are now told apart through `pntr_get_error()` and `pntr_get_error_code()` ([#242]).
- Failure paths that used to return `NULL` or `false` silently now report an error, so `pntr_get_error()` is meaningful after any failed call ([#242]).
- Internal symbols have internal linkage, so including the implementation in a translation unit no longer leaks private helpers into the link.
- `PNTR_NO_LOAD_IMAGE` and `PNTR_NO_SAVE_IMAGE` are honored throughout, instead of being partially ignored, and a disabled save reports a size of zero rather than leaving the caller's size untouched.
- The smallest circles and ellipses are drawn at their own radius, so a radius of one is three pixels across, a radius of zero is the center pixel on its own, and an ellipse with a zero radius on one axis is the straight line through its center ([#250]).
- Every pixel of a primitive is blended exactly once, so overlapping spans in a single shape no longer double-blend a translucent color.
- The committed example screenshots were regenerated against the settled conventions.

### Fixed

- **A thick brush no longer costs the square of its thickness** ([#268]). `_pntr_draw_thick_point()` walked its whole thickness box for every point of a line, without clipping it to the image first, and searched each row for its first column rather than solving for it. A thick stroke was therefore quadratic in a thickness the caller chooses, whether or not any of it landed on the canvas. The rows are clamped to the clip now, and each row's edge comes from an integer square root.

  A 100 pixel line on a 200x200 image at a thickness of 2048 went from 61 ms to 2.4 ms, and the cost now flattens once the brush is wider than the canvas instead of growing. `pntr_draw_line_thick(image, 0, 10, 19, 10, 1000000, color)` on a 20x20 image did not finish before; it returns immediately. Thicknesses small enough to fit on the canvas are unchanged in cost. Rendered output is byte-identical, verified by hashing every thickness from 1 to 200 across seven primitives, three clip configurations and brushes straddling each clip edge and corner.

- **`pntr_image_resize_canvas()` moves pixels rather than blending them** ([#269]). It used to draw the original onto the filled canvas, which composites: a semi-transparent pixel came out mixed with the fill, and under `PNTR_NO_ALPHABLEND` it was skipped entirely and the fill was left in its place, so a partially transparent image came back as a blank rectangle. The rows are copied now, which is independent of what the build does about blending.

  Resizing the canvas of an image with any non-opaque pixel in it previously changed those pixels; it no longer does. Measured on an image with a different alpha in every pixel: 30 of 30 wrong in the default build and 67 of 71 under `PNTR_NO_ALPHABLEND`, now 0 in both.

- **A coordinate near the end of the int range no longer overflows** ([#267]). `pntr_draw_rectangle_fill(image, INT_MAX - 1, 0, 10, 10, color)` segfaulted: the clip test computed `x + width`, which overflowed and wrapped negative, so the far edge came back smaller than the near one and the subtraction wrapped again into a positive width. An entirely off-image rectangle was reported as visible and written through. Squaring a radius or a thickness overflowed above 46340 as well, and the sum of two squares above about 32767, so a circle wide enough to cover the canvas was drawn from a wrapped radius.

  Measured over 30 entry points called with extreme but legal arguments: **21 reached undefined behavior, now 0.** Rendered output for ordinary values is unchanged, verified by hashing 20 primitives across 6 parameter variations against the previous `master`.

- **Bilinear interpolation rounds instead of truncating** ([#263]). Interpolating between four copies of the same color now returns that color exactly, on every channel and at every fractional coordinate. The four weights sum to one in exact arithmetic but not in float, so truncating the result shaved a unit off: a bilinear-scaled draw of a fully opaque image produced pixels at an alpha of 254, which `PNTR_NO_ALPHABLEND` then discarded outright and left holes in the fill. Red, green and blue were losing the same unit in the same places.

  **What to do:** rendered output changes by at most one unit per channel for anything scaled, resized or rotated with `PNTR_FILTER_BILINEAR`, so pixel-exact baselines against bilinear output need regenerating. `pntr_draw_image_dest_rec()` with a bilinear filter now fills its destination rectangle completely under `PNTR_NO_ALPHABLEND`, matching nearest neighbor.

- **`pntr_draw_text_aligned()` no longer repeats and blanks its lines** ([#260], [#228]). `pntr_draw_text_len()` reads a length of zero or less as "draw to the NUL terminator", and the aligned draw could compute exactly that for an empty line, so the rest of the string was drawn again on top of itself. Multi-line aligned text with a blank line in it now places each line once, and every line advances by the font's line height rather than by its own measured height, so blank lines take up space.

- **`pntr_blend_color()` can be linked under `PNTR_NO_ALPHABLEND`** ([#262], [#261]). It was declared `inline` only in that configuration, with no external definition anywhere, so any build that defined the option and called it failed to link. The default build's object code is unchanged.

- **`pntr_draw_image_flipped_rec()` reads from the source rectangle it was given** ([#256]). It ignored the rectangle's X and Y offset and always read from the top left of the source, so flipping a sprite out of an atlas drew the wrong sprite.

- **`pntr_get_file_image_type()` matches the real file extension** ([#257], [#254]). It searched the whole path for `.png`, `.bmp` and `.jpg`, so `/cache/.png/photo.jpg` was detected as a PNG, and it only recognised all-lower and all-upper spellings, missing `.Png`. The extension is now taken from the end of the path and folded case-insensitively, without depending on the locale.

- Heap overflow in `pntr_draw_arc_fill()` ([#236]).
- Heap overflow in `pntr_clear_background()` when called on a subimage ([#237]).
- Out-of-bounds reads in bilinear filtering. Every bilinear sample now goes through one clamped sampler, which also stops `pntr_image_resize()` from reading past the right and bottom edges, and stops the rotated and rotozoom draws from skipping the last row and column of the source instead of sampling it ([#231]). Bilinear scaling of a source rectangle also read its X from the rectangle's Y offset ([#219]).
- Out-of-bounds writes and an off-by-one in `pntr_draw_image_rotated_rec()` ([#238]).
- The font loaders are hardened against truncated and malformed font data, instead of trusting the glyph counts and offsets they are given ([#240]).
- Buffer overflow when formatting an assertion failure message, and sharper assertion diagnostics ([#239], [#230]).
- `PNTR_ASSERT_LESSEREQ()` and `PNTR_ASSERT_GREATEREQ()` were inverted ([#241]).
- BMP and JPEG saving now produce valid files. The write callback kept only the last chunk, and both encoders stream their output in many small pieces, so anything other than PNG came out truncated.
- Signed shift undefined behaviour in the JPEG encoder ([#241]).
- `pntr_image_to_pixelformat()` and `pntr_image_from_pixelformat()` round-trip correctly in `PNTR_PIXELFORMAT_ARGB` builds, which previously swapped components on the way back.
- Allocation size arithmetic can no longer overflow before the allocation is made.
- `pntr_image_copy()` is an exact copy. It used to blend the source onto a blank image, which was lossy for partial alpha and dropped every pixel under `PNTR_NO_ALPHABLEND`. Blending onto a fully transparent destination now yields the source exactly, instead of an alpha one unit too high.
- Mask offset in `pntr_image_alpha_mask()`.
- The contrast formula in `pntr_color_contrast()`, and clipping in `pntr_image_color_replace()`.
- Infinite loop in the built-in `sqrtf` when given zero, in `PNTR_NO_MATH` builds.
- `pntr_image_resize_canvas()` preserves a custom clip rectangle ([#213]).
- Ellipse sizing, by way of a two-region midpoint algorithm ([#211]).
- The UTF-8 codepoint helper returns early on `NULL` instead of dereferencing it.
- Defining `PNTR_NO_CUTE_PNG_IMPLEMENTATION` or one of the `PNTR_NO_STB_*_IMPLEMENTATION` defines yourself no longer trips a macro redefinition warning, and the `PNTR_CUTE_PNG` backend reports a size of zero when saving fails ([#241]).
- Unused parameter warnings in the disabled-feature stubs, so a build with loading or saving turned off is warning-clean.
- `vsnprintf()` is used when formatting text to prevent buffer overflows (thanks [@konsumer]).
- An off-by-one error in image drawing (thanks [@JesseTG]).

[#167]: https://github.com/RobLoach/pntr/issues/167
[#121]: https://github.com/RobLoach/pntr/pull/121
[#211]: https://github.com/RobLoach/pntr/pull/211
[#212]: https://github.com/RobLoach/pntr/pull/212
[#213]: https://github.com/RobLoach/pntr/pull/213
[#214]: https://github.com/RobLoach/pntr/pull/214
[#215]: https://github.com/RobLoach/pntr/pull/215
[#217]: https://github.com/RobLoach/pntr/pull/217
[#219]: https://github.com/RobLoach/pntr/pull/219
[#228]: https://github.com/RobLoach/pntr/issues/228
[#230]: https://github.com/RobLoach/pntr/pull/230
[#231]: https://github.com/RobLoach/pntr/pull/231
[#232]: https://github.com/RobLoach/pntr/issues/232
[#236]: https://github.com/RobLoach/pntr/pull/236
[#237]: https://github.com/RobLoach/pntr/pull/237
[#238]: https://github.com/RobLoach/pntr/pull/238
[#239]: https://github.com/RobLoach/pntr/pull/239
[#240]: https://github.com/RobLoach/pntr/pull/240
[#241]: https://github.com/RobLoach/pntr/pull/241
[#242]: https://github.com/RobLoach/pntr/pull/242
[#245]: https://github.com/RobLoach/pntr/pull/245
[#249]: https://github.com/RobLoach/pntr/pull/249
[#250]: https://github.com/RobLoach/pntr/pull/250
[#251]: https://github.com/RobLoach/pntr/pull/251
[#254]: https://github.com/RobLoach/pntr/issues/254
[#255]: https://github.com/RobLoach/pntr/pull/255
[#256]: https://github.com/RobLoach/pntr/pull/256
[#257]: https://github.com/RobLoach/pntr/pull/257
[#260]: https://github.com/RobLoach/pntr/pull/260
[#261]: https://github.com/RobLoach/pntr/issues/261
[#262]: https://github.com/RobLoach/pntr/pull/262
[#263]: https://github.com/RobLoach/pntr/issues/263
[#267]: https://github.com/RobLoach/pntr/pull/267
[#268]: https://github.com/RobLoach/pntr/issues/268
[#272]: https://github.com/RobLoach/pntr/issues/272
[#270]: https://github.com/RobLoach/pntr/issues/270
[#269]: https://github.com/RobLoach/pntr/issues/269
[0.1.0]: https://github.com/RobLoach/pntr/releases/tag/v0.1.0
[@JesseTG]: https://github.com/JesseTG
[@konsumer]: https://github.com/konsumer
[Unreleased]: https://github.com/RobLoach/pntr/compare/v0.1.0...HEAD
[pntr_app]: https://github.com/RobLoach/pntr_app
[pntr_aseprite]: https://github.com/RobLoach/pntr_aseprite
[pntr_tiled]: https://github.com/RobLoach/pntr_tiled
