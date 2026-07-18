# Qt Drawing Schemes Compare

A side-by-side real-time comparison of Qt's two 2D rendering pipelines:
- **CPU Raster** — `QPainter` on `QWidget` (QRasterPaintEngine)
- **GPU OpenGL** — `QPainter` on `QOpenGLWidget` (QOpenGL2PaintEngine)

Both canvases use **identical QPainter drawing code**, so the only variable is the paint engine — letting you directly see and measure the performance difference between CPU and GPU rendering.

<p align="center">
  <img src="screenshots/comparison.png" width="800" alt="Comparison screenshot">
</p>

## Features

- **Identical Drawing Interface** — A single `DrawingTest` abstract class, with one `QPainter`-based API shared by both engines
- **Template Canvas Design** — `CanvasImpl<QWidget>` vs `CanvasImpl<QOpenGLWidget>` — same C++ code, different base class
- **Real-time FPS Overlay** — Per-canvas FPS, frame count, paint time (µs), and engine name
- **Synchronous Repaint** — Uses `repaint()` (not `update()`) to measure true per-frame rendering cost
- **8 Built-in Drawing Tests** — Covering common graphics workloads
- **Uniform Dark Background** — Both canvases start from the same dark-grey fill, eliminating visual artifacts
- **Fusion Style Enforcement** — Consistent QSS rendering regardless of OS theme
- **MSAA 8× on OpenGL** — Smooth antialiased edges on the GL canvas (CPU raster has built-in analytic AA)

## Drawing Tests

| Test | Description |
|------|-------------|
| **Primitives** | Large batch of filled/shaped primitives (rectangles, ellipses, polygons) |
| **Animation** | Time-based moving objects to stress per-frame redraw |
| **Path** | Complex `QPainterPath` construction and rendering |
| **Text** | Large-volume text rendering with various fonts and sizes |
| **Transform** | Rotated, scaled, and sheared coordinate transforms |
| **Badge3D** | Pseudo-3D badge/shield rendering with gradients |
| **Mosaic** | Tile-based pattern rendering at scale |
| **Lightfall** | Lighting/glow effect simulation |

## Requirements

- **Qt 5** (Widgets + OpenGL modules)
- **CMake** ≥ 3.16
- **C++17** compiler
- **OpenGL 2.0** support

## Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

> On Windows with MSVC, the project automatically adds `/utf-8` for proper Unicode support.

## Run

```bash
./QtDrawingSchemesCompare
```

1. Select a drawing test from the dropdown
2. Tune parameters (object count, complexity, antialiasing)
3. Click **Start** — both canvases render simultaneously
4. Watch the FPS counter and paint-time overlay on each canvas
5. Click **Stop** to freeze and compare the visual output

## Project Structure

```
├── CMakeLists.txt              # Build config
├── src/
│   ├── main.cpp                # Entry point, OpenGL surface format init
│   ├── DrawingTest.h           # Abstract test interface
│   ├── CanvasImpl.h            # Template canvas (RasterCanvas / OpenGLCanvas)
│   ├── StatsOverlay.h          # FPS & timing overlay widget
│   ├── MainWindow.h/.cpp       # Main window, layout, test dispatch
│   ├── ControlPanel.h/.cpp     # Parameter controls (count, complexity, AA)
│   ├── CodeComparePanel.h/.cpp # Side-by-side code viewer
│   └── tests/
│       ├── PrimitivesTest.h
│       ├── AnimationTest.h
│       ├── PathTest.h
│       ├── TextTest.h
│       ├── TransformTest.h
│       ├── Badge3DTest.h
│       ├── MosaicTest.h
│       └── LightfallTest.h
```

## Core Design

The two "canvases" differ only in their Qt base class:

```cpp
using RasterCanvas = CanvasImpl<QWidget>;        // CPU
using OpenGLCanvas = CanvasImpl<QOpenGLWidget>;  // GPU
```

Everything else — timer loop, FPS stats, background fill, test dispatch — is identical and lives in the `CanvasImpl<T>` template. This isolates the paint engine as the single independent variable.

## License

MIT
