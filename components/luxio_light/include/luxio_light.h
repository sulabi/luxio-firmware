#ifndef LUXIO_CONTROLLER_H
#define LUXIO_CONTROLLER_H

#include "esp_err.h"
#include "luxio_light_types.h"

typedef struct {
	light_mode_t mode;
	light_brightness_t brightness;
	bool brightness_known;
	esp_err_t last_error;
} light_status_t;

esp_err_t light_controller_init(void);

esp_err_t light_controller_set_brightness(light_brightness_t brightness);
esp_err_t light_controller_off(void);

esp_err_t light_controller_start_pulse(void);
esp_err_t light_controller_stop_effect(void);

esp_err_t light_controller_get_status(light_status_t* status);

#endif
