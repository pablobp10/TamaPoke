#pragma once
#include <stdint.h>
typedef int esp_err_t;
typedef void* nvs_handle_t;
static inline esp_err_t nvs_get_stats(const char*, void*) { return -1; }
