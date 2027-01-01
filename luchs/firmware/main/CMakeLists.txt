if(CONFIG_LUCHS_SIMULATED_BOARD)
    set(board board_simulated.c)
else()
    set(board board.c)
endif()
idf_component_register(SRCS main.c drive.c ros.c ${board}
    PRIV_REQUIRES driver esp_adc esp_timer)
if(NOT CONFIG_LUCHS_SIMULATED_BOARD)
    # board.c switches the motors off at the start of every crash.
    target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_panic_handler")
endif()
