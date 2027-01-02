#ifndef LUXIO_LIGHT_STATE_H
#define LUXIO_LIGHT_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "luxio_light_types.h"

typedef struct {
	light_mode_t mode;
	light_brightness_t brightness;
	bool brightness_known;
	int8_t pulse_direction;
} light_state_t;

light_state_t light_state_initial(void);

bool light_state_set_brightness(light_state_t* state, light_brightness_t brightness);

void light_state_start_pulse(light_state_t* state);
void light_state_stop_effect(light_state_t* state);

#endif
