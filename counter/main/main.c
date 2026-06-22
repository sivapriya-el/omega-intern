#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED0 GPIO_NUM_4
#define LED1 GPIO_NUM_5
#define LED2 GPIO_NUM_6
#define LED3 GPIO_NUM_7

void app_main(void)
{
    gpio_reset_pin(LED0);
    gpio_reset_pin(LED1);
    gpio_reset_pin(LED2);
    gpio_reset_pin(LED3);

    gpio_set_direction(LED0, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED1, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED2, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED3, GPIO_MODE_OUTPUT);

    while (1)
    {   printf("Hello World\n");
        for (int count = 0; count < 16; count++)
        {
            gpio_set_level(LED0, (count >> 0) & 1);
            gpio_set_level(LED1, (count >> 1) & 1);
            gpio_set_level(LED2, (count >> 2) & 1);
            gpio_set_level(LED3, (count >> 3) & 1);

            printf("Count = %d\n", count);

            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}
