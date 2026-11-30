if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(acssr_demo
        URL https://codeload.github.com/m5stack/M5Unit-ACSSR-Internal-FW/tar.gz/45e62980e62bd124fe75c6ed50d76ac05e64b9dc
        URL_HASH SHA256=a350e21e39737141ad8c2420f547ff8f46516db98e9f3a595db9e9a090f9129d
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(acssr_demo)
    if(NOT acssr_demo_POPULATED)
        FetchContent_Populate(acssr_demo)
    endif()
    set(demo "${acssr_demo_SOURCE_DIR}")
    set(drivers "${demo}/components/test")
    set(entry "${demo}/main/acssr.c")
    set_source_files_properties("${entry}" PROPERTIES COMPILE_DEFINITIONS "app_main=acssr_factory_main")
    set(includes "${drivers}/include")
    set(sources "${entry}" "${drivers}/boardio.c" "${drivers}/i2c_slave.c"
        "${drivers}/modbusslave.c" "${drivers}/neopixel.c" "${drivers}/nvs_memory.c")
endif()

idf_component_register(SRCS ${sources} PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES driver esp_timer nvs_flash esp_system)


if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    # Reuse only the upstream peripheral settings. EspHub owns the rest of sdkconfig.
    file(STRINGS "${demo}/main/Kconfig.projbuild" peripheral_keys REGEX "^[ 	]+config ")
    foreach(entry IN LISTS peripheral_keys)
        string(STRIP "${entry}" entry)
        string(REGEX MATCH "[A-Z0-9_]+$" key "${entry}")
        file(STRINGS "${demo}/sdkconfig" definition REGEX "^CONFIG_${key}=")
        if(NOT definition)
            message(FATAL_ERROR "Missing upstream ACSSR peripheral setting CONFIG_${key}")
        endif()
        target_compile_definitions(${COMPONENT_LIB} PRIVATE "${definition}")
    endforeach()
endif()
