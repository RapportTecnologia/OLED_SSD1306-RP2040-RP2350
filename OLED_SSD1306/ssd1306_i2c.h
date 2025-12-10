#ifndef ssd1306_i2c_h
#define ssd1306_i2c_h

#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "pico/platform.h"
#include "hardware/i2c.h"

// Fallbacks for IDEs without full Pico headers context
#ifndef _u
#define _u(x) (x)
#endif
#ifndef count_of
#define count_of(a) (sizeof(a) / sizeof((a)[0]))
#endif

// -----------------------------------------------------------------------------
// Configuração de resolução do display SSD1306
//
// A resolução padrão é 128x64. Existem duas formas de configurar:
//  1) Por modelo, usando uma macro simbólica:
//       -DSSD1306_RES_128x64  (padrão)
//       -DSSD1306_RES_128x32
//  2) Por dimensões explícitas:
//       -DSSD1306_WIDTH=128 -DSSD1306_HEIGHT=32
// -----------------------------------------------------------------------------

// Mapeia macros de modelo para largura/altura, se definidas
#if defined(SSD1306_RES_128x32)
  #undef SSD1306_WIDTH
  #undef SSD1306_HEIGHT
  #define SSD1306_WIDTH 128
  #define SSD1306_HEIGHT 32
#elif defined(SSD1306_RES_128x64)
  #undef SSD1306_WIDTH
  #undef SSD1306_HEIGHT
  #define SSD1306_WIDTH 128
  #define SSD1306_HEIGHT 64
#endif

// Valores padrão caso nada tenha sido definido
#ifndef SSD1306_WIDTH
  #define SSD1306_WIDTH 128
#endif

#ifndef SSD1306_HEIGHT
  #define SSD1306_HEIGHT 64
#endif

#define ssd1306_width  SSD1306_WIDTH   // Largura lógica usada no driver
#define ssd1306_height SSD1306_HEIGHT  // Altura lógica usada no driver

// Parâmetros usados pelas funções de texto de alto nível
#ifndef max_text_lines
#define max_text_lines 8
#endif

#ifndef max_text_columns
#define max_text_columns 17
#endif

#define ssd1306_line_height 8 // Define a altura de uma linha (8 pixels) - 

void ssd1306_draw_string(uint8_t *ssd, int16_t x, int16_t y, char *string);
void ssd1306_draw_big_char(uint8_t *ssd, int16_t x, int16_t y, uint8_t character);

#define ssd1306_i2c_address _u(0x3C) // Define o endereço do i2c do display

#define ssd1306_i2c_clock 400 // Define o tempo do clock (pode ser aumentado)

// Comandos de configuração (endereços)
#define ssd1306_set_memory_mode _u(0x20)
#define ssd1306_set_column_address _u(0x21)
#define ssd1306_set_page_address _u(0x22)
#define ssd1306_set_horizontal_scroll _u(0x26)
#define ssd1306_set_scroll _u(0x2E)

#define ssd1306_set_display_start_line _u(0x40)

#define ssd1306_set_contrast _u(0x81)
#define ssd1306_set_charge_pump _u(0x8D)

#define ssd1306_set_segment_remap _u(0xA0)
#define ssd1306_set_entire_on _u(0xA4)
#define ssd1306_set_all_on _u(0xA5)
#define ssd1306_set_normal_display _u(0xA6)
#define ssd1306_set_inverse_display _u(0xA7)
#define ssd1306_set_mux_ratio _u(0xA8)
#define ssd1306_set_display _u(0xAE)
#define ssd1306_set_common_output_direction _u(0xC0)
#define ssd1306_set_common_output_direction_flip _u(0xC0)

#define ssd1306_set_display_offset _u(0xD3)
#define ssd1306_set_display_clock_divide_ratio _u(0xD5)
#define ssd1306_set_precharge _u(0xD9)
#define ssd1306_set_common_pin_configuration _u(0xDA)
#define ssd1306_set_vcomh_deselect_level _u(0xDB)

#define ssd1306_page_height _u(8)
#define ssd1306_n_pages (ssd1306_height / ssd1306_page_height)
#define ssd1306_buffer_length (ssd1306_n_pages * ssd1306_width)

#define ssd1306_write_mode _u(0xFE)
#define ssd1306_read_mode _u(0xFF)

struct render_area {
    uint8_t start_column;
    uint8_t end_column;
    uint8_t start_page;
    uint8_t end_page;

    int buffer_length;
};

typedef struct {
  uint8_t width, height, pages, address;
  i2c_inst_t * i2c_port;
  bool external_vcc;
  uint8_t *ram_buffer;
  size_t bufsize;
  uint8_t port_buffer[2];
} ssd1306_t;

#endif // ssd1306_i2c_h
