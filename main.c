#include "I2C.hpp"
#include "oled.h"

static I2C i2c_proxy(i2c1, 14, 15); 

int main() {
    stdio_init_all();

    // Small delay to allow USB CDC to enumerate
    sleep_ms(500);

    // Inicializa o proxy do i2c
    i2c_proxy.begin();
    i2c_proxy.setClock(400000);

    // Initialize OLED
    oled_init(&i2c_proxy);

    // Draw some primitives
    oled_clear();
    oled_draw_string(0, 0, "SSD1306 Ready");
    oled_draw_line(0, 10, 127, 10, true);
    oled_draw_line(0, 63, 127, 63, true);

    // Example text buffer rendering
    oled_set_text_line(1, "Hello, BitDogLab!", OLED_ALIGN_CENTER);
    oled_set_text_line(3, "Rapport Demo", OLED_ALIGN_CENTER);
    oled_set_text_line(5, "RP2040 + I2C", OLED_ALIGN_CENTER);

    oled_render();
    sleep_ms(1000);

    // Render buffered text layout
    oled_render_text();

    // Blink a simple marker in a loop
    bool on = true;
    while (true) {
        oled_set_pixel(120, 56, on);
        oled_render();
        on = !on;
        sleep_ms(500);
    }
}
