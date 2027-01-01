#include "light_state.h"

light_state_t light_state_initial(void) {
	return (light_state_t){
		.mode = LIGHT_MODE_STATIC, .brightness = 0, .brightness_known = true, .pulse_direction = 1};
}

bool light_state_set_brightness(light_state_t* state, light_brightness_t brightness) {
	if (brightness > 100) {
		return false;
	}

	state->mode = LIGHT_MODE_STATIC;
	state->brightness = brightness;
	state->brightness_known = true;

	return true;
}

void light_state_start_pulse(light_state_t* state) {
	state->mode = LIGHT_MODE_PULSE;
	state->brightness = 0;
	state->pulse_direction = 1;
}

void light_state_stop_effect(light_state_t* state) {
	if (state->mode == LIGHT_MODE_PULSE) {
		state->mode = LIGHT_MODE_STATIC;
	}
}
