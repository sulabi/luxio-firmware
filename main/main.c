#include "controller.h"
#include "luxio_error.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char* TAG = "luxio";

void app_main(void) {
	esp_err_t err = light_controller_init();

	if (luxio_error_if_failed(err, TAG, "Failed to init controller")) {
		return;
	}
	err = light_controller_start_pulse();

	if (luxio_error_if_failed(err, TAG, "Failed to start pulse")) {
		return;
	}

	vTaskDelay(pdMS_TO_TICKS(6000));

	err = light_controller_set_brightness(50);

	if (luxio_error_if_failed(err, TAG, "Failed to set brighness")) {
		return;
	}

	vTaskDelay(pdMS_TO_TICKS(3000));

	err = light_controller_off();
	luxio_error_if_failed(err, TAG, "Failed to turn off light");
}
