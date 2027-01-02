#ifndef LUXIO_ERR_H
#define LUXIO_ERR_H

#include "esp_err.h"
#include <stdbool.h>

bool luxio_error_if_failed(esp_err_t err, const char* tag, const char* format, ...)
	__attribute__((format(printf, 3, 4)));

bool luxio_error_warn_if_failed(esp_err_t err, const char* tag, const char* format, ...)
	__attribute__((format(printf, 3, 4)));

#endif
