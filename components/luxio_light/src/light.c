#include "light.h"

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/ledc.h"

#define LED_PIN GPIO_NUM_9
#define LED_FREQ_HZ 5000
#define LED_MAX_DUTY 255

#define LED_MODE LEDC_LOW_SPEED_MODE
#define LED_TIMER LEDC_TIMER_0
#define LED_CHANNEL LEDC_CHANNEL_0
#define LED_RESOLUTION LEDC_TIMER_8_BIT

esp_err_t light_init(void) {
	ledc_timer_config_t timer = {.speed_mode = LED_MODE,
								 .timer_num = LED_TIMER,
								 .duty_resolution = LED_RESOLUTION,
								 .freq_hz = LED_FREQ_HZ,
								 .clk_cfg = LEDC_AUTO_CLK

	};

	esp_err_t err = ledc_timer_config(&timer);

	if (err != ESP_OK) {
		return err;
	}

	ledc_channel_config_t channel = {
		.gpio_num = LED_PIN,
		.speed_mode = LED_MODE,
		.channel = LED_CHANNEL,
		.timer_sel = LED_TIMER,
		.duty = 0,
		.hpoint = 0,
	};

	err = ledc_channel_config(&channel);

	if (err != ESP_OK) {
		return err;
	}

	return ledc_fade_func_install(0);
}

esp_err_t light_set_brightness(uint8_t brightness) {
	if (brightness > 100) {
		return ESP_ERR_INVALID_ARG;
	}

	uint32_t duty = (brightness * LED_MAX_DUTY) / 100;

	return ledc_set_duty_and_update(LED_MODE, LED_CHANNEL, duty, 0);
}

esp_err_t light_off(void) {
	return light_set_brightness(0);
}

esp_err_t light_stop(void) {
	return ledc_stop(LED_MODE, LED_CHANNEL, 0);
}
