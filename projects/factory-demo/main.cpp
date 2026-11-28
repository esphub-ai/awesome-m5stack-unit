// SPDX-License-Identifier: MIT
#include "eh_agent.h"

extern "C" void unitcams3_factory_main();

extern "C" void app_main()
{
    ESP_ERROR_CHECK(eh_agent_start());
    ESP_ERROR_CHECK(eh_wifi_set_managed(false));
    unitcams3_factory_main();
}
