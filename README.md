# YART — JUCE VST3 audio effect

A JUCE/C++ starter implementation with a stylized illustrated midnight-alley UI, a procedural animated character,
a timed blinker sequence, smoke particles, and four independent audio effects.

## Included
- VST3 and Standalone CMake targets
- Stereo audio processor and DAW parameter/state serialization
- Reverb, delay, distortion, and chorus controls
- GUI effect toggles and per-effect parameter panels
- Blinker-length parameter (250–6000 ms) and **HIT BLINKER** trigger
- Character idle/hold/remove/exhale states and procedural smoke particles

## Build requirements
- CMake 3.22+
- A C++17 compiler
- JUCE 8.0.10 (or compatible JUCE 8 release)
- VST3-capable host/DAW for testing

## Build on Windows (Visual Studio)
1. Install Visual Studio 2022 with **Desktop development with C++**.
2. Install CMake.
3. Get JUCE 8.0.10 from https://github.com/juce-framework/JUCE and build/install its CMake package.
4. Open a Developer PowerShell in this folder:
   ```powershell
   cmake -S . -B build -DJUCE_DIR="C:/JUCE/lib/cmake/JUCE"
   cmake --build build --config Release
   ```
   If JUCE's package config is not discoverable, set `CMAKE_PREFIX_PATH` to the JUCE install prefix.
5. The VST3 bundle will be under `build/YART_artefacts/Release/VST3/`.
6. Copy `YART.vst3` to `C:\Program Files\Common Files\VST3\`, then rescan plugins in your DAW.

## Build on macOS
```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/JUCE"
cmake --build build --config Release
```
The VST3 bundle is under `build/YART_artefacts/Release/VST3/`.

## Notes / next engineering pass
- This is source code, not a precompiled VST3 binary. A binary must be built on a machine with JUCE,
  the platform toolchain, and the VST3 SDK components available.
- The interface uses procedural vector drawing for the illustrated alley scene, walls, moon, streetlamp, gate, ground, and dumpster; no external image assets are required.
  Replace/augment it with the supplied sketch as a visual reference when that image is available.
- Test in a DAW at multiple sample rates and buffer sizes. This is a functional prototype, not yet
  a certified "no dropouts" commercial release.
- The delay buffer is preallocated in `prepareToPlay`; no file/network work is performed in the
  audio callback. For production, move any remaining expensive state updates (notably reverb
  parameter updates) behind a safe smoothing/lock-free update strategy, add denormal and CPU tests,
  and validate plugin scanning on each target DAW/OS.
