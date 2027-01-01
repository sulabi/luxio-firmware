#include <stdio.h>

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"


#define LED_PIN GPIO_NUM_3
#define BLINK_MS 500

static const char *TAG = "light";


static void delay_ms(int sleepMS) {
	vTaskDelay(pdMS_TO_TICKS(sleepMS));
}


void app_main(void) {
	ESP_ERROR_CHECK(gpio_reset_pin(LED_PIN));
	ESP_ERROR_CHECK(gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT));

	while (1) {
		ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 1));
		ESP_LOGI(TAG, "LED ON");
		delay_ms(BLINK_MS);

		ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 0));
		ESP_LOGI(TAG, "LED OFF");
		delay_ms(BLINK_MS);
	}
}
