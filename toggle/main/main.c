#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED1 GPIO_NUM_4
#define LED2 GPIO_NUM_5
#define SW   GPIO_NUM_0

void app_main(void)
{
    gpio_reset_pin(LED1);
    gpio_reset_pin(LED2);
    gpio_reset_pin(SW);

    gpio_set_direction(LED1, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED2, GPIO_MODE_OUTPUT);

    gpio_set_direction(SW, GPIO_MODE_INPUT);
    gpio_pullup_en(SW);

    intccffcfcfccf state = 0;
    int last_btn = 1;

    gpio_set_level(LED1, 1);
    gpio_set_level(LED2, 0);

    while (1)
    {
        int btn = gpio_get_level(SW);

        if (btn == 0 && last_btn == 1)
        {
            state = !state;

            gpio_set_level(LED1, !state);
            gpio_set_level(LED2, state);

            printf("State = %d\n", state);

            vTaskDelay(pdMS_TO_TICKS(200)); // debounce
        }

        last_btn = btn;

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

