#include "luxio_cli.h"
#include "luxio_error.h"
#include "luxio_light.h"
#include "luxio_log.h"

#include <stddef.h>
#include <stdint.h>

#include "driver/usb_serial_jtag.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define QUIT 0x18 // CTRL_x
#define READ_TIMEOUT_MS 100
#define CLI_STACK_SIZE 4096
#define CLI_PRIORITY 5

static const char* TAG = "cli";
static TaskHandle_t s_cli_task;

static const char* mode_name(light_mode_t mode) {
	switch (mode) {
	case LIGHT_MODE_STATIC:
		return "static";

	case LIGHT_MODE_PULSE:
		return "pulse";

	case LIGHT_MODE_FAULT:
		return "fault";

	default:
		return "unknown";
	}
}

static void print_status(void) {
	light_status_t status;

	if (luxio_error_if_failed(light_controller_get_status(&status), TAG, "Failed to get status")) {
		return;
	}

	const char* current_mode = mode_name(status.mode);

	if (status.brightness_known) {
		LOG_INFO(TAG, "Mode: %s | Brightness: %u%%", current_mode, (unsigned)status.brightness);
	} else {
		LOG_WARN(TAG, "Mode: %s | Brightness: unknown", current_mode);
	}
}

static void handle_command(uint8_t command) {
	esp_err_t err;

	switch (command) {
	case QUIT:
	case 'x':
	case '0':
		err = light_controller_off();
		break;

	case 'p':
		err = light_controller_start_pulse();
		break;

	case 's':
		err = light_controller_stop_effect();
		break;

	case 'f':
		err = light_controller_set_brightness(100);
		break;

	case 'i':
		print_status();
		return;

	default:
		if (command >= '1' && command <= '9') {
			light_brightness_t brightness = (command - '0') * 10;

			err = light_controller_set_brightness(brightness);
		} else {
			return;
		}
	}

	if (luxio_error_if_failed(err, TAG, "Command failed")) {
		return;
	}

	print_status();
}

static void cli_task(void* arg) {
	(void)arg;

	bool read_failed = false;

	for (;;) {
		uint8_t command;

		int recieved =
			usb_serial_jtag_read_bytes(&command, sizeof(command), pdMS_TO_TICKS(READ_TIMEOUT_MS));

		if (recieved < 0) {
			if (!read_failed) {
				LOG_WARN(TAG, "USB read failed");
			}

			read_failed = true;
			vTaskDelay(pdMS_TO_TICKS(READ_TIMEOUT_MS));
			continue;
		}

		read_failed = false;

		if (recieved == 1) {
			handle_command(command);
		}
	}
}

esp_err_t cli_start(void) {
	if (s_cli_task != NULL) {
		return ESP_ERR_INVALID_STATE;
	}

	if (!usb_serial_jtag_is_driver_installed()) {
		usb_serial_jtag_driver_config_t config = {.rx_buffer_size = 256, .tx_buffer_size = 256};

		esp_err_t err = usb_serial_jtag_driver_install(&config);

		if (err != ESP_OK) {
			return err;
		}
	}

	BaseType_t result =
		xTaskCreate(cli_task, "debug_cli", CLI_STACK_SIZE, NULL, CLI_PRIORITY, &s_cli_task);

	return result == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}
