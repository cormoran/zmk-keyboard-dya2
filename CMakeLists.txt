target_sources_ifdef(CONFIG_DYA2_PIO_UART app PRIVATE src/pio_uart.c)
if(CONFIG_DYA2_PIO_UART AND CONFIG_PMW3610)
    target_sources(app PRIVATE src/pmw_spi.c)
endif()
