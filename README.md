<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Guitar Rock Tour 2 PS Vita Banner" width="700"><br>
  Guitar Rock Tour 2 · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Guitar Rock Tour 2 (Gameloft) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVGRT002-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Gameloft%20C%2B%2B%20%2F%20Irrlicht%201.4.2-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Boots%20%2F%20WIP%20%28v0.1%29-yellow.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-status--playability">Status &amp; Playability</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

An unofficial, native **iOS-to-PS Vita wrapper port** of *Guitar Rock Tour 2* (iOS v2.0.7, originally developed and published by **Gameloft**). There is no Android `.so` and no JNI here: this port ships its own **Mach-O loader** (`source/macho.c`) and **Objective-C runtime** (`source/objc.c`) that map the official armv6 iOS executable (`GuitarRockTour2`, from the decrypted v2.0.7 IPA) into PS Vita RAM at `MACHO_SLIDE = 0x98000000` and replace the Apple frameworks it uses (Foundation, UIKit, OpenGL ES 1.1, OpenAL/CoreAudio, MediaPlayer, StoreKit stubs) with native implementations on top of **vitaGL**, **OpenAL**, and the PS Vita system libraries.

The game itself runs on Gameloft's in-house C++ engine (GRT2 project, LZMA `.bar` packs) with **Irrlicht Engine 1.4.2**-derived rendering.

---

## 🎨 LiveArea

<table>
  <tr>
    <th align="center">Icon (<code>icon0.png</code>)</th>
    <th align="center">Startup (<code>startup.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/icon0.png" alt="Guitar Rock Tour 2 LiveArea Icon" width="128"></td>
    <td align="center"><img src="extras/livearea/startup.png" alt="Guitar Rock Tour 2 LiveArea Startup" width="280"></td>
  </tr>
  <tr>
    <th align="center">Background (<code>bg0.png</code>)</th>
    <th align="center">Banner (<code>pic0.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/bg0.png" alt="Guitar Rock Tour 2 LiveArea Background" width="420"></td>
    <td align="center"><img src="extras/livearea/pic0.png" alt="Guitar Rock Tour 2 LiveArea Banner" width="420"></td>
  </tr>
</table>

---

## 🎮 Status & Playability

**Status: Boots / WIP (v0.1)** — on physical PS Vita hardware (`logs/guitarrocktour2_004.log`), the Mach-O loader and Objective-C runtime boot the game through `UIApplicationMain` (`Framework` delegate), **Irrlicht Engine 1.4.2** initializes over **vitaGL**, UI sprites, bitmap fonts, track covers, and 3D menu assets load, frames render on screen, and the **Select + Start** options menu works. Full song gameplay, audio playback, saves, and `controls.txt` fret calibration are still pending console verification (see [Known Issues](#-known-issues)).

- [x] **Mach-O loader & ObjC runtime**: maps the armv6 image (`0x00001000`–`0x00375000` → `0x98001000`, `TEXT 0x2FC000` bytes, entry `0x0001B134`, `main()` at `0x0001CA44`) with `59,502` rebase words, `5,108` import slots (`391` symbols), `206` CFStrings, `309` global constructors, and `20` game ObjC classes (`Framework`, `ScreenView`). *Verified on console.*
- [x] **Graphics & UI loading**: Irrlicht Engine `1.4.2` initializes over **vitaGL** (OpenGL ES 1.1, `SOFTFP_ABI=1`), loads UI sprites (`Sprites/*.bdata`, PVRTC/BMP/PNG), bitmap fonts, track covers (`Tracks/*/cover.bmp`), and 3D menu assets (`Menu/*.bdae`), and renders frames (`450+` frames in log `004`) from a `320×480` drawable scaled to `960×544`. *Verified on console.*
- [x] **Touch & options menu**: front touchscreen events reach `ScreenView`, and **Select + Start** opens the live video/performance/remapping menu and saves settings to `ux0:data/guitarrocktour2/options.txt`. *Verified on console.*
- [ ] **Controls calibration & gameplay**: `ux0:data/guitarrocktour2/controls.txt` still contains placeholder racing labels from `tools/controls.example.txt` and has not been calibrated to the guitar fret/strum positions yet; full song gameplay is not verified on console.
- [ ] **Intro video (`Splash.mp4`)**: `MPMoviePlayerController` (`source/movie.c`) failed to allocate its frame buffer (`1,048,576` bytes, error `0x80024302`) in log `004` (`0 frames`) and skipped cleanly to the menu.
- [ ] **Audio**: `alcOpenDevice` opens and `SFX/sfx_01.mpc`–`04.mpc` / `Tracks/music_splash.mpc` are opened, but audible SFX/music playback and track decoding are not confirmed on console yet.
- [ ] **Saves**: `Documents/setting_data.sav` opened on launch (`data.sav` and `highscores.sav` were absent); save persistence across restarts is not confirmed on console yet.
- [ ] **Performance & stability**: diagnostic overhead (`PORT_GL_DIAG 0`, default `opt_btn_guide = 0`, 2 ms run-loop delay cap, removal of synchronous touch logging) was stripped after log `004` and still needs re-testing on hardware, along with a 30-minute stability run.

Architecture details and phase tracking live in [`PORTING_PLAN.md`](PORTING_PLAN.md) and [`port_progress.md`](port_progress.md).

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to menus | ✅ | Mach-O bootstrap, Irrlicht 1.4.2 init, sprite/font/cover loading, and rendered frames verified in `logs/guitarrocktour2_004.log` |
| Gameplay | 🧪 | Not verified through a full song yet |
| Graphics / renderer | 🟡 | vitaGL (GLES 1.1, `SOFTFP_ABI=1`); rotation fix (`gles_rotation()` ignoring `setStatusBarOrientation:1`) and `PORT_GL_DIAG 0` applied after log `004` and awaiting re-test |
| Audio & music | 🧪 | OpenAL device opens (`alcOpenDevice`) and `.mpc` files are opened; audio output not confirmed on console |
| Video / cutscenes | ❌ | `Splash.mp4` (`movie.c`) hit `0x80024302` allocating frame memory in log `004` and skipped (`0 frames`) |
| Touch screen | ✅ | Multi-touch (up to 4 simultaneous fingers) reaches `ScreenView` |
| Physical buttons | 🟡 | Button-to-touch bindings work (`controls.txt`), but `controls.txt` still holds template labels and needs guitar fret/strum calibration |
| Analog sticks / tilt | 🧪 | Left stick / D-pad left-right wired to `UIAccelerometer`; not confirmed on console |
| Port options menu | ✅ | **Select + Start** panel: screen size, filter, MSAA, rotation, FPS/V-Sync, CPU/GPU clock, button guide, iPhone profile, and button remapping |
| Save data | 🧪 | Mapped to `ux0:data/guitarrocktour2/Documents/`; persistence across restarts not confirmed on console |
| Native trophies | ➖ | Not implemented |
| Languages | 🧪 | System language detected (`es` in log `004`, loaded `lang_SP.bar`); full check pending |
| Performance | 🧪 | Frame-pacing optimizations (`PORT_GL_DIAG 0`, triple buffering, 444/222 MHz default clock) awaiting console benchmark |
| Online / IAP / ads | ❌ | StoreKit (`CStore` / `SKPaymentQueue`) is stubbed; DLC songs cannot be downloaded (base setlist only) |
| PS TV | 🧪 | Listed in platform target; no separate PS TV test recorded |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable`

---

## 🎯 Controls

The port supports direct front-touch input (up to 4 simultaneous fingers) plus configurable button-to-touch mappings in `ux0:data/guitarrocktour2/controls.txt` (in 480×320 landscape coordinates, origin top-left). Tilt (`UIAccelerometer`) is driven by the left analog stick and D-pad Left/Right.

> [!NOTE]
> `ux0_data/guitarrocktour2/controls.txt` (copied from `tools/controls.example.txt`) currently still contains placeholder racing action labels (`Gas (right pedal)`, `Brake (left pedal)`, `Nitro`, `Pause`) and has not yet been calibrated to *Guitar Rock Tour 2*'s fret and strum touch zones.

| Input | Current / Planned Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Touch input for menus, frets, and strumming (up to 4 fingers) | ✅ Working |
| **Left Stick / D-Pad Left–Right** | `UIAccelerometer` tilt input | 🧪 Not confirmed |
| **Physical Buttons** (`CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`, `SELECT`, D-Pad, Rear Touch) | Mapped to on-screen touch coordinates via `controls.txt` (currently placeholder template labels) | 🟡 Needs calibration |
| **Select + Start** | Opens the port options and button-remapping menu (game paused) | ✅ Working |

### `controls.txt` Format

Each line maps a Vita input (`CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`, `SELECT`, `UP`, `DOWN`, `LEFT`, `RIGHT`, `REAR_TL`, `REAR_TR`, `REAR_BL`, `REAR_BR`) to a touch coordinate in `480×320` landscape space:

```text
BUTTON x y Action Label
```

Up to 8 button bindings can be configured (plus an optional `STICK x y r` virtual touch pad). You can reassign which button triggers each entry from the **Select + Start** menu, or edit `ux0:data/guitarrocktour2/controls.txt` over FTP and restart the game.

### Options Menu (Select + Start)

Hold **Select + Start** in game. The game pauses behind the overlay panel. **Up/Down** moves between rows, **Left/Right** or **Cross** changes a value, and **Circle** or **Start** saves and closes.

| Row | Values | Notes |
| :--- | :--- | :--- |
| **Screen size** | ORIGINAL ASPECT · FULL SCREEN | Default: original aspect with side bars (`rotation=1`, 320×480 scaled to 960×544) |
| **Screen filter** | BILINEAR (SMOOTH) · SHARP BILINEAR | Default: sharp bilinear (`pixel` is only available when `PORT_2D=1`) |
| **Anti-aliasing (MSAA)** | OFF · 2X · 4X | Applied after restarting the game |
| **Rotation** | NONE · LANDSCAPE RIGHT · LANDSCAPE LEFT | Default: landscape right (`rotation=1`) |
| **FPS / V-Sync** | VSYNC (LOCKED) · UNCAPPED (FAST) | Default: V-Sync enabled (`vsync=1`) |
| **CPU / GPU clock** | 444/222 MHz (MAX) · 333/166 MHz (BALANCED) | Default: 444/222 MHz (`clock=0`) |
| **Button guide** | HIDDEN · SHOWN (VITA OVERLAY) | Default: hidden (`guide=0`); draws `controls.txt` overlay markers when shown |
| **iPhone profile** | IPHONE 2G · IPHONE 3G · IPOD TOUCH 2G · IPHONE 3GS · IPOD TOUCH 3G | Reported `hw.machine` (`iPhone2,1` default); applied after restart |
| **Controls** | Cycles Vita button assigned to each `controls.txt` entry | Saves updated `controls.txt` on exit |

Settings are saved to `ux0:data/guitarrocktour2/options.txt` (`filter`, `msaa`, `rotation`, `stretch`, `hud`, `vsync`, `clock`, `guide`, `steer`, `device`).

---

## 📋 Prerequisites

1. **CFW & Plugins**: PS Vita / PS TV on Custom Firmware (**Enso 3.60 / 3.65** recommended) with `kubridge` under `*KERNEL` in `ur0:tai/config.txt`:
   ```ini
   *KERNEL
   ur0:tai/kubridge.skprx
   ```
2. **Shader Compiler**: [`libshacccg.suprx`](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest) in `ur0:data/` (extract it with **ShaRKBR33D**).
3. **Game Files**: a legally obtained, **decrypted** copy of **Guitar Rock Tour 2 v2.0.7** for iOS (`cryptid 0`). Open the `.ipa` as a ZIP, extract `Payload/GuitarRockTour2.app/`, and run `tools/stage_data.sh` on a PC (see [Building from Source](#-building-from-source)) to generate `rebase.bin` and `binds.bin` from your executable.

---

## 📦 Installation

1. **Stage & copy data** to `ux0:data/guitarrocktour2/` on the Vita (`tools/stage_data.sh` followed by `python3 -I tools/deploy_data.py` or manual FTP copy):
   ```text
   ux0:data/guitarrocktour2/
   ├── game_app/      <- contents of Payload/GuitarRockTour2.app/ (executable, .bar packs, Sprites/, Tracks/, Splash.mp4)
   ├── rebase.bin     <- relocation table generated from GuitarRockTour2 (tools/ios_prep.py)
   ├── binds.bin      <- import bindings generated from GuitarRockTour2 (tools/ios_prep.py)
   ├── controls.txt   <- button -> touch mapping (editable without recompiling)
   ├── options.txt    <- created automatically by the Select + Start options menu
   ├── Documents/     <- created automatically — save games (mapped to iOS Documents/)
   └── logs/          <- created automatically — guitarrocktour2_NNN.log, one per run
   ```
2. **Install VPK**: install `guitarrocktour2.vpk` (Title ID `PSVGRT002`, version `01.00`) using **VitaShell**.
3. **Launch** *Guitar Rock Tour 2* from the LiveArea.

---

## 🐛 Known Issues

- **Early WIP / incomplete console validation**: only boot, Irrlicht 1.4.2 initialization, asset loading, menu frame rendering, and the Select + Start options panel have been verified on hardware (`logs/guitarrocktour2_004.log`). Song gameplay, audio playback, and save persistence across restarts are not yet confirmed on console.
- **`controls.txt` has placeholder labels**: `ux0_data/guitarrocktour2/controls.txt` still carries the racing template labels (`Gas`, `Brake`, `Nitro`, `Pause`) from `tools/controls.example.txt` and needs calibration for Guitar Rock Tour 2's frets and strumming zones.
- **Intro video (`Splash.mp4`) fails frame allocation**: in `logs/guitarrocktour2_004.log`, `MPMoviePlayerController` logged `0x80024302` (`1048576` bytes) and exited with `0 frames`, skipping straight to the menu.
- **Post-log-004 performance/rotation fixes untested on hardware**: `gles_rotation()` was fixed to stop forcing portrait when the game calls `setStatusBarOrientation:1`, and diagnostic overhead (`PORT_GL_DIAG 0`, default `opt_btn_guide = 0`, 2 ms run-loop delay cap) was disabled after log `004` and awaits a new console run.
- **Online / StoreKit DLC disabled**: `SKPaymentQueue` / `CStore` are stubbed; DLC songs cannot be downloaded (base setlist only).
- **Harmless staging warning**: `UserSavedSettings.caf` inside the bundle is not an audio file, so the `ffmpeg` warning printed during `tools/stage_data.sh` can be ignored.
- **Logs and crash dumps**: runtime logs are written to `ux0:data/guitarrocktour2/logs/guitarrocktour2_NNN.log`; system crash dumps (`.psp2dmp`) are written to `ux0:data/`.

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) (`$VITASDK`, softfp) with `vitashark`, `openal`, `vorbisfile`/`vorbis`/`ogg`, `freetype`, `png16`, `zlib`, `bzip2`, and `kubridge`. `vitaGL` is vendored in `vendor/vitaGL/` and built with `SOFTFP_ABI=1`.
- CMake 3.14+, Python 3, `ffmpeg` (for `tools/stage_data.sh`).
- The decrypted `Payload/GuitarRockTour2.app` folder linked as `game_app` in the repository root (never committed).

### Compilation Commands

```bash
git clone https://github.com/MetalSyntax/Guitar-Rock-Tour-2-iOS-vita.git
cd Guitar-Rock-Tour-2-iOS-vita
ln -s /path/to/Payload/GuitarRockTour2.app game_app

# Stage ux0_data/guitarrocktour2/ (copies bundle, generates rebase.bin & binds.bin)
tools/stage_data.sh

# Build eboot.bin and build/guitarrocktour2.vpk
export VITASDK=$HOME/vitasdk
cmake -S . -B build
cmake --build build
```

### Deploy & Debug (over VitaShell FTP)

```bash
python3 -I tools/deploy_data.py          # upload ux0_data/guitarrocktour2/ to ux0:data/guitarrocktour2/
python3 -I tools/deploy_data.py --logs   # download logs and .psp2dmp crash dumps into ./logs/
```

A crash PC in `0x98xxxxxx` minus `0x98000000` is the Mach-O address in `GuitarRockTour2`; look up symbols and PIC loads with `python3 -I tools/annotate.py ux0_data/guitarrocktour2/game_app/GuitarRockTour2 <symbol>`. A data abort below `0x02000000` indicates a missed rebase entry (check `ux0_data/guitarrocktour2/report.txt`). Architecture and progress notes: [`PORTING_PLAN.md`](PORTING_PLAN.md) and [`port_progress.md`](port_progress.md).

---

## 📁 Project Structure

- `source/`: Mach-O loader (`macho.c`), ARM/Thumb trampolines (`asm.S`), Darwin/C++ shims (`darwin.c`, `darwin_printf.c`, `cxx_imports.c`, `imports.c`), Objective-C/Foundation/UIKit/iOS5 runtime (`objc.c`, `foundation.c`, `uikit.c`, `ios5.c`), vitaGL renderer (`gles.c`, `vitagl_no_splash.c`), OpenAL/CoreAudio (`openal.c`, `audio.c`, `coreaudio.c`), CoreText/font (`coretext.c`, `font8x8.c`), video (`movie.c`), input & options (`input.c`, `options.c`), CgBI PNG (`cgbi.c`), logger (`log.c`), and game config/patches (`port_config.h`, `patch.c`).
- `tools/`: `stage_data.sh`, `ios_prep.py`, `macho_prep.py`, `nib_prep.py`, `gen_cxx.py`, `deploy_data.py`, `annotate.py`, `cgbi_check.py`, `printf_check.py`, `sync_runtime.sh`, `controls.example.txt`.
- `vendor/vitaGL/`: vendored vitaGL built with `SOFTFP_ABI=1`.
- `extras/livearea/`: LiveArea icon, banner, background, startup image, and template.
- `docs/macho_report.txt`: initial Mach-O analysis report.
- `game_app/`: local symlink to the decrypted `GuitarRockTour2.app` (never committed).

---

## 📜 Disclaimer

**Guitar Rock Tour 2** is a registered trademark of **Gameloft**. The work presented in this repository is unofficial and is not produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not promote or condone piracy in any way. To play, you must provide your own legally obtained, **decrypted** copy of the iOS `.ipa`.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Guitar Rock Tour 2** is intellectual property of **Gameloft**.
- **MetalSyntax**: PS Vita port ([Guitar-Rock-Tour-2-iOS-vita](https://github.com/MetalSyntax/Guitar-Rock-Tour-2-iOS-vita)).
- **vitaGL** graphics library by [Rinnegatamante](https://github.com/Rinnegatamante/vitaGL).
- **kubridge** plugin by [Bythos](https://github.com/bythos14/kubridge).
- **OpenAL**, **libvorbis**, **libogg**, **FreeType**, **libpng**, **zlib**, and **bzip2** projects.
- The shared **iOS Mach-O loader** and Objective-C runtime originate from [`ios-loader-boilerplate`](https://github.com/MetalSyntax/ios-loader-boilerplate) and the sibling PS Vita iOS ports.
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

This repository does not currently include a `LICENSE` file; the shared Mach-O loader and Objective-C runtime code come from the PS Vita iOS-loader projects. The game, its assets, and its executable remain the property of **Gameloft** and are not distributed with this project.

---

## 🐛 Reporting Bugs & Crashes

If you run into a crash, freeze, or graphical/audio glitch, please open an issue on [GitHub Issues](https://github.com/MetalSyntax/Guitar-Rock-Tour-2-iOS-vita/issues) with:

1. Your PS Vita / PS TV model, firmware/CFW version (e.g. Enso 3.60 / 3.65), and `kubridge` version.
2. Steps to reproduce the issue (which song, menu, or option triggered it).
3. The latest log file from `ux0:data/guitarrocktour2/logs/` (`guitarrocktour2_NNN.log`).
4. Any crash dump (`ux0:data/psp2core-*.psp2dmp`, including `GPUCRASH` dumps) if the system generated one.

