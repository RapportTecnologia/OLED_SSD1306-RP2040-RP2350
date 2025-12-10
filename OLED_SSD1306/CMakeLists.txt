add_library(oled STATIC
    oled.c
    ssd1306_i2c.c
)

target_include_directories(oled PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)

set_source_files_properties(
    oled.c
    ssd1306_i2c.c
    PROPERTIES LANGUAGE CXX
)

if(SSD1306_RESOLUTION STREQUAL "128x32")
    target_compile_definitions(oled PUBLIC SSD1306_RES_128x32)
else()
    # Qualquer valor diferente cai no padrão 128x64
    target_compile_definitions(oled PUBLIC SSD1306_RES_128x64)
endif()

# Verifica se está usando Pico W ou Pico 2 W
if(PICO_BOARD STREQUAL "pico_w" OR PICO_BOARD STREQUAL "pico2_w")
    target_link_libraries(oled PUBLIC
        pico_stdio
        pico_stdlib
        i2c_proxy
    )
else()
    target_link_libraries(oled PRIVATE
        i2c_proxy
    )
endif()

