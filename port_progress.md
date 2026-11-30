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

## 2026-11-29 — Menú de extras (`SELECT + START`) y análisis de renderizado

### Hecho
- **Menú de extras `SELECT + START` (`source/options.h`, `source/options.c`, `source/input.h`, `source/input.c`, `source/uikit.c`, `source/gles.c`)**: añadidos **FPS / V-Sync**, **CPU / GPU clock** (`444/222 MHz` vs `333/166 MHz` con `scePowerSet*`), **Button guide** en pantalla (`draw_button_guide()` alineado a las coordenadas lógicas de `controls.txt`), `vglUseTripleBuffering(GL_TRUE)` y soporte para **4 dedos simultáneos** (`MAX_REAL_FINGERS 4`, `MAX_TOUCH 14`).
- **Rotación fija (`logs/guitarrocktour2_004.log`, `source/gles.c`)**: confirmado en el log `004` que el juego llama `setStatusBarOrientation:1`, lo que hacía que `ui_status_portrait()` forzara `gles_rotation()` a `0` ignorando `port_rotation`. Se quitó `|| ui_status_portrait()` de `gles_rotation()` igual que en GRT1.
- **Análisis de renderizado (`logs/guitarrocktour2_003.log`, `source/gles.c`)**: confirmado que GRT2 funciona completamente usando un motor 2D por lotes (`glDrawElements(GL_TRIANGLES)` con stride 20, `GL_COLOR_ARRAY`, `GL_ALPHA_TEST=1` y `GL_COMBINE`), distinto al de GRT1 (`Sprite::PaintIn3D` con `glDrawArrays`).

### Pendiente
- Compilar (`cmake --build build -j4`) y probar la rotación corregida, el menú de extras y la guía visual de botones en consola.

## 2026-11-30 — Retiro de cuadros de diagnóstico y optimización de rendimiento

### Hecho
- **Cuadros de diagnóstico eliminados (`source/options.c`, `source/gles.c`)**: desactivada la llamada a `draw_button_guide()` en `gles_present()` y cambiado el valor por defecto `opt_btn_guide = 0` para que no se dibujen los recuadros de colores sobre la pantalla ni con configuraciones previas en `options.txt`.
- **Desactivación de diagnóstico GL y capturas (`source/port_config.h`, `source/gles.c`)**: añadido `#define PORT_GL_DIAG 0` en `port_config.h` (antes heredaba `1` por defecto en `gles.c`, ejecutando `glGetError()` en `chk()`, capturas `frame_N.tga` de 600 KB y trazas automáticas en el frame 450) y protegidos bajo `#if PORT_GL_DIAG` los logs y `glGetError()` de `g_glTexImage2D` y `g_glCompressedTexImage2D`.
- **Eliminación de I/O síncrono táctil y mejora de V-Sync (`source/uikit.c`)**: eliminado el log síncrono `l_info("toque dedo ...")` en `ui_touch_event()` y limitada la espera de `sceKernelDelayThread` en `ui_runloop_tick()` a un máximo de `2 ms` (`0.002` s) durante renderizado activo (`last_present_us` reciente) para evitar pérdidas de V-Blank y pausas irregulares.

### Pendiente
- Compilar (`cmake --build build -j4`), reinstalar VPK y validar fluidez en consola.

## 2026-11-30 — Corrección de `GPUCRASH` (SGX543)

### Diagnóstico (`guitarrocktour2_006.log` y `guitarrocktour2-psp2core-1796057816-GPUCRASH.psp2dmp`)
- Idéntico fallo de hardware SGX543 (`appmgr_aborthandler.c(793) render gpu crash`, registros `0x412c=0x20000000`, `0x4130=0x00004000`, `0x4150=0x50505050`) que en GRT1 al saturarse la cola GPU (`swap 4.1–4.2 ms`) con `vglUseTripleBuffering(GL_TRUE)` tras desactivar `PORT_GL_DIAG` y limitar `wait` a `2 ms` (además de presión de memoria contigua observada en `movie: 0x80024302`).

### Corrección aplicada
- **`CMakeLists.txt`**: añadido `SINGLE_THREADED_GC=1` a `VITAGL_MAKE_FLAGS_STR` para sincronizar el recolector de basura de `vitaGL` con el hilo principal y eliminar la data race de `gc_thread` sobre `frame_purge_list`/`frame_purge_idx`/`frame_elem_purge_idx` en transiciones de menú/canción.
- **`vendor/vitaGL/source/utils/gpu_utils.h`**: en `gpu_free_texture()`, restablecido `tex->gxm_tex = texture_slots[0].gxm_tex` tras liberar los datos para evitar punteros colgantes en texturas `TEX_UNUSED`.
- **`vendor/vitaGL/source/ffp.c`**: en `_glDrawArrays_FixedFunctionIMPL`, `_glMultiDrawArrays_FixedFunctionIMPL`, `_glDrawElements_FixedFunctionIMPL` y `glEnd()`, añadida la guarda `if (tex->status != TEX_VALID) tex = &texture_slots[0];` antes de `sceGxmSetFragmentTexture()`.
- **`source/gles.c` (`gles_init`, VBOs, guardas)**: mantenido `vglUseTripleBuffering(GL_FALSE)`, añadidas validaciones de VBO, guardas `count <= 0` / `(!idx && !bound_element_buffer)` en `g_glDrawArrays`/`g_glDrawElements`, `w <= 0 || h <= 0` en `g_glTexImage2D`/`g_glCompressedTexImage2D` (necesarias bajo `NO_DEBUG=1`), y corregido el orden de `glActiveTexture(GL_TEXTURE0)` antes de consultar `GL_TEXTURE_2D` en `gles_present()`.
- **`source/uikit.c` (`ui_runloop_tick`)**: eliminado el límite artificial `wait > 0.002`.

### Pendiente
- Compilar (`cmake --build build -j4`), reinstalar VPK y probar en consola.
