# Burnout Paradise: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

280 of 294 imports run on `any360::sys`; 14 do not yet.

| Group | Calls to switch | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|
| xam | 3 | 0 | 0 | 3 |
| video | 11 | 0 | 11 | 0 |

<details><summary>xam: 3 calls</summary>

`NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetUnregisterKey` (stub)

</details>

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK audio (XAudio, XMA) | 1,038 | 70,662 | 2 | 0 | 1,036 |
| C runtime (CRT) | 924 | 57,279 | 14 | 0 | 910 |
| XDK D3D runtime | 1,042 | 56,960 | 21 | 0 | 1,021 |
| XDK Xbox Live and voice (XOnline, XHV) | 696 | 41,794 | 0 | 0 | 696 |
| XAPI (Win32 layer over the kernel and XAM) | 560 | 31,064 | 2 | 0 | 558 |
| XDK D3DX and XGraphics (shader compiler) | 601 | 23,872 | 0 | 0 | 601 |
| zlib 1.1.3 | 34 | 5,066 | 0 | 0 | 34 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Lua 5.1.3 | 580 | 38,054 |
| Massive (in-game advertising) | 857 | 37,720 |
| Lua 5.1 | 551 | 37,077 |

## 5. Game code as portable C++

39,187 of 39,187 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| BURNOUTUPDATE.XEX (the game) | 20,931 | 1,844,214 | 0 | 0 |
| DEFAULT.XEX (the launcher) | 18,256 | 1,656,404 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- the first events (races, Road Rage) and a longer drive across Paradise City
- taking a driver photo with the host camera (--any360_camera)

## Known problems

- on Any360 0.1.1025 (x86-64-v3 build): the launcher (DEFAULT.XEX) loads the game module (BURNOUTUPDATE.XEX); title screen, menus, the intro and the DMV license, then drivable in Paradise City (a car in Motor City and the Waterfront, a bike) with no failed draw; the save reloads; the VP6 videos are clean; the stale 16-row band at the bottom of 3D gameplay is gone (scripted drive screenshots); library calls checked both ways (--any360_xdk_verify) with no difference
- Linux: builds on the shared linux-amd64 SDK and starts both modules (WSL smoke test); raw zip and Flatpak built locally
- the host camera is taken as the Vision camera and frames arrive, but the Photo Booth picture is not right yet (black or tinted)
- catalog features: no uncapped frame rate (vertical blank above 60 Hz), simulation stepped per vblank; decoupling it is a later title adapter
