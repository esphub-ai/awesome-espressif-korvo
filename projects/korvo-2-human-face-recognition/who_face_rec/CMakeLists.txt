# Build upstream espressif/esp-who human_face_recognition example for ESP32-S3-Korvo-2.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(esp_who_src
        URL https://codeload.github.com/espressif/esp-who/tar.gz/b39e2fe55d035a9ba1332ec62c3bcff6f96a794e
        URL_HASH SHA256=59c9b6170d23efb9ef62e822e976fa5aa54e00372980070af74a9217b706236a)
    FetchContent_GetProperties(esp_who_src)
    if(NOT esp_who_src_POPULATED)
        FetchContent_Populate(esp_who_src)
    endif()

    set(comps "${esp_who_src_SOURCE_DIR}/components")
    set(ex_main "${esp_who_src_SOURCE_DIR}/examples/human_face_recognition/main")

    set(sources
        "${comps}/who_task/who_task.cpp"
        "${comps}/who_task/who_task_state.cpp"
        "${comps}/who_task/who_yield2idle.cpp"
        "${comps}/who_peripherals/esp_video_cxx/v4l2_device.cpp"
        "${comps}/who_peripherals/esp_video_cxx/video_capture.cpp"
        "${comps}/who_peripherals/who_lcd/who_lcd.cpp"
        "${comps}/who_peripherals/who_lcd/who_lvgl_lcd.cpp"
        "${comps}/who_peripherals/who_lcd/who_lvgl_utils/montserrat_bold_20.c"
        "${comps}/who_peripherals/who_lcd/who_lvgl_utils/montserrat_bold_26.c"
        "${comps}/who_peripherals/who_lcd/who_lvgl_utils/who_lvgl_utils.cpp"
        "${comps}/who_peripherals/who_spiflash_fatfs/who_spiflash_fatfs.cpp"
        "${comps}/who_frame_cap/who_frame_cap.cpp"
        "${comps}/who_frame_cap/who_frame_cap_node.cpp"
        "${comps}/who_frame_lcd_disp/who_frame_lcd_disp.cpp"
        "${comps}/who_detect/who_detect.cpp"
        "${comps}/who_recognition/who_recognition.cpp"
        "${comps}/who_app/who_app_common/who_app.cpp"
        "${comps}/who_app/who_app_common/who_detect_result_handle/who_detect_result_handle.cpp"
        "${comps}/who_app/who_app_common/who_text_result_handle/who_text_result_handle.cpp"
        "${comps}/who_app/who_recognition_app/who_recognition_app_base.cpp"
        "${comps}/who_app/who_recognition_app/who_recognition_app_lcd.cpp"
        "${comps}/who_app/who_recognition_app/who_recognition_app_term.cpp"
        "${comps}/who_app/who_recognition_app/who_recognition_button.cpp"
        "${ex_main}/frame_cap_pipeline.cpp"
        "${ex_main}/app_main.cpp"
    )
    set_source_files_properties("${ex_main}/app_main.cpp" PROPERTIES COMPILE_DEFINITIONS "app_main=who_face_rec_main")

    set(includes
        "${comps}/who_task"
        "${comps}/who_peripherals/esp_video_cxx"
        "${comps}/who_peripherals/who_lcd"
        "${comps}/who_peripherals/who_lcd/who_lvgl_utils"
        "${comps}/who_peripherals/who_spiflash_fatfs"
        "${comps}/who_frame_cap"
        "${comps}/who_frame_lcd_disp"
        "${comps}/who_detect"
        "${comps}/who_recognition"
        "${comps}/who_app/who_app_common"
        "${comps}/who_app/who_app_common/who_detect_result_handle"
        "${comps}/who_app/who_app_common/who_text_result_handle"
        "${comps}/who_app/who_recognition_app"
        "${ex_main}"
    )
endif()

idf_component_register(
    SRCS ${sources}
    PRIV_INCLUDE_DIRS ${includes}
    PRIV_REQUIRES eh_agent esp_timer esp_lcd fatfs vfs
    WHOLE_ARCHIVE
)
