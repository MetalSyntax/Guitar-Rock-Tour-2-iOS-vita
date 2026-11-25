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
  <img src="https://img.shields.io/badge/Engine-Gameloft%20in--house%20C%2B%2B-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Untested%20on%20console-lightgrey.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

**Guitar Rock Tour 2** (Gameloft) is the iOS rhythm game, here ported from the decrypted iOS executable
`GuitarRockTour2` (ARM, `cryptid 0`) in the `Guitar Rock Tour 2_v.2.0.7.ipa` package (MinimumOSVersion 3.1.2).

There is no ELF, JNI or Java here. The port uses its own **Mach-O loader** (`source/macho.c`) that maps the executable
at `MACHO_SLIDE = 0x98000000` and applies the relocation table `rebase.bin` and the import bindings `binds.bin`. The
Apple frameworks it uses (UIKit, Foundation, OpenGL ES, OpenAL, MediaPlayer, StoreKit) are replaced by native shims:
GLES goes to a vitaGL build with the softfp ABI, audio goes to OpenAL and `sceAudioOut`, and the intro video goes to
`movie.c`.

The game's scene code is Gameloft's in-house C++ engine (GRT2 project, LZMA `.bar` packs) with Irrlicht-derived scene code.

---

## 🎮 Status & Playability

**Status: Untested on console (v2.0.7)** — the loader, the Objective-C bootstrap, the build and the data staging are in
place, and the VPK builds. The first run on a real PS Vita has not been recorded yet, so nothing is marked as verified
on hardware.

- [x] **Binary and data staging**: IPA initialised with `psvita-toolkit init --ipa`, `cryptid 0` checked, `rebase.bin` (59,462 words) and `binds.bin` (5,108 slots / 391 symbols) generated.
- [x] **Imports**: all imports resolve (implemented, auto-generated empty class, synthesised `NSString`, or an `unimpl` stub that logs itself).
- [x] **Boot path**: no `MainWindow` nib; `UIApplicationMain` with the delegate class `Framework`, which builds its own window and `ScreenView`.
- [x] **Build**: `psvita-toolkit build --preset debug` produces `build/guitarrocktour2.vpk`.
- [ ] **Boot and gameplay on console**: first run, colours, rotation (`rotation=1` assumed from the missing orientation in `Info.plist`) and the frame rate still to be checked.
- [ ] **Touch and tilt input on console**: fret / strum touch zones and the accelerometer-to-stick mapping need calibration (`controls.txt`).
- [ ] **Audio on console**: OpenAL output and the game-side decoding of the track packs.
- [ ] **Saves and language on console**: saves in `Documents/` surviving restarts and the Vita language selection (Phase 7 of the plan).
- [ ] **Stability**: a 30-minute session without a crash.

### 🗺️ Port progress

The state of each phase is in [`port_progress.md`](port_progress.md) and the full plan in [`PORTING_PLAN.md`](PORTING_PLAN.md).
Each console run starts from the logs in `logs/guitarrocktour2_NNN.log` (and the `.psp2dmp` if it crashes).

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | 🧪 | Boot path implemented; not yet run on a console |
| Graphics / renderer | 🧪 | vitaGL (softfp) with landscape rotation; on-screen check pending |
| Audio & music | 🧪 | OpenAL, with game-side decoding of the track packs |
| Video / cutscenes | 🧪 | `Splash.mp4` through `movie.c` (MPMoviePlayerController shim); not yet verified |
| Physical buttons | 🧪 | Mapped through `ux0:data/guitarrocktour2/controls.txt`; calibration pending |
| Analog sticks / camera | 🧪 | Tilt (`UIAccelerometer`) drives the left stick; `steer` option selects the input |
| Touch screen | 🧪 | Frets and strumming are touch zones; calibration pending |
| Button remapping / port menu | 🧪 | SELECT + START panel: filter, MSAA, rotation, stretch, HUD, steering, device, remapping |
| Save data | 🧪 | Saves in `ux0:data/guitarrocktour2/Documents`; survival across restarts pending |
| Native trophies | ➖ | ❔ <!-- TODO: not documented in the repo --> |
| Languages | 🧪 | Vita language selection pending (Phase 7) |
| Performance | 🧪 | No frame-rate measurements recorded yet |
| Online / IAP / ads | ❌ | StoreKit DLC songs will not download; only the base setlist is available |
| PS TV | 🧪 | Not tested yet |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

Input is touch-first: the frets and strum are touch zones, and the device tilt drives the left stick.

- **Touch**: frets and strumming. Their positions are calibrated in `controls.txt`.
- **Tilt** (`UIAccelerometer`): left stick. The `steer` option chooses tilt, touch-side steering or stick / D-pad only.
- **SELECT + START**: opens the options panel (game paused). Settings are saved to `options.txt`.

### `controls.txt`

Each line is `BUTTON x y action`, in 480×320 landscape coordinates (what you see on screen). Edit it by hand, over FTP, or
from the SELECT + START panel. Buttons: `CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`,
`SELECT`, `UP`, `DOWN`, `LEFT`, `RIGHT`. The left stick and the D-pad left / right act as tilt.

`tools/controls.example.txt` is the template for this file. <!-- TODO: its action labels do not match this game; replace them with the guitar actions once the mapping is checked on console. -->

---

## 📋 Prerequisites

1. PS Vita / PS TV on Custom Firmware (**Enso 3.60 / 3.65** recommended) with `kubridge` under `*KERNEL` in `ur0:tai/config.txt`.
2. [**libshacccg.suprx**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest) in `ur0:data/` (extract it with **ShaRKBR33D**).
3. A legally obtained, **decrypted** copy of **Guitar Rock Tour 2 v2.0.7** for iOS (`cryptid 0`).

---

## 📦 Installation

1. Install `guitarrocktour2.vpk` with **VitaShell**.
2. Stage the game data on a PC with `tools/stage_data.sh` from this repository. It produces `ux0_data/guitarrocktour2/`, including `rebase.bin` and `binds.bin`.
3. Copy `ux0_data/guitarrocktour2/` to `ux0:data/guitarrocktour2/` (`python3 -I tools/deploy_data.py` over FTP, or `psvita-toolkit deploy --data`).
4. Launch the game from the LiveArea.

### Final File Structure in `ux0:data/guitarrocktour2/`

```text
ux0:data/guitarrocktour2/
├── Guitar Rock Tour 2.app/  <- the extracted iOS bundle (assets, .bar packs, Splash.mp4, plists)
├── rebase.bin               <- relocation table (tools/ios_prep.py)
├── binds.bin                <- import bindings (tools/ios_prep.py)
├── controls.txt             <- touch / button layout (see Controls)
├── options.txt              <- port options (created from the SELECT + START panel)
├── Documents/               <- save games (mapped to the iOS Documents/ folder)
└── logs/                    <- runtime logs (guitarrocktour2_NNN.log)
```

---

### ⚙️ Options

Options are saved in `ux0:data/guitarrocktour2/options.txt` (one `key=value` per line, editable by hand). They are also set
from the SELECT + START panel.

| Key | Values | Meaning |
| :--- | :--- | :--- |
| `filter` | `bilinear` / `sharp` / `pixel` | Screen filter. `pixel` only works with the 2D port setting |
| `msaa` | `0` / `2` / `4` | Anti-aliasing; applied on the next launch |
| `rotation` | `0` / `1` / `2` | `0` no rotation, `1` landscape-right, `2` landscape-left |
| `stretch` | `0` / `1` | `1` fills the full screen |
| `hud` | `0` / `1` | `1` hides the game's touch controls during play (they still respond to touch) |
| `steer` | `0` / `1` / `2` | `0` tilt + touch on the sides, `1` tilt only, `2` touch on the sides only (stick / D-pad) |
| `device` | e.g. `iPhone2,1` | Device model the game reports (`hw.machine`); picks texture and effect quality; applied on the next launch |

---

## 🐛 Known Issues

- **Nothing has run on a PS Vita yet**: every hardware item in the Status checklist is open.
- **Store content**: StoreKit DLC songs (`CStore`) will not download. Only the base setlist is available.
- **Rotation**: the iOS `Info.plist` has no orientation setting; landscape rotation `1` is the assumed default and must be checked on console.
- **Intro video**: `Splash.mp4` is played through the MPMoviePlayerController shim (`movie.c`); the playback path is untested.
- `UserSavedSettings.caf` in the bundle is not audio; the ffmpeg warning it causes during staging is harmless.
- **Logs and crash dumps**: logs are written to `ux0:data/guitarrocktour2/logs/`. Crash dumps are written by the system to `ux0:data/`.

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) (`$VITASDK`) with `kubridge`, `pthread` and the vendored vitaGL (softfp).
- CMake 3.14+, Python 3, `ffmpeg` (used by the staging step).
- The decrypted `Guitar Rock Tour 2.app` folder, linked as `game_app` in the repo root (never committed).

### Build Steps

```bash
ln -s "/path/to/Payload/Guitar Rock Tour 2.app" game_app   # decrypted bundle, never committed
tools/stage_data.sh                                          # stages ux0_data/guitarrocktour2/
cmake -B build
cmake --build build
```

This produces `build/guitarrocktour2.vpk`. The development workflow uses `psvita-port-toolkit` (`psvita-toolkit build`,
`psvita-toolkit deploy --vpk`), which is kept outside this repository. Use real console runs only (no emulator).

## 📁 Project Structure

- `source/macho.c`: Mach-O parsing, segment mapping, rebase and import binding.
- `source/asm.S`: guest-call trampolines and stack alignment.
- `source/darwin.c`, `source/darwin_printf.c`, `source/cxx_imports.c`: Darwin libc / libgcc / pthread shims, printf and C++ imports.
- `source/objc.c`, `source/foundation.c`, `source/uikit.c`, `source/ios5.c`: Objective-C runtime and the Foundation / UIKit calls the game uses.
- `source/gles.c`, `source/vitagl_no_splash.c`: OpenGL ES on top of vitaGL.
- `source/audio.c`, `source/openal.c`, `source/coreaudio.c`: audio output to OpenAL and `sceAudioOut`.
- `source/coretext.c`, `source/font8x8.c`: text rendering.
- `source/movie.c`: intro video playback.
- `source/input.c`, `source/options.c`: touch / button / tilt input and the options panel.
- `source/cgbi.c`: CgBI PNG decoding.
- `source/log.c`: rotating file logger.
- `source/patch.c`: game-specific patches and redirections.
- `tools/`: `ios_prep.py`, `macho_prep.py`, `nib_prep.py`, `gen_cxx.py`, `stage_data.sh`, `deploy_data.py`, `annotate.py`, `cgbi_check.py`, `printf_check.py`, `sync_runtime.sh`, `controls.example.txt`.
- `docs/macho_report.txt`: rebase report.
- `extras/livearea/`: LiveArea assets.
- `PORTING_PLAN.md` / `port_progress.md`: plan and progress log.

---

## 📜 Disclaimer

**Guitar Rock Tour 2** is a trademark of **Gameloft**. The work presented in this repository is unofficial and is not
produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not
promote or condone piracy in any way. To play, you must provide your own legally obtained, **decrypted** copy of the iOS `.ipa`.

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

- **Gameloft**: original developer of Guitar Rock Tour 2.
- **MetalSyntax**: this port.
- The Mach-O loader and Objective-C runtime are shared with the other iOS ports (synced with `tools/sync_runtime.sh`).
- **Rinnegatamante**: [vitaGL](https://github.com/Rinnegatamante/vitaGL).
- **bythos**: [kubridge](https://github.com/bythos14/kubridge).
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

<!-- TODO: the repository has no LICENSE file. Add the loader's license and its text before publishing. -->

The game, its assets and its `.ipa` remain the property of Gameloft and are not distributed with this project.
