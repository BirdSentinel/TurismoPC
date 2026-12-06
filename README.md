# Turismo PC

![Gran Turismo 32:9](https://github.com/BirdSentinel/TurismoPC/blob/main/gt1widescreen.PNG)

A native Windows port of Gran Turismo (1997, PlayStation), built from [the decompiled](https://github.com/virtualonno/turismo)
C/MIPS source tree. There is no emulator! The original game logic is compiled as
native 32-bit x86 code and runs on SDL3 with a selectable software or Vulkan renderer.

This repository holds source code only. **No game data is included.** You need
your own copy of the North American release (Gran Turismo, `SCUS-94194`).

## Features
- Vanilla GT1 experience without any heavy gameplay modification
- Unlocked Frame Rate
- Unlocked Aspect Ratio (4:3, 16:9, 32:9, 9:16 etc...)
- Quality of Life fixes
- Keyboard/Controller support
- Original PS1 or Native resolution
- Toggle fixed geometry on/off from the options
- Better render distance
- Literally zero loading times
- 2P Split Screen mode using 1P levels instead of the cutdown 2P levels
- Horizontal/Vertical Split Screen mode
- Every new added option/improvement can the turned on/off from the options for the true 240p 30fps PS1 experience

### Download the latest version from the [Releases page](https://github.com/BirdSentinel/turismo-pc/releases)!

## Layout

| Path | Contents |
| --- | --- |
| `src/`, `include/` | Decompiled game source (BOOT, GTOS, GTMENU, GTMAIN, GTEND) and shared headers |
| `config/gt/` | Executable and asset tables used to verify and extract data from your disc files |
| `pc/` | The Windows port: C++ sources, `CMakeLists.txt`, shaders, icon, release readmes |
| `pc/tools/` | Build helpers (`build.py`, `prepare_*.py`, `package_windows.py`) and the `turismo-setup` disc extractor |

## Requirements

- Windows 10 or 11
- [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) or Build Tools for
  Visual Studio 2022, with the **Desktop development with C++** workload (MSVC v143 and a
  Windows SDK)
- [CMake](https://cmake.org/download/) 3.24 or newer
- [Python](https://www.python.org/downloads/) 3.10 or newer, on `PATH`
- SDL 3.4.2, Visual C++ development package (see below)
- Vulkan headers (see below). The Vulkan loader itself is not linked; it is opened at
  run time, so a Vulkan SDK is not required.

## 1. Third-party libraries

Put both into `pc/vendor/` (this folder is not part of the repository):

- **SDL3**: download `SDL3-devel-3.4.2-VC.zip` from the
  [SDL 3.4.2 release](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.2) and
  extract it so that `pc/vendor/SDL3-3.4.2/cmake/SDL3Config.cmake` exists.
- **Vulkan headers**:

  ```powershell
  git clone --depth 1 --branch v1.3.290 https://github.com/KhronosGroup/Vulkan-Headers pc/vendor/Vulkan-Headers
  ```

  If `pc/vendor/Vulkan-Headers` is missing, CMake falls back to `vulkan/vulkan.h` from an
  installed Vulkan SDK.

## 2. Game files

Part of the build reads your own disc files: `pc/tools/prepare_assets.py` verifies the
five US executables by SHA-256 and extracts embedded fonts, icons and tables from them,
and `pc/tools/prepare_native.py` generates native C sources from `src/` and those assets.
Nothing extracted is committed.

Create a `data/` folder at the repository root and copy every file from the root of your
US disc into it, keeping the file names (`SCUS_941.94`, `GTOS.EXE`, `GTMENU.EXE`,
`GTMAIN.EXE`, `GTEND.EXE`, `*.DAT`, `*.ARC`, ...). The build needs only the five
executables; the game needs the rest at run time.

For music and movie sound the game also needs `MUSIC.XA` and `STREAM.XA`: `MUSIC.DAT` and
`STREAM.DAT` saved with full 2336-byte Mode 2 sectors. The easiest way to get a complete
`data/` folder is `turismo-setup.exe` (built alongside the game, see below): pick your
`.cue`/`.bin` disc image and it fills `data/` beside it, including the `.XA` files. A
plain 2048-byte `.iso` has no XA audio; the game runs, but silent in menus and movies.

## 3. Build

From the repository root:

```powershell
python pc/tools/build.py
```

This runs `prepare_assets.py` and `prepare_native.py`, configures `pc/build` with
`-G "Visual Studio 17 2022" -A Win32`, and builds the Release configuration. The same
steps by hand:

```powershell
python pc/tools/prepare_assets.py
python pc/tools/prepare_native.py
cmake -S pc -B pc/build -G "Visual Studio 17 2022" -A Win32
cmake --build pc/build --config Release --parallel
```

Only 32-bit (Win32) MSVC builds are supported: the decompiled code keeps the
PlayStation's 32-bit pointer layout.

Output in `pc/build/Release/`:

- `turismo.exe`: the game (`SDL3.dll` is copied next to it)
- `turismo-setup.exe`: copies the game files from a disc image into `data\` beside it

## 4. Run

`turismo.exe` looks for `data\` next to itself. When it is run from `pc/build/Release`
it also recognizes the repository layout and uses `data/` at the repository root. Settings,
saves, memory cards and replays are written to a `saves` folder next to `data`.
It starts fullscreen; F11 switches to a window.

To make a self-contained release folder (game, setup tool, `SDL3.dll`, readmes and an
empty `data\`):

```powershell
python pc/tools/package_windows.py
```

This writes `pc/dist/turismo-windows-x86-YYYYMMDD.zip`.

## Licenses

Original software: Gran Turismo © 1997 Sony Computer Entertainment, developed by Polys Entertainment (later Polyphony Digital). No retail disc images, executables, Sony SDK archives, or compiler binaries are in this repository; the covers in assets/ are reduced box-art thumbnails.

The material authored here — reconstructed source text, names, comments, documentation, and build configuration — is licensed under both the Viral Public License (LICENSE-VPL) and the Source Seppuku License (LICENSE-SSL). That grant covers only what is authored here; the original software and Sony's PlayStation SDK remain their respective owners'.
