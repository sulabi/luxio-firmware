#include "luxio_error.h"

#include <stdarg.h>
#include <stdio.h>

#include "luxio_log.h"

#define ERROR_MESSAGE_SIZE 160

static void log_failure(esp_err_t err, const char* tag, bool warning, const char* format,
						va_list args) {

	char message[ERROR_MESSAGE_SIZE];

	int written = vsnprintf(message, sizeof(message), format, args);

	const char* context = written < 0 ? "Failed to format error msg" : message;

	if (warning) {
		LOG_WARN(tag, "%s: %s", context, esp_err_to_name(err));
	} else {
		LOG_ERROR(tag, "%s: %s", context, esp_err_to_name(err));
	}
}

bool luxio_error_if_failed(esp_err_t err, const char* tag, const char* format, ...) {
	if (err == ESP_OK) {
		return false;
	}

	va_list args;

	va_start(args, format);
	log_failure(err, tag, false, format, args);
	va_end(args);

	return true;
}

bool luxio_error_warn_if_failed(esp_err_t err, const char* tag, const char* format, ...) {
	if (err == ESP_OK) {
		return false;
	}

	va_list args;

	va_start(args, format);
	log_failure(err, tag, true, format, args);
	va_end(args);

	return true;
}
