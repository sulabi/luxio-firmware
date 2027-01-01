#include "cli.h"
#include "effects.h"
#include "light.h"

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"

#include "esp_log.h"
#include "freertos/task.h"
#include "portmacro.h"

static const char* TAG = "main";

void app_main(void) {
	ESP_ERROR_CHECK(light_init());
	ESP_ERROR_CHECK(cli_init());

	TaskHandle_t pulse_handle = NULL;
	BaseType_t result = xTaskCreate(effects_pulse_task, "pulse", 4096, NULL, 5, &pulse_handle);

	if (result != pdPASS) {
		ESP_LOGE(TAG, "Failed to create pulse task");
		return;
	}

	result = xTaskCreate(cli_task, "cli", 4096, pulse_handle, 5, NULL);

	if (result != pdPASS) {
		xTaskNotifyGive(pulse_handle);
		ESP_LOGE(TAG, "Failed to create cli tas");
		return;
	}
}
