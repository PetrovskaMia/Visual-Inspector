# Visual Inspector

A C++20 and Qt/QML desktop app for inspecting product images. Milestone 1: open, view, zoom and read pixels.

- `core/`: image types and the PGM/PPM parser, with no Qt dependency so it can be fuzzed alone
- `ui/`: asynchronous loading, the scene graph canvas and the QML window
- `app/`: the executable
- `tests/`: parser, document and window tests

## Build

Requires CMake 3.25+, Ninja and Qt 6.4+. On macOS: `brew install cmake ninja qtdeclarative`.

    cmake --preset debug
    cmake --build --preset debug
    ctest --preset debug
    ./build/debug/app/visual-inspector samples/plate_scratch.pgm

Use the `sanitize` preset to run with AddressSanitizer and UBSan.

Controls: drag to pan, scroll to zoom, `F` or double-click to fit.
The sample image is synthetic; `tools/make_sample.py` generates it.

## Roadmap

1. Image viewer, tests, CI (current)
2. ONNX Runtime anomaly detection with a heatmap
3. Profiling, threading, quantization, with before/after numbers
4. Fuzzing, regression tests, threat and failure analysis
