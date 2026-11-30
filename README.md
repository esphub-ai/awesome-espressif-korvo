# awesome-espressif-korvo

EspHub projects and firmware examples for Espressif Korvo audio kit series.

## Supported Boards

- `espressif/esp32-s3-korvo-2`

## Projects

| Slug | Name | Boards |
| --- | --- | --- |
| `lvgl-demos` | ESP32-S3-Korvo-2 LVGL Demo | `espressif/esp32-s3-korvo-2` |

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `espressif/esp32-s3-korvo-2` | SET |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
