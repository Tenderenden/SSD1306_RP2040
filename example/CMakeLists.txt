add_executable(oled_driver
    main.c
    i2c_hal.c
    )

# pull in common dependencies
target_link_libraries(oled_driver 
    pico_stdlib
    ssd1306_lib
    hardware_i2c
)

# pico_enable_stdio_usb(main 1)
# pico_enable_stdio_uart(main 0)

# create map/bin/hex file etc.
pico_add_extra_outputs(oled_driver)

# add url via pico_set_program_url
