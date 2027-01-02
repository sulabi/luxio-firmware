idf_component_register(
	SRCS
		"src/controller.c"
		"src/light.c"
		"src/light_state.c"
		"src/effects.c"
	
	INCLUDE_DIRS "include"
	PRIV_INCLUDE_DIRS "private_include"

	REQUIRES
		esp_common

	PRIV_REQUIRES
		esp_driver_gpio
		esp_driver_ledc
		freertos
		luxio_diagnostics
)
