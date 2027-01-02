set(SOURCES)

if(CONFIG_LUXIO_DEBUG_CLI)
	list(APPEND SOURCES "src/cli.c")
endif()

idf_component_register(
	SRCS ${SOURCES}

	INCLUDE_DIRS "include"

	REQUIRES
		esp_common

	PRIV_REQUIRES
		luxio_light
		luxio_diagnostics
		esp_driver_usb_serial_jtag
		freertos
)
