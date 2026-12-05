# awesome-m5stack-unit

EspHub projects and firmware examples for the **M5Stack Unit** series (`m5stack/unit-c6l`, `m5stack/unit-cams3-5mp`, `m5stack/unit-poe-cam-w-v11`).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [M5Stack Unit C6L](https://esphub.ai/boards/m5stack/unit-c6l) · [M5Stack Unit CamS3-5MP](https://esphub.ai/boards/m5stack/unit-cams3-5mp) · [M5Stack Unit PoE CAM-W v1.1](https://esphub.ai/boards/m5stack/unit-poe-cam-w-v11) · [M5Stack Unit ACSSR](https://esphub.ai/boards/m5stack/unit-acssr) · [M5Stack Unit CardKB2](https://esphub.ai/boards/m5stack/unit-cardkb2)
- **Project pages:** [Unit CamS3-5MP Factory Demo](https://esphub.ai/projects/unit-cams3-5mp-factory-demo) · [Unit ACSSR Factory Demo](https://esphub.ai/projects/unit-acssr-factory-demo) · [Unit CardKB2 Factory Demo](https://esphub.ai/projects/unit-cardkb2-factory-demo)
- **Compare:** [ESP32 camera boards](https://esphub.ai/boards/best/esp32-camera) · [Wi-Fi 6 / Thread / Zigbee boards](https://esphub.ai/boards/best/esp32-wifi6-thread)
- **Browse:** [All M5Stack boards](https://esphub.ai/boards/m5stack) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

| Board ID | Model | SoC | Flash | PSRAM | `m5_board_id` |
|---|---|---|---|---|---|
| `m5stack/unit-acssr` | M5Stack Unit ACSSR | `esp32c3` | 4 MB (Quad) | — | — |
| `m5stack/unit-c6l` | M5Stack Unit C6L | `esp32c6` | 16 MB (Quad) | — | `25` |
| `m5stack/unit-cams3-5mp` | M5Stack Unit CamS3-5MP | `esp32s3` | 16 MB (Quad) | 8 MB (Octal) | — |
| `m5stack/unit-cardkb2` | M5Stack Unit CardKB2 | `esp32c61` | 4 MB (Quad) | — | — |
| `m5stack/unit-poe-cam-w-v11` | M5Stack Unit PoE CAM-W v1.1 | `esp32` | 16 MB (Quad) | — | — |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `factory-demo` | Unit CamS3-5MP Factory Demo | `m5stack/unit-cams3-5mp` | `ebd11958-ed74-4392-b813-afc33eb45cd9` |
| `unit-acssr-factory-demo` | Unit ACSSR Factory Demo | `m5stack/unit-acssr` | `70f5e366-10e0-4e25-8fa2-a3d919c054a3` |
| `unit-cardkb2-factory-demo` | Unit CardKB2 Factory Demo | `m5stack/unit-cardkb2` | `f8f0568f-dbf4-4809-aa53-3eeaa73bfcaf` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```

## Return to EspHub Bootloader

| Board | Recovery |
|---|---|
| `m5stack/unit-acssr` | Use **Enter Bootloader** on the connected device in EspHub. Hold the hardware button at startup to select a factory control mode. |
| `m5stack/unit-cardkb2` | Use **Enter Bootloader** on the connected device in EspHub, or call `eh_enter_bootloader()` in the application. The 4x11 key matrix is used for keyboard input and mode switching (`Fn+Sym+1..4`). |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
