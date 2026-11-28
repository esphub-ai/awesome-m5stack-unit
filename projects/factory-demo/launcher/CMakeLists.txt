# Build the manufacturer UnitCamS3-5MP factory demo from its immutable upstream commit.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(unitcams3_demo
        URL https://codeload.github.com/m5stack/UnitCamS3-UserDemo/tar.gz/50410249ece3f92f414a222c859dd48d5958fd97
        URL_HASH SHA256=fb26352139dcc665ec1967b638117381898ceedb3000df9f0070552004ce6134
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(unitcams3_demo)
    if(NOT unitcams3_demo_POPULATED)
        FetchContent_Populate(unitcams3_demo)
    endif()

    set(demo_root "${unitcams3_demo_SOURCE_DIR}")
    set(demo_main "${demo_root}/platforms/unitcam_s3_5mp/main")
    file(GLOB_RECURSE app_sources "${demo_root}/app/*.c" "${demo_root}/app/*.cpp")
    file(GLOB_RECURSE hal_sources "${demo_main}/hal_unitcam_s3_5mp/*.c" "${demo_main}/hal_unitcam_s3_5mp/*.cpp")
    list(REMOVE_ITEM app_sources "${demo_root}/app/apps/utils/system/inputs/button/m5unified/Button_Class.cpp")
    set(sources ${app_sources} ${hal_sources} "${demo_main}/app_main.cpp")
    set_source_files_properties("${demo_main}/app_main.cpp" PROPERTIES COMPILE_DEFINITIONS "app_main=unitcams3_factory_main")
    set(includes "${demo_main}" "${demo_root}/app")
    set(web_page "${demo_root}/app/assets/images/index.html.gz")
endif()

idf_component_register(SRCS ${sources} PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES eh_agent driver esp_wifi esp_netif esp_timer nvs_flash esp_psram
    EMBED_FILES ${web_page})

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    # arduino-esp32's WiFi.h includes esp_wifi_types.h publicly, but puts esp_wifi in PRIV_REQUIRES.
    idf_component_get_property(arduino_lib espressif__arduino-esp32 COMPONENT_LIB)
    idf_component_get_property(esp_wifi_lib esp_wifi COMPONENT_LIB)
    target_link_libraries(${arduino_lib} PUBLIC ${esp_wifi_lib})

    # M5GFX board detection includes esp_psram.h when PSRAM is enabled.
    idf_component_get_property(gfx_lib m5stack__m5gfx COMPONENT_LIB)
    idf_component_get_property(psram_lib esp_psram COMPONENT_LIB)
    target_link_libraries(${gfx_lib} PRIVATE ${psram_lib})

    # mooncake v1.2.1 bundles fmt v9 which triggers GCC 14's false-positive -Wdangling-reference.
    idf_component_get_property(mooncake_lib mooncake COMPONENT_LIB)
    target_compile_options(${mooncake_lib} PUBLIC $<$<COMPILE_LANGUAGE:CXX>:-Wno-dangling-reference>)
endif()
