#ifndef LUXIO_LOG_H
#define LUXIO_LOG_H

#include "esp_log.h"

#define LOG_INFO(tag, ...) ESP_LOGI(tag, __VA_ARGS__)
#define LOG_WARN(tag, ...) ESP_LOGW(tag, __VA_ARGS__)
#define LOG_ERROR(tag, ...) ESP_LOGE(tag, __VA_ARGS__)
#define LOG_DEBUG(tag, ...) ESP_LOGD(tag, __VA_ARGS__)
#define LOG_TRACE(tag, ...) ESP_LOGV(tag, __VA_ARGS__)

#endif
