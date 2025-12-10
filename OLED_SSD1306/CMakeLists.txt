add_library(oled STATIC
    oled.c
    ssd1306_i2c.c
)

target_include_directories(oled PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)

# Configuração de resolução do display SSD1306
# Use a variável SSD1306_RESOLUTION para escolher um modelo suportado.
# Valores suportados: 128x64 (padrão), 128x32
set(SSD1306_RESOLUTION "128x64" CACHE STRING "Resolução do display SSD1306 (128x64, 128x32)")

if(SSD1306_RESOLUTION STREQUAL "128x32")
    target_compile_definitions(oled PUBLIC SSD1306_RES_128x32)
else()
    # Qualquer valor diferente cai no padrão 128x64
    target_compile_definitions(oled PUBLIC SSD1306_RES_128x64)
endif()

target_link_libraries(oled
    hardware_i2c
)