#ifndef LUXIO_ERR_H
#define LUXIO_ERR_H

#include "esp_err.h"

bool if_err(esp_err_t *err, const char *TAG, ...);

	// if (err != ESP_OK) {
	// 	ESP_LOGE(TAG, "Failed to init controller: %s", esp_err_to_name(err));
	// 	return;
	// }


#endif
