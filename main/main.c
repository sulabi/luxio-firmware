#include "controller.h"

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"

static const char* TAG = "luxio";

void app_main(void) {
	esp_err_t err = light_controller_init();

	if (err != ESP_OK) {
		ESP_LOGE(TAG, "Failed to init controller: %s", esp_err_to_name(err));
		return;
	}

	err = light_controller_start_pulse();

	if (err != ESP_OK) {
		ESP_LOGE(TAG, "Failed to start pulse: %s", esp_err_to_name(err));
		return;
	}

	vTaskDelay(pdMS_TO_TICKS(6000));

	err = light_controller_set_brightness(50);

	if (err != ESP_OK) {
		ESP_LOGE(TAG, "Failed to set brightness");
		return;
	}

	vTaskDelay(pdMS_TO_TICKS(3000));

	err = light_controller_off();
	if (err != ESP_OK) {
		ESP_LOGE(TAG, "Failed to turn off light");
	}
}
