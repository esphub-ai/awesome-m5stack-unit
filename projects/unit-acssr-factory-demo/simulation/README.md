# Unit ACSSR factory firmware simulation

Build with ESP-IDF 5.5.4 and EspHub SDK 9.1.0. The build fetches M5Stack's original firmware at `45e62980e62bd124fe75c6ed50d76ac05e64b9dc`, verifies the SHA-256 and applies `../acssr/esphub.patch`. The upstream archive retains the manufacturer's license and source notices.

Run the compiled factory logic against the host peripheral model. Pass the patched FetchContent source directory from an ESP-IDF build, or unpack the pinned archive and apply `git apply --no-index /absolute/path/to/acssr/esphub.patch` from its root.

```sh
bash simulation/run.sh /path/to/acssr_demo-src /path/to/esp-idf-v5.5.4 | tee simulation/host.log
```

The runner executes the original startup and mode-selection code, GPIO task, I²C ISR and register handlers, and Modbus RTU request and response code. It exercises the default button mode, selecting and saving I²C mode from the startup menu, relay and RGB writes over the I²C register interface, and Modbus coil writes, reads, RGB writes and CRC rejection. The cover and gallery render the actual captured console transcript in `host.log`.

The host supplies virtual GPIO, time, WS2812 output, NVS, and bus input. Hardware follow-up covers electrical I²C timing and repeated starts, UART timing, WS2812 signalling, physical switching and Wi-Fi. The startup button retains its original mode-selection behaviour. For an online device, EspHub's **Enter Bootloader** action uses the SDK's standard bootloader command.
