# Binarios

Artefactos generados desde la version validada de RF-KILL V2.0 con
Espressif32 6.4.0, Arduino-ESP32 2.0.11 y RF24 1.6.0.

## Web Flasher

`rf-kill-esp32-devkit-web-v2.bin` es una imagen unificada para ESP32-WROOM
DevKit. Se escribe en el offset `0x0` y contiene:

| Offset | Segmento |
|---:|---|
| `0x1000` | `bootloader.bin` |
| `0x8000` | `partitions.bin` |
| `0xE000` | `boot_app0.bin` |
| `0x10000` | `firmware.bin` |

El archivo `manifest.json` de la raiz referencia directamente esta imagen.

## SHA-256

| Archivo | Bytes | SHA-256 |
|---|---:|---|
| `bootloader.bin` | 18976 | `9B3A26D82C08F2BC6A35860CF7D634625D1D3C74D32FA1F67DB50EB569BC882E` |
| `partitions.bin` | 3072 | `AAAE2888C5A6A348004B5B436F47ABB25AE32E72D9003902955A998EDA723EDD` |
| `boot_app0.bin` | 8192 | `F94C5D786A7A8FAB06AC5D10E33BF37711A6697636DC037559EA19CC410A17F0` |
| `firmware.bin` | 271424 | `E2514A37E5FAC4DAD538E40A762AAFA81D7E95E1AB81574518D74BB35D0C009F` |
| `rf-kill-esp32-devkit-web-v2.bin` | 336960 | `6F38BCB9FE6A32A66D0B25FE1CE57FCE3FA2118850054ECEF029E4B93EBEA4A8` |

La imagen combinada fue verificada byte por byte contra los cuatro segmentos
originales antes de copiarse a esta carpeta.
