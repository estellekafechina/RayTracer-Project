# Save JPEG previews with stb

## Context

The screening room's preview tool requires JPEG. The M2 tests must also read
the saved file back. LodePNG covers PNG, so JPEG needs a separate encoder.

- stb provides two standalone C/C++ headers for writing and reading JPEG. Its
  writer takes packed pixel bytes and a quality setting. [stb project](https://github.com/nothings/stb)
- libjpeg-turbo offers SIMD acceleration and more control over compression.
  Integrating it from source requires a separate CMake build.
  [TurboJPEG API](https://libjpeg-turbo.org/About/TurboJPEG), [build instructions](https://github.com/libjpeg-turbo/libjpeg-turbo/blob/main/BUILDING.md#sub-project-builds)

## Decision

Use `stb_image_write.h` behind a new `JpegSaver` that implements `ImageSaver`.
Use `stb_image.h` only in tests to decode the JPEG we just wrote. Fetch both
headers through CMake from the same pinned stb commit. Keep LodePNG for PNG.

## Status

Proposed

## Consequences

Both headers can compile with the existing toolchain and need no new dev
container packages. The first build needs to download stb, and the saver must
pack RGB bytes for the C API. The encoder offers fewer compression controls
than libjpeg-turbo. JPEG is lossy, so the read-back test should check exact
dimensions and compare colours with a tolerance.
