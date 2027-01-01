#include "cli.h"
#include "luxio_log.h"

#include <stdint.h>

#include "driver/usb_serial_jtag.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define QUIT 0x18 // CTRL_x
#define READ_TIMEOUT_MS 100

static const char* TAG = "cli";

esp_err_t cli_init(void) {

	if (usb_serial_jtag_is_driver_installed()) {
		return ESP_OK;
	}

	usb_serial_jtag_driver_config_t config = {.rx_buffer_size = 256, .tx_buffer_size = 256};

	return usb_serial_jtag_driver_install(&config);
}

void cli_task(void* arg) {
	TaskHandle_t target = (TaskHandle_t)arg;
	uint8_t input;

	LOG_INFO(TAG, "Press Ctrl+X to stop");
	while (1) {
		int recieved = usb_serial_jtag_read_bytes(&input, 1, pdMS_TO_TICKS(READ_TIMEOUT_MS));

		if (recieved == 1 && input == QUIT) {
			xTaskNotifyGive(target);
			break;
		}
	}

	LOG_INFO(TAG, "CLI stopped");

	vTaskDelete(NULL);
}
