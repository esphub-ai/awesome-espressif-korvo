# Build the official Espressif esp-bsp display_lvgl_demos example from immutable upstream source.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(korvo2_lvgl_src
        URL https://codeload.github.com/espressif/esp-bsp/tar.gz/f41dbaa49e8943cf273abcd74297341d3791a869
        URL_HASH SHA256=60393c666586f49ff778323c2c59b802f8385164a411932b77d73e611887fd48)
    FetchContent_GetProperties(korvo2_lvgl_src)
    if(NOT korvo2_lvgl_src_POPULATED)
        FetchContent_Populate(korvo2_lvgl_src)
    endif()
    set(src_file "${korvo2_lvgl_src_SOURCE_DIR}/examples/display_lvgl_demos/main/main.c")
    set_source_files_properties("${src_file}" PROPERTIES COMPILE_DEFINITIONS "app_main=bsp_lvgl_demos_main")
endif()

idf_component_register(
    SRCS "${src_file}"
    PRIV_REQUIRES eh_agent
    WHOLE_ARCHIVE
)
