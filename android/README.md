# TamaPoke Android (port en progreso)

Objetivo: portar el fork Mu-Muu/TamaPoke (ESP32/Arduino) a una app Android
manteniendo el comportamiento del juego.

## Estado actual (scaffold)

- Proyecto Gradle + NDK (`app/src/main/cpp`) creado.
- Shim de compatibilidad Arduino: `Arduino.h/.cpp`, `Preferences` (persistencia en fichero), `Arduino_GFX_Library` (rasterizador RGB565 software con la API usada por el firmware).
- Puente JNI + `SurfaceView` que muestra el framebuffer 466x466.
- `android_app.cpp` inicializa el `Pet` real (`pet.cpp`) y dibuja una pantalla de estado placeholder con datos reales (nombre, barras, nivel, edad).

## Qué falta para "funcionamiento tal cual"

La lógica del juego está en C++ (`pet.cpp`, `farm.cpp`, `chess.cpp`, `guest.cpp`, etc.) y es la parte más portable.
La mayor parte del trabajo pendiente está en la **UI/render** (los `.ino`):

- `TamaPoke.ino`, `render.ino`, `screens.ino`, `scene.ino`, `pet_anim.ino`, `pokedex.ino`, `touch.ino`, `shop.ino`, `sports.ino`, `gyms.ino`, `farm_ui.ino`, `mail_ui.ino`, `guest_ui.ino`, `friend_play.ino`, etc.
- Estos dibujan con `gfx->...` (ya shimado) pero usan globals/estado definidos en los `.ino`. Hay que portarlos a C++ compilable por NDK (renombrar/extraer a `.cpp` o incluirlos en una unidad de traducción) y resolver dependencias de hardware.

Plataforma a sustituir:
- SD sprites (`sdmon.cpp`, SD_MMC) -> cargar desde assets/APK o almacenamiento interno.
- Audio I2S (`audio.cpp`) -> AudioTrack/OpenSL.
- RTC/PMU (`rtcbat.cpp`) -> hora del sistema / batería Android.
- WiFi/NTP/BLE/link (`wifisync.cpp`, `link.cpp`, `friend_play.ino`) -> APIs Android (o modo local primero).
- Consola serial (`console.ino`) -> desactivar en Android.

## Cómo compilar (en una máquina con Android SDK/NDK)

```bash
cd android
./gradlew :app:assembleDebug
```

Requiere Android SDK + NDK instalados (Android Studio o cmdline-tools).
No se compila en Termux por falta de NDK Android.

## Notas de licencia

El fork original es CC BY-NC-SA 4.0 y usa assets/nombres Pokémon (no comercial).
Esta conversión debe mantener la misma licencia y no añadir monetización.
