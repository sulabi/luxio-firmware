#include <stddef.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/usb_serial_jtag.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN GPIO_NUM_9
#define LED_FREQ_HZ 5000
#define LED_MAX_DUTY 255

#define LED_MODE LEDC_LOW_SPEED_MODE
#define LED_TIMER LEDC_TIMER_0
#define LED_CHANNEL LEDC_CHANNEL_0
#define LED_RESOLUTION LEDC_TIMER_8_BIT

#define QUIT 0x18 // CTRL_X

static const char* TAG = "light";
static TaskHandle_t light_pulse_handle = NULL;

static void cli_task(void* arg) {
	uint8_t input;

	while (1) {
		int received = usb_serial_jtag_read_bytes(&input, 1, pdMS_TO_TICKS(100));

		if (received == 1 && input == QUIT) {
			xTaskNotifyGive(light_pulse_handle);
			break;
		}
	}

	vTaskDelete(NULL);
}

static void light_init(void) {
	ledc_timer_config_t timer = {.speed_mode = LED_MODE,
								 .timer_num = LED_TIMER,
								 .duty_resolution = LED_RESOLUTION,
								 .freq_hz = LED_FREQ_HZ,
								 .clk_cfg = LEDC_AUTO_CLK

	};

	ESP_ERROR_CHECK(ledc_timer_config(&timer));

	ledc_channel_config_t channel = {
		.gpio_num = LED_PIN,
		.speed_mode = LED_MODE,
		.channel = LED_CHANNEL,
		.timer_sel = LED_TIMER,
		.duty = 0,
		.hpoint = 0,
	};

	ESP_ERROR_CHECK(ledc_channel_config(&channel));
}

static esp_err_t light_set_brightness(uint8_t brightness) {
	if (brightness > 100) {
		return ESP_ERR_INVALID_ARG;
	}

	uint32_t duty = (brightness * LED_MAX_DUTY) / 100;

	esp_err_t err = ledc_set_duty(LED_MODE, LED_CHANNEL, duty);

	if (err != ESP_OK) {
		return err;
	}

	return ledc_update_duty(LED_MODE, LED_CHANNEL);
}

static void light_pulse_task(void* arg) {
	int direction = 1;
	int brightness = 0;

	while (1) {
		ESP_ERROR_CHECK(light_set_brightness(brightness));
		if (brightness % 10 == 0) {
			ESP_LOGI(TAG, "BRIGHT %d%%", brightness);
		}

		if (brightness == 100 || brightness == 0) {
			direction = brightness == 0 ? 1 : -1;
		}

		brightness += direction;

		if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(20))) {
			break;
		};
	}

	ESP_ERROR_CHECK(light_set_brightness(0));
	ESP_LOGI(TAG, "Stopped light pulse task");

	vTaskDelete(NULL);
}

void app_main(void) {
	light_init();

	usb_serial_jtag_driver_config_t config = {
		.rx_buffer_size = 256,
		.tx_buffer_size = 256,
	};

	ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&config));

	BaseType_t result = xTaskCreate(light_pulse_task, "light", 2048, NULL, 5, &light_pulse_handle);

	if (result != pdPASS) {
		ESP_LOGE(TAG, "Failed to create the light task");
		return;
	}

	result = xTaskCreate(cli_task, "cli", 2048, NULL, 5, NULL);
	if (result != pdPASS) {
		vTaskDelete(light_pulse_handle);
		light_pulse_handle = NULL;

		ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 0));
		ESP_LOGE(TAG, "Failed to create CLI task");
		return;
	}
}
