# CrossNext para EEGO Reader A4

[English](README.md) · [Guía de usuario](USER_GUIDE.md) · [Historial de cambios](CHANGELOG.md) · [Descargas](https://github.com/loitq07/CrossNext-for-Eego/releases)

CrossNext es un firmware de código abierto adaptado para **EEGO Reader A4 (`eego_a4`, ESP32-S3)**. Reúne lectura EPUB/TXT/Markdown/XTC, biblioteca, estadísticas, herramientas de estudio, lectura en voz alta por Bluetooth LE Audio (eSpeak-NG), aplicaciones y juegos optimizados para tinta electrónica.

Basado en **[CrossNext](https://github.com/manuelx900/CrossNext)**, **[CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader)**, **[CrossPlay](https://github.com/ma-r-s/crossplay)**, **FreeInk SDK** y el stack LE Audio de **[CrossFade](https://github.com/crossfade-reader/crossfade-reader)**.

## Hardware compatible: EEGO Reader A4

- **SoC y memoria**: ESP32-S3 N16R8 (16 MB de Flash DIO con doble ranura OTA de ~7.94 MB, 8 MB de PSRAM OPI).
- **Pantalla**: Panel E-Ink **UC8279C de 768 × 552** (marco lógico vertical de 552 × 768 con márgenes para esquinas redondeadas `{24, 24, 8, 24}`), refresco B/N asíncrono y escala de grises AA en PSRAM.
- **Táctil y botones**: Panel capacitivo **GSLX680** con botón capacitivo **Home** bajo la pantalla (toque corto, doble toque y pulsación de 700 ms configurables), botones laterales **Arriba / Abajo** (`GPIO 5` / `GPIO 7`) y botón **Encendido** (`GPIO 8`).
- **Luz frontal**: Controlador I²C de doble temperatura **LM3630A** detectado al arranque (deslizadores de brillo y calidez en Ajustes rápidos; se oculta automáticamente en unidades sin luz frontal).
- **Almacenamiento, reloj y USB**: Ranura microSD en bus **HSPI** dedicado, RTC **PCF8563** y modo **USB-MSC** nativo.

## Instalación y actualización

Descarga los paquetes desde [GitHub Releases](https://github.com/loitq07/CrossNext-for-Eego/releases):

- `CrossNext-Eego-<TAG>-factory.bin`: imagen completa de fábrica para instalar por USB en el desplazamiento `0x0` (incluye bootloader, tabla de particiones y aplicación).
- `CrossNext-Eego-<TAG>-app.bin` / `firmware-eego_a4.bin`: solo partición de aplicación (`0x10000`, actualización por microSD o OTA).
- `CrossNext-Eego-<TAG>.zip`: paquete completo con binarios, `otadata-blank.bin` y `SHA256SUMS.txt`.
- `vi.cplang`: paquete de idioma vietnamita.

### Instalación inicial por USB (`esptool.py`)

```bash
esptool.py --chip esp32s3 --port <PUERTO> --baud 921600 write_flash 0x0 CrossNext-Eego-v2.2.10-factory.bin
```

También puedes usar [ESP Web Tools (esptool-js)](https://espressif.github.io/esptool-js/) seleccionando `CrossNext-Eego-<TAG>-factory.bin` en `0x0`.

### Actualización por Wi-Fi (OTA) o microSD

1. **Por Wi-Fi (OTA)**: Abre **Configuración → Dispositivo → Buscar actualizaciones** (activa **Actualizaciones Beta** en **Configuración → Dispositivo** si deseas probar versiones preliminares como `v2.2.13`).
2. **Por microSD**: Copia `CrossNext-Eego-<TAG>-app.bin` (o `firmware-eego_a4.bin`) en la tarjeta y selecciónalo en **Configuración → Dispositivo → Actualizar firmware**. No selecciones `-factory.bin`.

> **Nota OTA**: Al iniciar una actualización OTA, el progreso puede permanecer en **0%** durante ~1 minuto mientras se borra la partición OTA de 8 MB (`esp_ota_begin()`). No apagues el dispositivo hasta que termine y se reinicie.

## Compilar desde el código fuente

```bash
git clone https://github.com/loitq07/CrossNext-for-Eego.git
cd CrossNext-for-Eego
python tools_local/sticky_sd_resources.py --ota .cache/ota_res --cache .cache
pio run -e gh_release_eego_a4
```

## Licencias

Este proyecto conserva las licencias de CrossNext, CrossPoint Reader y FreeInk SDK (GPL / MIT), junto con `arduino-espeak-ng` (GPLv3) y `liblc3` (Apache-2.0). Consulta [`LICENSE`](LICENSE) y [`THIRD-PARTY-NOTICES.md`](THIRD-PARTY-NOTICES.md).
