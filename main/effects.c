#include "effects.h"

bool effects_pulse_step(light_state_t* state) {
	if (state->mode != LIGHT_MODE_PULSE) {
		return false;
	}

	switch (state->brightness) {
	case 0:
		state->pulse_direction = 1;
		break;
	case 100:
		state->pulse_direction = -1;
		break;
	}

	state->brightness += state->pulse_direction;
	return true;
}
