#pragma once
// Configuración propia de este juego (el resto de source/ es común a los ports iOS; maestra: Asphalt-Audi-RS3-iOS-vita).
#define PORT_NAME "Guitar Rock Tour 2"
#define PORT_SLUG "guitarrocktour2"
#define PORT_EXEC "GuitarRockTour2"     // CFBundleExecutable
#define PORT_ROTATION 1                // Info.plist sin orientación; juego horizontal (verificar en consola)
#define PORT_2D 0
#define PORT_STRETCH 0
#define PORT_SYSTEM_VERSION "3.1.3"    // MinimumOSVersion 3.1.2
#define PORT_DEVICE_MACHINE "iPhone2,1"
#define GLES_POOL_MB 16
#define PORT_ACCEL_FROM_STICK 1        // UIAccelerometer importado (¿star power inclinando?)
#define PORT_SCREEN_W 320
#define PORT_SCREEN_H 480
#define PORT_SCREEN_SCALE 1.0f
#define PORT_GL_DIAG 0                 // 0 = sin capturas TGA ni trazas de frame (mejor rendimiento)
