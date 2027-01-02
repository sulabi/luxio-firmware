set(SOURCES
	"main.c"
	"light.c"
	"effects.c"
	"light_state.c"
	"controller.c"
	"luxio_error.c"
)
if (CONFIG_LUXIO_DEBUG_CLI)
	list(APPEND SOURCES "cli.c")
endif()

idf_component_register(
	SRCS ${SOURCES}
	INCLUDE_DIRS "."
	REQUIRES
		esp_driver_gpio
		esp_driver_usb_serial_jtag
		esp_driver_ledc
		freertos
		esp_common
		log
)
