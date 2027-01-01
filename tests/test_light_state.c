#include <assert.h>
#include <stdio.h>

#include "light_state.h"

int main(void) {
	light_state_t state = light_state_initial();

	assert(state.brightness == 0);
	assert(state.mode == LIGHT_MODE_STATIC);

	bool result = light_state_set_brightness(&state, 75);

	assert(result);
	assert(state.brightness == 75);

	result = light_state_set_brightness(&state, 101);

	assert(!result);
	assert(state.brightness == 75);

	light_state_start_pulse(&state);
	assert(state.mode == LIGHT_MODE_PULSE);

	light_state_stop_effect(&state);
	assert(state.mode == LIGHT_MODE_STATIC);

	printf("All tests passed\n");

	return 0;
}
