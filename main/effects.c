#include "effects.h"
#include "light.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PULSE_INTERVAL_MS 20

static const char* TAG = "effect";

void effects_pulse_task(void* arg) {
	int direction = 1;
	int brightness = 0;

	while (1) {
		if (light_set_brightness(brightness) != ESP_OK) {
			ESP_LOGE(TAG, "Failed to set brightness (%d%%)", brightness);
		}

		if (brightness % 10 == 0) {
			ESP_LOGI(TAG, "BRIGHT %d%%", brightness);
		}

		if (brightness == 100 || brightness == 0) {
			direction = brightness == 0 ? 1 : -1;
		}

		brightness += direction;

		if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(PULSE_INTERVAL_MS))) {
			break;
		};
	}

	if (light_stop() != ESP_OK) {
		ESP_LOGE(TAG, "Failed to stop light");
	}
	ESP_LOGI(TAG, "Stopped pulse");

	vTaskDelete(NULL);
}
