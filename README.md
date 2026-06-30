# VST3 Plugin Template

A minimal, buildable VST3 plugin template using the VST3 SDK directly (no JUCE).  
Produces a silent stereo pass-through plugin that passes Steinberg's validator out of the box.

## Requirements

- Windows 11 / macOS 12+ / Ubuntu 22.04+
- CMake 3.24+
- C++17 compiler (MSVC 2022+, Clang 14+, GCC 11+)
- Git

> **Windows symlink note:** The build auto-symlinks the `.vst3` bundle into your system VST3 folder for instant DAW pickup. This requires [Developer Mode](https://learn.microsoft.com/en-us/windows/apps/get-started/enable-your-device-for-development) to be enabled, or you can disable it with `-DSMTG_CREATE_PLUGIN_LINK=OFF` and copy manually.

## Starting a new plugin from this template

### 1. Use the template

Click **Use this template** on GitHub, or clone and delete `.git/`:

```bash
git clone https://github.com/your-org/vst-template my-plugin
cd my-plugin
rm -rf .git && git init
```

### 2. Rename the plugin

In `CMakeLists.txt`, change the one variable at the top:

```cmake
set(PLUGIN_NAME "MyPlugin")   # <-- rename here
```

Also update the company info in `cpp/src/entry.cpp` (`BEGIN_FACTORY_DEF`).

### 3. Generate new GUIDs

**This step is mandatory.** Every plugin must have unique class IDs or hosts will confuse it with other plugins.

Generate two GUIDs (e.g. [guidgen.com](https://guidgen.com) or Visual Studio → Tools → Create GUID → Format 4).

Replace the values in:
- `cpp/src/processor.cpp` → `Processor::cid(0x..., 0x..., 0x..., 0x...)`
- `cpp/src/controller.cpp` → `Controller::cid(0x..., 0x..., 0x..., 0x...)`

Each GUID is four 32-bit hex values.

### 4. Build

```bash
# Windows
cmake -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release

# macOS / Linux
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The built bundle is at `build/VST3/Release/MyPlugin.vst3`.

### 5. Add DSP

Put your processing code in `cpp/dsp/` as a plain C++ static library with zero VST3 dependencies.  
Add source files to `target_sources(plugin_dsp ...)` in `CMakeLists.txt`.  
Call into it from `cpp/src/processor.cpp`.

## Project structure

```
CMakeLists.txt          — root build; set PLUGIN_NAME here
cmake/
  version.h.in          — version header template (driven by CMake VERSION)
cpp/
  src/                  — VST3 glue: entry point, processor, controller
  dsp/                  — your DSP code (no VST3 headers)
  tests/                — CTest harness linked to plugin_dsp only
.github/workflows/
  ci.yml                — matrix build + test (Windows, macOS, Linux)
```

## Running tests

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DPLUGIN_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build -C Release --output-on-failure
```

Tests link only against `plugin_dsp` — no VST3 SDK required to run them.

## License

MIT — see [LICENSE](LICENSE).
