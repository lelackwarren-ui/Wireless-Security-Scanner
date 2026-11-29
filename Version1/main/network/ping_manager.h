#ifndef PING_MANAGER_H
#define PING_MANAGER_H
#include <stdint.h>
#include "esp_err.h"
esp_err_t ping_manager_start(const char *host, uint32_t count);
#endif
