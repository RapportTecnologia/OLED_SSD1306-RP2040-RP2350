add_library(oled_ssd1306 STATIC
    keyboard_task.c
    menu_oled_task.c
    menu_event_group.c
)

# Inclui headers deste módulo e do projeto
target_include_directories(oled_ssd1306 PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/inc
)

target_link_libraries(oled_ssd1306 PUBLIC
    pico_stdlib
    log
)

# Integrar com FreeRTOS (usa tasks/event groups)
#link_freertos(oled_ssd1306)
