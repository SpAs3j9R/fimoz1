/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mt.h"

const uint8_t lcdPins[] = {
    13,    //d0    0
    14,    //d1    1
    27,    //d2    2
    26,    //d3    3
    25,    //d4    4
    33,    //d5    5
    32,    //d6    6
    23,    //d7    7
    19,    //cs1   8
    18,    //cs2   9
    22,    //rst   10
    16,    //dc    11
    17     //en    12
};

void init(void)
{
    for(int i = 0; i < 13; i++)
    {
        gpio_reset_pin(lcdPins[i]);
        gpio_set_direction(lcdPins[i], GPIO_MODE_OUTPUT);
        gpio_set_drive_capability(lcdPins[i], GPIO_DRIVE_CAP_0);

    }
    gpio_set_level(lcdPins[10], 1);
}

void app_main(void)
{
    printf("Hello world!\n");
    init();
    size_t len = sizeof(lcdPins) / sizeof(lcdPins[0]);
    lcd_set_pins(lcdPins, len);
    lcd_init();
    lcd_write(0b00000000, 1, 1, 1);
}
