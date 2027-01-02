#include "luxio_light.h"
#include "effects.h"
#include "light.h"
#include "luxio_error.h"

#include <stddef.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define EFFECT_INTERVAL_MS 20
#define WORKER_STACK_SIZE 4096
#define WORKER_PRIORITY 5

static const char* const TAG = "controller";

static light_state_t s_state;
static esp_err_t s_last_err;
static SemaphoreHandle_t s_mutex;
static TaskHandle_t s_worker;

static esp_err_t lock_controller(void) {
	if (s_worker == NULL || s_mutex == NULL) {
		return ESP_ERR_INVALID_STATE;
	}

	return xSemaphoreTake(s_mutex, portMAX_DELAY) == pdTRUE ? ESP_OK : ESP_ERR_TIMEOUT;
}

static esp_err_t apply_state(light_state_t next) {
	esp_err_t err = light_set_brightness(next.brightness);

	if (err != ESP_OK) {
		luxio_error_if_failed(err, TAG, "PWM update failed");

		esp_err_t stop_err = light_stop();

		s_state.mode = LIGHT_MODE_FAULT;
		s_state.brightness = stop_err == ESP_OK;
		if (s_state.brightness_known) {
			s_state.brightness = 0;
		}

		s_last_err = err;

		if (stop_err != ESP_OK) {
			luxio_error_if_failed(stop_err, TAG, "Failed to stop PWM");
		}

		return err;
	}

	s_state = next;
	s_last_err = ESP_OK;

	return ESP_OK;
}

static void effect_worker(void* arg) {
	(void)arg;

	const TickType_t interval = pdMS_TO_TICKS(EFFECT_INTERVAL_MS);

	for (;;) {
		if (xSemaphoreTake(s_mutex, portMAX_DELAY) != pdTRUE) {
			continue;
		}

		bool active = s_state.mode == LIGHT_MODE_PULSE;

		xSemaphoreGive(s_mutex);

		TickType_t timeout = active ? (interval > 0 ? interval : 1) : portMAX_DELAY;

		if (ulTaskNotifyTake(pdTRUE, timeout) != 0) {
			continue;
		}

		if (xSemaphoreTake(s_mutex, portMAX_DELAY) != pdTRUE) {
			continue;
		}

		light_state_t next = s_state;

		if (effects_pulse_step(&next)) {
			(void)apply_state(next);
		}

		xSemaphoreGive(s_mutex);
	}
}

esp_err_t light_controller_init(void) {
	if (s_mutex != NULL) {
		return ESP_ERR_INVALID_STATE;
	}

	s_mutex = xSemaphoreCreateMutex();

	if (s_mutex == NULL) {
		return ESP_ERR_NO_MEM;
	}

	esp_err_t err = light_init();

	if (luxio_error_if_failed(err, TAG, "Failed to init light")) {
		vSemaphoreDelete(s_mutex);
		s_mutex = NULL;

		return err;
	}

	s_state = light_state_initial();
	s_last_err = ESP_OK;

	BaseType_t result = xTaskCreate(effect_worker, "light_effect", WORKER_STACK_SIZE, NULL,
									WORKER_PRIORITY, &s_worker);

	if (result != pdPASS) {
		err = light_stop();

		luxio_error_if_failed(err, TAG, "Failed to stop PWM");

		vSemaphoreDelete(s_mutex);
		s_mutex = NULL;
		s_worker = NULL;

		return ESP_ERR_NO_MEM;
	}

	return ESP_OK;
}

// wrapper funcs

esp_err_t light_controller_set_brightness(light_brightness_t brightness) {
	if (brightness > 100) {
		return ESP_ERR_INVALID_ARG;
	}

	esp_err_t err = lock_controller();

	if (luxio_error_if_failed(err, TAG, "Failed to lock controller")) {
		return err;
	}

	light_state_t next = s_state;

	(void)light_state_set_brightness(&next, brightness);

	err = apply_state(next);

	xTaskNotifyGive(s_worker);
	xSemaphoreGive(s_mutex);

	return err;
}

esp_err_t light_controller_off(void) {
	return light_controller_set_brightness(0);
}

esp_err_t light_controller_start_pulse(void) {
	esp_err_t err = lock_controller();

	if (luxio_error_if_failed(err, TAG, "Failed to lock controller")) {
		return err;
	}

	light_state_t next = s_state;
	light_state_start_pulse(&next);

	err = apply_state(next);

	xTaskNotifyGive(s_worker);
	xSemaphoreGive(s_mutex);

	return err;
}

esp_err_t light_controller_stop_effect(void) {
	esp_err_t err = lock_controller();

	if (luxio_error_if_failed(err, TAG, "Failed to lock controller")) {
		return err;
	}

	if (s_state.mode == LIGHT_MODE_FAULT) {
		xSemaphoreGive(s_mutex);
		return ESP_ERR_INVALID_STATE;
	}

	light_state_stop_effect(&s_state);

	xTaskNotifyGive(s_worker);
	xSemaphoreGive(s_mutex);

	return ESP_OK;
}

esp_err_t light_controller_get_status(light_status_t* status) {
	if (status == NULL) {
		return ESP_ERR_INVALID_ARG;
	}

	esp_err_t err = lock_controller();

	if (luxio_error_if_failed(err, TAG, "Failed to lock controller")) {
		return err;
	}

	*status = (light_status_t){.mode = s_state.mode,
							   .brightness = s_state.brightness,
							   .last_error = s_last_err,
							   .brightness_known = s_state.brightness_known};

	xSemaphoreGive(s_mutex);

	return ESP_OK;
}
