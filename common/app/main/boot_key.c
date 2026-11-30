// SPDX-License-Identifier: MIT
#include <stdbool.h>
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_rom_sys.h"

// The physical keys share one ADC ladder. Match only the BSP interval for SET.
static bool boot_key_held(void)
{
    const adc_oneshot_unit_init_cfg_t unit_config = {.unit_id = ADC_UNIT_1};
    const adc_oneshot_chan_cfg_t channel_config = {
        .atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    const adc_cali_curve_fitting_config_t calibration_config = {
        .unit_id = ADC_UNIT_1, .chan = ADC_CHANNEL_4,
        .atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    adc_oneshot_unit_handle_t unit;
    if (adc_oneshot_new_unit(&unit_config, &unit) != ESP_OK) return false;
    adc_cali_handle_t calibration;
    bool held = false;
    if (adc_oneshot_config_channel(unit, ADC_CHANNEL_4, &channel_config) == ESP_OK &&
        adc_cali_create_scheme_curve_fitting(&calibration_config, &calibration) == ESP_OK) {
        for (unsigned sample = 0; sample <= 5; ++sample) {
            int raw, mv;
            held = adc_oneshot_read(unit, ADC_CHANNEL_4, &raw) == ESP_OK &&
                   adc_cali_raw_to_voltage(calibration, raw, &mv) == ESP_OK &&
                   mv >= 1010 && mv <= 1210;
            if (!held || sample == 5) break;
            esp_rom_delay_us(10000);
        }
        adc_cali_delete_scheme_curve_fitting(calibration);
    }
    adc_oneshot_del_unit(unit);
    return held;
}

#include "eh_agent.h"
#include "esp_log.h"
#include "nvs_flash.h"

void __real_app_main(void);

// Run before the application starts its network, display, or peripheral drivers.
void __wrap_app_main(void)
{
    if (boot_key_held()) {
        esp_err_t err = nvs_flash_init();
        if (err == ESP_OK) err = eh_enter_bootloader();
        if (err != ESP_OK) ESP_LOGE("boot_key", "Recovery failed: %s", esp_err_to_name(err));
    }
    __real_app_main();
}
