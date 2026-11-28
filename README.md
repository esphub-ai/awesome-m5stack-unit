# awesome-m5stack-unit

EspHub projects and firmware examples for the **M5Stack Unit** series (`m5stack/unit-c6l`, `m5stack/unit-cams3-5mp`, `m5stack/unit-poe-cam-w-v11`).

## Supported Boards

| Board ID | Model | SoC | Flash | `m5_board_id` |
|---|---|---|---|---|
| `m5stack/unit-c6l` | M5Stack Unit C6L | `esp32c6` | 16 MB (Quad) | `25` |
| `m5stack/unit-cams3-5mp` | M5Stack Unit CamS3-5MP | `esp32s3` | 16 MB (Quad) | — |
| `m5stack/unit-poe-cam-w-v11` | M5Stack Unit PoE CAM-W v1.1 | `esp32` | 16 MB (Quad) | — |

## Projects

| Slug | Name | Boards | EspHub Project ID |
|---|---|---|---|
| `game-of-life` | Unit C6L Game of Life | `m5stack/unit-c6l` | `e9b3343b-0423-4bdd-87ca-913f7c73a875` |
| `unit-cams3-5mp-button` | Unit CamS3-5MP Button | `m5stack/unit-cams3-5mp` | `ebd11958-ed74-4392-b813-afc33eb45cd9` |
| `unit-poe-cam-w-v11-button` | Unit PoE CAM-W v1.1 Button | `m5stack/unit-poe-cam-w-v11` | `a3551333-234c-4c77-bf9e-c78545569ccd` |

## Local Validation & Build

```bash
npm run validate
npm test
python3 scripts/build.py --all --out dist
```
