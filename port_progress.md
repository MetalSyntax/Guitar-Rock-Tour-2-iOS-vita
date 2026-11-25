# Guitar Rock Tour 2 — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/Guitar Rock Tour 2_v.2.0.7.ipa" --name "Guitar Rock Tour 2" --titleid PSVGRT002 --slug guitarrocktour2 --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `GuitarRockTour2`: armv6, **ARM**, `__symbolstub1` (SDK 3.x), 15856 symbols, cryptid 0. MinimumOSVersion 3.1.2.
- Motor: Gameloft in-house C++ (GRT2 project: `CGame`, `CGameState_*`, LZMA `.bar` packs) with Irrlicht-derived scene code (Gameloft "Glitch" lineage; Irrlicht strings present). ObjC: `Framework` (delegate), `ScreenView`, StoreKit DLC (`CStore`, `CDownload`), IGP catalog.
- Arranque: No MainWindow nib: `UIApplicationMain` with delegate class `Framework`, which builds its own window and `ScreenView`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **59462** palabras, `binds.bin` **5108** slots / 391 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 95.9%; 3383 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Maestra: se agregó `swscanf` a `darwin.c` (lo importa este juego).
- Audio: OpenAL (`alGenSources`) with game-side decoding of the track packs (`MusicTracks.bar`/`DrumsTracks.bar`-style data).
- Video: `Splash.mp4` via `MPMoviePlayerController` → `movie.c`.
- Controles: Touch (frets/strum) + `UIAccelerometer` → left stick; calibrate fret positions in `controls.txt`.
- Rotación del drawable: 1 (Info.plist has no orientation; landscape — verify on console)
- Build OK: `psvita-toolkit build --preset debug` → `build/guitarrocktour2.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/guitarrocktour2/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/guitarrocktour2.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/guitarrocktour2/` → `ux0:data/guitarrocktour2/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/guitarrocktour2_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/guitarrocktour2/controls.txt` por FTP.

### Riesgos conocidos
- StoreKit DLC songs (`CStore`) will not download: base setlist only.
- `UserSavedSettings.caf` in the bundle is not audio (ffmpeg warning is harmless).
- Bundle contains cracker junk (`most_uniQue`).
