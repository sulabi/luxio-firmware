idf_component_register(
	SRCS
		"main.c"
		"cli.c"
		"light.c"
		"effects.c"
		"light_state.c"
		"controller.c"
		"luxio_error.c"
	INCLUDE_DIRS "."
	REQUIRES
		esp_driver_gpio
		esp_driver_usb_serial_jtag
		esp_driver_ledc
)
