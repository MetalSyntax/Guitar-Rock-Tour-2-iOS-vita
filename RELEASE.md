# Guitar Rock Tour 2 (PS Vita) — Beta Release v0.1

First WIP / beta build of the native iOS-to-PS Vita wrapper port of *Guitar Rock Tour 2* (iOS v2.0.7). On physical PS Vita hardware (`logs/guitarrocktour2_004.log`), the game boots through the Mach-O loader and Objective-C runtime, initializes **Irrlicht Engine 1.4.2** over **vitaGL**, loads UI sprites, bitmap fonts, track covers, and 3D menu assets, renders frames on screen, and opens the **Select + Start** options menu. Song gameplay, fret/strum `controls.txt` calibration, audio playback, and save persistence still need console verification.

## 📦 Release Package Contents

- **`guitarrocktour2.vpk`** — the loader (Title ID `PSVGRT002`, version `01.00`), with the LiveArea. Contains no game code or assets.
- **`rebase.bin`** — relocation table for the v2.0.7 `GuitarRockTour2` executable (`59,502` words).
- **`binds.bin`** — import bindings for the Apple framework functions the executable uses (`5,108` slots / `391` symbols).
- **`controls.txt`** — starter button → touch mapping file (currently still holds template labels and needs fret/strum calibration for *Guitar Rock Tour 2*; editable without recompiling).

## 🛠️ What are rebase.bin and binds.bin?

The loader maps the armv6 iOS executable at a fixed slide (`0x98000000`). `rebase.bin` lists every word holding an absolute address that must be shifted by that slide, and `binds.bin` lists the slots the executable imports from Apple frameworks. Both are generated from your own decrypted executable by `tools/ios_prep.py` (invoked by `tools/stage_data.sh`); the attached copies match the v2.0.7 IPA.

## 🚀 Player Installation Guide

1. **Requirements**: PS Vita / PS TV on Enso 3.60 or 3.65 with **kubridge** (`ur0:tai/kubridge.skprx`) under `*KERNEL` in `ur0:tai/config.txt`, and `libshacccg.suprx` in `ur0:data/`.
2. **Game files**: a decrypted *Guitar Rock Tour 2* **v2.0.7** IPA (`cryptid 0`). With Python 3 and `ffmpeg`, clone the repository, extract `Payload/GuitarRockTour2.app/`, link it as `game_app`, and run:
   ```bash
   tools/stage_data.sh
   ```
   This populates `ux0_data/guitarrocktour2/` with `game_app/`, `rebase.bin`, `binds.bin`, and `controls.txt`.
3. **Copy** `ux0_data/guitarrocktour2/` to `ux0:data/guitarrocktour2/` on the PS Vita (`game_app/`, `rebase.bin`, `binds.bin`, `controls.txt`).
4. **Install** `guitarrocktour2.vpk` with VitaShell.
5. **Options**: hold **Select + Start** in game to change screen size, filter, MSAA, rotation, V-Sync, CPU/GPU clock, button guide, iPhone profile, or button bindings (saved to `options.txt` and `controls.txt`).

## 🎮 Controls

| Input | Current / Planned Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Touch input for menus, frets, and strumming (up to 4 fingers) | ✅ Working |
| **Left Stick / D-Pad Left–Right** | `UIAccelerometer` tilt input | 🧪 Not confirmed |
| **Physical Buttons** (`CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`, `SELECT`, D-Pad, Rear Touch) | Mapped to on-screen touch coordinates via `controls.txt` (currently placeholder template labels) | 🟡 Needs calibration |
| **Select + Start** | Port options and button-remapping menu (game paused) | ✅ Working |

## 📋 Changelog (v0.1)

- **Mach-O loader & ObjC bootstrap**: the bundle has no `MainWindow.nib` → `UIApplicationMain` creates the `Framework` delegate directly, initializing `UIWindow`, `ScreenView`, and `EAGLContext` (`59,502` rebase words, `5,108` import slots, `309` global constructors, `20` game ObjC classes).
- **Darwin `swscanf` import**: `GuitarRockTour2` imports `swscanf`, which was missing in the shared C shim → added `swscanf` to `source/darwin.c`.
- **Landscape rotation**: the game calls `setStatusBarOrientation:1`, which caused `ui_status_portrait()` to force `gles_rotation()` to `0` and ignore `port_rotation` → removed `|| ui_status_portrait()` from `gles_rotation()` in `source/gles.c`.
- **Options menu & multi-touch**: extended the **Select + Start** overlay with `FPS / V-Sync`, `CPU / GPU clock` (`444/222` vs `333/166` MHz), `Button guide`, `iPhone profile`, `vglUseTripleBuffering(GL_TRUE)`, and 4-finger multi-touch (`MAX_REAL_FINGERS 4`).
- **Frame pacing & diagnostics**: `PORT_GL_DIAG` defaulted to `1`, triggering per-frame `glGetError()` checks, TGA frame captures, and synchronous touch logs → set `PORT_GL_DIAG 0` in `source/port_config.h`, defaulted `opt_btn_guide` to `0`, removed synchronous touch logging in `source/uikit.c`, and capped `sceKernelDelayThread` to `2 ms` during active rendering.

## ⚠️ Known Issues

- **Not yet verified on console**: full song gameplay, audio playback (`OpenAL` / `.mpc` track decoding), save persistence (`Documents/*.sav`), accelerometer tilt, and the post-log-004 rotation/performance changes.
- **Placeholder `controls.txt`**: currently still uses racing template labels (`Gas`, `Brake`, `Nitro`, `Pause`) and needs calibration to *Guitar Rock Tour 2*'s fret and strum touch zones.
- **Intro video (`Splash.mp4`)**: `MPMoviePlayerController` failed frame-buffer allocation (`0x80024302`, `1,048,576` bytes) in `logs/guitarrocktour2_004.log` and skipped cleanly (`0 frames`) to the menu.
- **Online features disabled**: StoreKit (`CStore` / `SKPaymentQueue`) is stubbed; DLC songs cannot be downloaded (base setlist only).
- **Harmless staging warning**: `UserSavedSettings.caf` is not an audio file; the `ffmpeg` warning during `tools/stage_data.sh` is harmless.

## 🐛 Reporting Bugs & Crashes

If you run into a crash, freeze, or graphical/audio glitch, please open an issue on [GitHub Issues](https://github.com/MetalSyntax/Guitar-Rock-Tour-2-iOS-vita/issues) with:

1. Your PS Vita / PS TV model, firmware/CFW version (e.g. Enso 3.60 / 3.65), and `kubridge` version.
2. Steps to reproduce the issue (which song, menu, or option triggered it).
3. The latest log file from `ux0:data/guitarrocktour2/logs/` (`guitarrocktour2_NNN.log`).
4. Any crash dump (`ux0:data/psp2core-*.psp2dmp`, including `GPUCRASH` dumps) if the system generated one.

---

Installation and build instructions: see [README.md](README.md).
