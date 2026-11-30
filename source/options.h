#pragma once
// Opciones de video del port (menú SELECT+START, guardadas en DATA_PATH options.txt).

enum { FILTER_BILINEAR, FILTER_SHARP, FILTER_PIXEL };
extern int opt_filter;      // escalado del drawable a la pantalla
extern int opt_msaa;        // 0 = off, 2 = 2x, 4 = 4x (se aplica al reiniciar: vitaGL lo fija en vglInit)
extern int opt_msaa_active; // el valor con que arrancó vitaGL
extern int opt_stretch;     // 1 = pantalla completa (960x544), 0 = aspecto original con barras
extern int opt_hud_hidden;  // 1 = pedales/nitro/pausa del juego sin dibujar en carrera (gles.c PORT_HUD_ZONES)
extern int opt_vsync;       // 1 = V-Sync activo, 0 = sin límite (más FPS)
extern int opt_clock;       // 0 = 444/222 MHz (MAX), 1 = 333/166 MHz (BALANCED)
extern int opt_btn_guide;   // 1 = guía visual de botones en pantalla (controls.txt), 0 = oculta
enum { STEER_BOTH, STEER_TILT, STEER_TOUCH };
extern int opt_steer;       // stick/cruceta: acelerómetro y/o toque en la mitad izquierda/derecha (control D)
const char *options_machine(void); // hw.machine (darwin.c sysctl), perfil de iPhone elegido al arrancar

void options_load(void);              // antes de vglInitExtended
void options_apply_clock(void);       // aplica relojes CPU/GPU según opt_clock
int options_msaa_mode(void);          // SceGxmMultisampleMode para vglInitExtended
void options_open(void);              // input.c: SELECT+START
int options_pending(void);
int options_active(void);             // menú abierto (el watchdog de uikit.c no cuenta ese tiempo)
void options_run(void (*draw_game)(void)); // gles_present: bucle modal con el juego en pausa detrás
