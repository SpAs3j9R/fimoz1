#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "mt.h"

static const uint8_t lcdPins[LCD_PIN_COUNT] = 
{
    13,    // d0    0
    14,    // d1    1
    27,    // d2    2
    26,    // d3    3
    25,    // d4    4
    33,    // d5    5
    32,    // d6    6
    23,    // d7    7
    19,    // cs1   8
    18,    // cs2   9
    22,    // rst   10
    16,    // dc    11
    17     // en    12
};

void init(void)
{
    for(int i = 0; i < 13; i++)
    {
        gpio_reset_pin(lcdPins[i]);
        gpio_set_direction(lcdPins[i], GPIO_MODE_OUTPUT);
        gpio_set_drive_capability(lcdPins[i], GPIO_DRIVE_CAP_0);
        gpio_set_level(lcdPins[i], 0);
    }
    gpio_set_level(lcdPins[10], 1);  // rst: активный низкий, держим в 1
}

void app_main(void)
{

    init();
    lcd_set_pins(lcdPins, LCD_PIN_COUNT);
    lcd_init();
    lcd_clear();

    FILE *file = fopen("cords.txt", "r");
    if(!file)
    {
        printf("idi nahui");
    }
    uint8_t x, y;

    lcd_buf_clear();

    while(fscanf(file, "%hhu %hhu", &x, &y) == 2)
    {
        lcd_draw_pixel(x, y, 1);
    }

    fclose(file);

    // lcd_draw_text(0, 0,  "Привет, мир!", 1);
    // lcd_draw_text(0, 8,  "ESP32 + KS0108", 1);
    // lcd_draw_text(0, 16, "АБВГДЕЁЖЗИЙКЛМНО", 1);
    // lcd_draw_text(0, 24, "абвгдеёжзийклмно", 1);
    // lcd_draw_text(0, 32, "ПРСТУФХЦЧШЩЪЫЬЭЮЯ", 1);
    // lcd_draw_text(0, 40, "прстуфхцчшщъыьэюя", 1);
    // lcd_draw_text(0, 48, "0123456789 !?.,:;-+=", 1);
    // lcd_draw_text(0, 56, "Строка 1\nСтрока 2", 1);  // \n - перенос; ниже экрана не видно
    lcd_update();
}
