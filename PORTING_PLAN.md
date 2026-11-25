# Guitar Rock Tour 2 (iOS) → PS Vita

> Port plan (psvita-toolkit `init --ipa`, 2026-11-24). Source: iOS IPA, 32-bit Mach-O, loaded on the Vita by
> our own Mach-O loader + Objective-C runtime shared by the iOS ports (master copy in
> `Asphalt-Audi-RS3-iOS-vita/source`, synced with `tools/sync_runtime.sh`).
>
> **For AI agents:** source of truth for this port. Tick `[x]` for console items only with evidence
> (log line, dump, commit). Never record an engine fact without symbol/disassembly evidence. Keep in English.
> This is NOT an Android port: no `.so`, no JNI. One console bug per run, guided by `logs/guitarrocktour2_NNN.log`.
> Never Vita3K / hosttest: real console only.

## 0. Game

| | |
|---|---|
| IPA | `Guitar Rock Tour 2_v.2.0.7.ipa` (v2.0.7, MinimumOSVersion 3.1.2) |
| Executable | `GuitarRockTour2` — armv6, **ARM**, `__symbolstub1` (SDK 3.x), 15856 symbols, FairPlay cryptid 0 |
| TITLEID / slug | `PSVGRT002` / `guitarrocktour2` |
| Engine | Gameloft in-house C++ (GRT2 project: `CGame`, `CGameState_*`, LZMA `.bar` packs) with Irrlicht-derived scene code (Gameloft "Glitch" lineage; Irrlicht strings present). ObjC: `Framework` (delegate), `ScreenView`, StoreKit DLC (`CStore`, `CDownload`), IGP catalog. |
| Boot path | No MainWindow nib: `UIApplicationMain` with delegate class `Framework`, which builds its own window and `ScreenView`. |
| Audio | OpenAL (`alGenSources`) with game-side decoding of the track packs (`MusicTracks.bar`/`DrumsTracks.bar`-style data). |
| Video | `Splash.mp4` via `MPMoviePlayerController` → `movie.c`. |
| Controls | Touch (frets/strum) + `UIAccelerometer` → left stick; calibrate fret positions in `controls.txt`. |
| Drawable rotation | 1 (Info.plist has no orientation; landscape — verify on console) |

## 1. Architecture

Same runtime as the other iOS ports (see `Asphalt-Audi-RS3-iOS-vita/PORTING_PLAN.md` §1): `tools/ios_prep.py`
(Mach-O analysis → `rebase.bin` + `binds.bin`), `source/macho.c` (maps segments at `vmaddr + 0x98000000`),
`asm.S` (`call_guest*`, `objc_msgSend*`), `objc.c`, `foundation.c`, `uikit.c`, `gles.c` (GLES1/2 → vitaGL),
`openal.c`, `audio.c` (AudioFile/AudioQueue over `.ogg`), `coreaudio.c` (RemoteIO + AUGraph mixer),
`ios5.c`, `darwin.c`, `movie.c`, `options.c` (SELECT+START menu). Per-game files: `source/port_config.h`, `source/patch.c`.

## 2. Phases

### Phase 1: Repo, tools, inventory — DONE (2026-11-24)
- [x] `psvita-toolkit init --ipa` (scaffold commit), `.gitignore` anti-DMCA (+ `/decompiled/`, `binds.bin`).
- [x] Executable decrypted (cryptid 0); arch and engine identified (section 0).
- [x] `decompiled/macho/` dumps (frameworks, ObjC classes, symbols, imports).
- [x] `tools/ios_prep.py`: `rebase.bin` 59462 words, `binds.bin` 5108 slots / 391 symbols (clásico sin relocs (heurístico + estructural)). `__text` coverage 95.9%, 22865 code literals, 1400 jump-table words, 3383 rejected candidates (`DUDA` in `report.txt`).
- [x] Import coverage: every import resolves to an implementation, an auto-generated empty class, a synthesized NSString constant, or a logged `unimpl` stub.

### Phase 2: Loader + runtime + build — DONE (2026-11-24, offline)
- [x] Runtime synced from the master; `psvita-toolkit build --preset debug` → `build/guitarrocktour2.vpk`.
- [x] `tools/stage_data.sh` → `ux0_data/guitarrocktour2/` (bundle, tables, nib, controls, music `.ogg`).
- [x] `tools/deploy_data.py` (FTP, IP 192.168.3.15) ready.

### Phase 3: First console boot (GATE: log reaches the delegate) — CONSOLE
- [ ] Install VPK + `python3 -I tools/deploy_data.py`; run; pull logs with `--logs`.
- [ ] Log shows `Mach-O: imagen ...`, `rebase`, `binds`, `objc: N clases del juego`, `inicializadores`.
- [ ] `main() del juego` → `UIApplicationMain(...)` → delegate → `applicationDidFinishLaunching: volvió`.
- [ ] Crash before that → PC − 0x98000000 in `otool -tV`; data address < 0x02000000 = **missed rebase** (section 3).

### Phase 4: Graphics (GATE: first frame) — CONSOLE
- [ ] `renderbufferStorage:fromDrawable:` and periodic `vivo: N frames` in the log.
- [ ] Orientation correct (SELECT+START menu → rotation; then hard-code `PORT_ROTATION`).
- [ ] Textures (PVRTC / PNG-CgBI) and geometry correct.

### Phase 5: Input — CONSOLE
- [ ] Touch reaches `touchesBegan/Moved/Ended`; `controls.txt` calibrated; accelerometer axis/sign if used.

### Phase 6: Audio / video — CONSOLE
- [ ] SFX and music audible and looping; intro videos skipped or played without hanging.

### Phase 7: Saves, language, stability — CONSOLE
- [ ] Saves in `ux0:data/guitarrocktour2/Documents` survive restarts; Vita language picked; 30-min session without crash.

### Phase 8: Release
- [ ] LiveArea assets, README (psvita-readme skill), release VPK.

## 3. Crash triage (iOS specifics)

1. `python3 -I tools/deploy_data.py --logs` → newest `logs/guitarrocktour2_NNN.log` (+ `.psp2dmp`).
2. PC ≥ 0x98000000 → game code at PC − 0x98000000 (`otool -tV ux0_data/guitarrocktour2/game_app/GuitarRockTour2`).
3. Data abort at an address < 0x02000000 → pointer **not** rebased: find it in `ux0_data/guitarrocktour2/report.txt` (`DUDA`), fix the rule in `tools/ios_prep.py` (master first), re-run `tools/stage_data.sh`, redeploy `rebase.bin`.
4. Garbage ≈ 0x98xxxxxx where a number was expected → false-positive rebase.
5. `objc: -[X sel] sin implementar` / `unimpl: _foo` → implement in the master runtime and `tools/sync_runtime.sh`.

## 4. Known risks
- StoreKit DLC songs (`CStore`) will not download: base setlist only.
- `UserSavedSettings.caf` in the bundle is not audio (ffmpeg warning is harmless).
- Bundle contains cracker junk (`most_uniQue`).
