#include <stddef.h>
#include <stdio.h>

#include "FreeRTOSConfig.h"
#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "hal/gpio_types.h"
#include "portmacro.h"

#define LED_PIN GPIO_NUM_9
#define BLINK_MS 500
#define QUIT 0x18 // CTRL_X

static const char* TAG = "light";
static TaskHandle_t light_handle = NULL;

static void delay_ms(uint32_t sleepMS) {
	vTaskDelay(pdMS_TO_TICKS(sleepMS));
}

static void light_task(void* arg) {
	bool level = false;

	while (1) {
		level = !level;

		ESP_ERROR_CHECK(gpio_set_level(LED_PIN, level));
		ESP_LOGI(TAG, "LED %s", level ? "ON" : "OFF");

		if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(BLINK_MS))) {
			break;
		}
	}

	ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 0));
	ESP_LOGI(TAG, "Stopped light task");

	vTaskDelete(NULL);
}

static void cli_task(void* arg) {
	uint8_t input;

	while (1) {
		int received = usb_serial_jtag_read_bytes(&input, 1, pdMS_TO_TICKS(100));

		if (received == 1 && input == QUIT) {
			xTaskNotifyGive(light_handle);
		}
	}

	vTaskDelete(NULL);
}

void app_main(void) {
	ESP_ERROR_CHECK(gpio_reset_pin(LED_PIN));
	ESP_ERROR_CHECK(gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT));

	usb_serial_jtag_driver_config_t config = {
		.rx_buffer_size = 256,
		.tx_buffer_size = 256,
	};

	ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&config));

	BaseType_t result = xTaskCreate(light_task, "light", 2048, NULL, 5, &light_handle);

	if (result != pdPASS) {
		ESP_LOGE(TAG, "Failed to create the light task");
		return;
	}

	result = xTaskCreate(cli_task, "cli", 2048, NULL, 5, NULL);
	if (result != pdPASS) {
		vTaskDelete(light_handle);
		light_handle = NULL;

		ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 0));
		ESP_LOGE(TAG, "Failed to create CLI task");
		return;
	}
}
