#include <stdio.h>
#include <stdlib.h>

#include "effects.h"

#define CHECK(condition)                                                                           \
	do {                                                                                           \
		if (!(condition)) {                                                                        \
			fprintf(stderr, "%s:%d: Failed %s\n", __FILE__, __LINE__, #condition);                 \
			exit(EXIT_FAILURE);                                                                    \
		}                                                                                          \
	} while (0)

static void test_initial_state(void) {
	light_state_t state = light_state_initial();

	CHECK(state.mode == LIGHT_MODE_STATIC);
	CHECK(state.brightness == 0);
	CHECK(state.brightness_known);
}

static void test_valid_brightness(void) {
	light_state_t state = light_state_initial();

	CHECK(light_state_set_brightness(&state, 50));
	CHECK(state.brightness == 50);
	CHECK(state.mode == LIGHT_MODE_STATIC);

	CHECK(light_state_set_brightness(&state, 100));
	CHECK(state.brightness == 100);

	CHECK(light_state_set_brightness(&state, 0));
	CHECK(state.brightness == 0);
}

static void test_invalid_brightness(void) {
	light_state_t state = light_state_initial();

	CHECK(light_state_set_brightness(&state, 50));

	CHECK(!light_state_set_brightness(&state, 101));
	CHECK(!light_state_set_brightness(&state, UINT8_MAX));

	CHECK(state.brightness == 50);
}

static void test_pulse(void) {
	light_state_t state = light_state_initial();

	light_state_start_pulse(&state);

	CHECK(state.mode == LIGHT_MODE_PULSE);
	CHECK(state.brightness == 0);

	for (int step = 1; step <= 600; ++step) {
		CHECK(effects_pulse_step(&state));

		int phase = step % 200;
		int expected = phase <= 100 ? phase : 200 - phase;

		CHECK(state.brightness == expected);
	}
}

static void test_stop_effect(void) {
	light_state_t state = light_state_initial();

	light_state_start_pulse(&state);

	for (int i = 0; i < 25; i++) {
		CHECK(effects_pulse_step(&state));
	}

	light_state_stop_effect(&state);

	CHECK(state.mode == LIGHT_MODE_STATIC);
	CHECK(state.brightness == 25);
	CHECK(!effects_pulse_step(&state));
}

static void test_manual_override(void) {
	light_state_t state = light_state_initial();

	light_state_start_pulse(&state);
	CHECK(effects_pulse_step(&state));
	CHECK(light_state_set_brightness(&state, 75));

	CHECK(state.mode == LIGHT_MODE_STATIC);
	CHECK(state.brightness == 75);
	CHECK(!effects_pulse_step(&state));
}

static void test_fault_state(void) {
	light_state_t state = light_state_initial();

	state.mode = LIGHT_MODE_FAULT;
	state.brightness_known = false;

	CHECK(!effects_pulse_step(&state));

	light_state_stop_effect(&state);

	CHECK(state.mode == LIGHT_MODE_FAULT);
	CHECK(!state.brightness_known);
}

int main(void) {
	test_initial_state();
	test_valid_brightness();
	test_invalid_brightness();
	test_pulse();
	test_stop_effect();
	test_manual_override();
	test_fault_state();

	printf("All tests passed\n");

	return EXIT_SUCCESS;
}
