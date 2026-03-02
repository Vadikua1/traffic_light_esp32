#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "i2c_lcd_dr.h"

#define RED    25
#define YELLOW 26
#define GREEN  27

void traffic_step(int r, int y, int g, const char* status, int ms) {
    lcd_clear();
    lcd_put_cursor(0, 0);
    lcd_send_string("GODDAMN STATUS:");
    lcd_put_cursor(1, 0);
    lcd_send_string(status);
    gpio_set_level(RED, r);
    gpio_set_level(YELLOW, y);
    gpio_set_level(GREEN, g);
    vTaskDelay(pdMS_TO_TICKS(ms));
}

void app_main(void) {
    lcd_init();
    gpio_reset_pin(RED);    gpio_set_direction(RED, GPIO_MODE_OUTPUT);
    gpio_reset_pin(YELLOW); gpio_set_direction(YELLOW, GPIO_MODE_OUTPUT);
    gpio_reset_pin(GREEN);  gpio_set_direction(GREEN, GPIO_MODE_OUTPUT);

    while(1) {
        traffic_step(1, 0, 0, "STOP: RED", 30000);
        traffic_step(1, 1, 0, "READY...", 2000);
        traffic_step(0, 0, 1, "GO: GREEN", 13000);
        traffic_step(0, 1, 0, "CAUTION!", 2000);
    }
}