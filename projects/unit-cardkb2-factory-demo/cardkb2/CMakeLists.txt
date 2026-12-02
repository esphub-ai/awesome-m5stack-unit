if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(cardkb2_demo
        URL https://codeload.github.com/m5stack/M5Unit-CardKB2-UserDemo/tar.gz/282e4bc283635b501596221aec4d7fad2f19a361
        URL_HASH SHA256=82f6fce7a038b913e27935c497e55197fdfa6a9865386fe891801684f61115c5
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(cardkb2_demo)
    if(NOT cardkb2_demo_POPULATED)
        FetchContent_Populate(cardkb2_demo)
    endif()
    set(src "${cardkb2_demo_SOURCE_DIR}/src/main")
    set(entry "${src}/main.c")
    set_source_files_properties("${entry}" PROPERTIES COMPILE_DEFINITIONS "app_main=cardkb2_factory_main")
    set(includes "${src}" "${src}/app" "${src}/bsp")
    set(sources
        "${entry}"
        "${src}/app/app_factory.c"
        "${src}/app/app_production_test.c"
        "${src}/bsp/bsp_blehid.c"
        "${src}/bsp/bsp_espnow.c"
        "${src}/bsp/bsp_i2c.c"
        "${src}/bsp/bsp_keyboard.c"
        "${src}/bsp/bsp_rgb_led.c"
        "${src}/bsp/bsp_uart.c")
endif()

idf_component_register(SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES
        esp_hid
        esp_driver_ledc
        esp_driver_i2c
        esp_driver_uart
        esp_driver_gpio
        esp_wifi
        esp_netif
        esp_event
        bt
        nvs_flash)
