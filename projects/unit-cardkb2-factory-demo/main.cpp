// SPDX-License-Identifier: MIT
#include "eh_agent.h"
#include "esp_log.h"

extern "C" void cardkb2_factory_main();

extern "C" void app_main()
{
    // Factory keyboard modes stay usable even if EspHub registration or Wi-Fi is unavailable.
    esp_err_t status = eh_agent_start();
    if (status == ESP_OK) {
        status = eh_manage_wifi();
    }
    if (status != ESP_OK) {
        ESP_LOGW("cardkb2", "EspHub initialization: %s", esp_err_to_name(status));
    }
    cardkb2_factory_main();
}
