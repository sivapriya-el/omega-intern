#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#define LED_PIN GPIO_NUM_4
#define POT_ADC ADC_CHANNEL_0     // GPIO1 on ESP32-S3

void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    adc_oneshot_unit_handle_t adc_handle;

    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
    };

    adc_oneshot_new_unit(&init_config, &adc_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12,
    };

    adc_oneshot_config_channel(adc_handle, POT_ADC, &config);

    int adc_value;

    while (1)
    {
        adc_oneshot_read(adc_handle, POT_ADC, &adc_value);

        printf("ADC = %d\n", adc_value);

        if (adc_value > 512)
        {
            gpio_set_level(LED_PIN, 1);
            printf("LED ON\n");
        }
        else
        {
            gpio_set_level(LED_PIN, 0);
            printf("LED OFF\n");
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}