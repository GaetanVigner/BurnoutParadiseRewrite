<!-- title_readme:icon begin 3ed79d31 -->
<img src="docs/icon.png" alt="Burnout Paradise icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin 00622594 -->
# Burnout Paradise (Xbox 360) — native PC recompilation (static recomp) on Any360

**Burnout Paradise on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the game's two code modules with ReXGlue v0.10.0, built directly on Any360 from its first day: a launcher executable that loads the game itself as a title DLL, and the first open-world racing game among the toolkit's titles.

<!-- title_readme:header end -->
**Status: Alpha.** Boots to the menus and drives in Paradise City on Windows (10-minute run, 30 FPS, no crash); builds and starts on Linux. Known issues: the Photo Booth camera picture. Frame rate fixed at 60, as on the console.

<!-- title_readme:badges begin a3ae48d4 -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/BurnoutParadiseRewrite?label=release)](https://github.com/GaetanVigner/BurnoutParadiseRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.1025-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/4351-burnout-paradise/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin da39a3ee -->
<!-- title_readme:screenshots end -->
<!-- title_readme:play begin fc995b6c -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/BurnoutParadiseRewrite/releases/latest](https://github.com/GaetanVigner/BurnoutParadiseRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (The Ultimate Box, the Japan/Europe disc, title 45410806); the recompiled C++ is generated on your machine from your disc's `DEFAULT.XEX` and `BURNOUTUPDATE.XEX`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin c09db873 -->
## Benchmark

Not measured yet.

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Burnout Paradise: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 292 of 294 on `any360::sys` |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 285 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 46,070 functions rewritten in C++ (0%) |

Updated 2026-12-18, built and tested with Any360 0.1.926 (d9d3eb90). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin c0f67a1c -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `DEFAULT.XEX` (the launcher) and `BURNOUTUPDATE.XEX` (the game, a title DLL) fully translated (the branch targets the analyzer misses are declared in [config/](config/)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | bound in both modules at build time: the C runtime, D3D runtime functions, D3D textures and GetLastError/SetLastError in the game module, compared with the game's own code in game (151 million calls, 0 different) and, for 13 D3D and 2 C runtime functions, by a self-test of 3,000 calls each (0 different). The in-game comparison counts by function name, so it does not prove each address on its own, and some bound functions are never called in it; the ones still to prove are listed in Any360's `docs/NATIVES_TRACKING.md` |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin 148e0c05 -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite) (this repository)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->

## What still runs on ReXGlue

- **11 video calls**, in both modules. Any360 has them, but its binding does not route them to it yet: `VdEnableDisableClockGating`, `VdGetCurrentDisplayGamma`, `VdGetCurrentDisplayInformation`, `VdIsHSIOTrainingSucceeded`, `VdPersistDisplay`, `VdQueryVideoFlags`, `VdQueryVideoMode`, `VdRetrainEDRAM`, `VdRetrainEDRAMWorker`, `VdSetDisplayMode`, `XGetVideoMode`.
- **The recompiled code's base**: its processor context and memory, startup, window, logging and settings.

Every other system call the game imports is bound to Any360. The on-screen button prompts are still the game's own Xbox 360 ones.

<!-- title_readme:running begin f558362a -->
## Running it

Both bindings are on by default:

```
burnoutparadise.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 03c25b97 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso), or `python tools/xiso_extract.py <iso> game`), or make `game\` a junction to it, so that `game\DEFAULT.XEX` and `game\BURNOUTUPDATE.XEX` exist. `$SystemUpdate` is not needed.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\` and `generated\burnoutupdate\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\burnoutparadise.exe` (set `CMAKE_BUILD_PARALLEL_LEVEL` to 3 or so with 32 GB of RAM: the recompiled units are large).
4. Run `out\build\burnoutparadise.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin 48fafbbf -->
## Credits

- Burnout Paradise by Criterion Games, published by Electronic Arts (2008; The Ultimate Box, 2009).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin c32de4e7 -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Electronic Arts, Criterion Games or Microsoft. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->