#ifndef LUXIO_LIGHT_H
#define LUXIO_LIGHT_H

#include "esp_err.h"
#include <stdint.h>

esp_err_t light_init(void);
esp_err_t light_set_brightness(uint8_t brightness);
esp_err_t light_off(void);
esp_err_t light_stop(void);

#endif
