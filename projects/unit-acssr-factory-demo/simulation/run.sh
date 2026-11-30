#!/usr/bin/env bash
# Run the patched factory sources with a host model of the board peripherals.
set -euo pipefail
if [ "$#" -ne 2 ]; then
    echo "Usage: bash simulation/run.sh /path/to/patched-acssr-source /path/to/esp-idf" >&2
    exit 2
fi
here=$(cd "$(dirname "$0")" && pwd)
source_dir=$(realpath "$1")
idf=$(realpath "$2")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
for header in esp_timer.h esp_log.h esp_system.h esp_task_wdt.h esp_err.h esp_check.h \
    nvs.h nvs_flash.h driver/gpio.h driver/i2c.h driver/uart.h esp_private/periph_ctrl.h \
    freertos/FreeRTOS.h freertos/timers.h freertos/task.h freertos/queue.h freertos/semphr.h \
    soc/i2c_periph.h soc/soc.h; do
    mkdir -p "$(dirname "$header")"
    printf '#include "hal.h"\n' >"$header"
done
awk '
    /^ *config [A-Z]/ && FNR == NR { keys["CONFIG_" $2] = 1 }
    FNR != NR && /^CONFIG_/ {
        split($0, setting, "=")
        if (setting[1] in keys) print "#define " setting[1] " " setting[2]
    }
' "$source_dir/main/Kconfig.projbuild" "$source_dir/sdkconfig" >sdkconfig.h
# Use the ESP32-C3 register layout with host-backed storage in place of MMIO.
incs=(-include sdkconfig.h -I. -I"$here" -I"$source_dir/components/test/include" -I"$idf/components/soc/esp32c3/register")
cc -std=gnu17 -Dapp_main=acssr_factory_main "${incs[@]}" -c "$source_dir/main/acssr.c"
cc -std=gnu17 -Wno-format -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast "${incs[@]}" \
    "$here/verify.c" acssr.o "$source_dir/components/test/"{boardio,i2c_slave,modbusslave,nvs_memory}.c -o acssr
for mode in 0 2 3 4; do ./acssr "$mode"; done | sed 's/[[:blank:]]*$//'
