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
void draw_plane(uint8_t x, uint8_t y, uint8_t on)
{
    lcd_draw_line(x, y, x + 30, y, on);
    lcd_draw_line(x + 30, y, x + 30, y - 2, on);
    lcd_draw_line(x + 30, y - 2, x + 25, y - 5, on);
    lcd_draw_line(x + 25, y - 5, x - 5, y - 5, on);
    lcd_draw_line(x - 5, y - 5, x, y, on);

    lcd_draw_line(x - 3, y - 5, x - 5, y - 10, on);
    lcd_draw_line(x - 5, y - 10, x + 3, y - 5, on);

    lcd_draw_line(x + 17, y - 2, x + 10, y + 8, on);
    lcd_draw_line(x + 10, y + 8, x + 10, y - 2, on);

    lcd_draw_line(x + 17, y - 5, x + 7, y - 12, on);
    lcd_draw_line(x + 7, y - 12, x + 9, y - 5, on);
}

void app_main(void)
{

    init();
    lcd_set_pins(lcdPins, LCD_PIN_COUNT);
    lcd_init();
    lcd_clear();

    lcd_buf_clear();

   

    //plane
    uint8_t sx = 5;
    uint8_t sy = 30;
    while(1)
    {
        lcd_draw_line(75, 20, 75, 64, 1);
        lcd_draw_line(75, 20, 85, 20, 1);
        lcd_draw_line(85, 20, 85, 64, 1);

        lcd_draw_line(90, 20, 90, 64, 1);
        lcd_draw_line(90, 20, 100, 20, 1);
        lcd_draw_line(100, 20, 100, 64, 1);

        lcd_draw_line(95, 20, 95, 13, 1);
    
        for(uint8_t i = 0; i < 40; i++)
        {
            draw_plane(sx + i, sy, 1);
            lcd_update();
            vTaskDelay(175 / portTICK_PERIOD_MS);
            if(i != 39)
            {
                draw_plane(sx + i, sy, 0);
                lcd_update();
            }
            else
            {
                lcd_explode(70, sy, 10);
                lcd_update();
                
            }
        }
        lcd_buf_clear();
        lcd_clear();
        lcd_update();
    }
}
