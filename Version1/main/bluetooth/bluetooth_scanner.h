#ifndef BLUETOOTH_SCANNER_H
#define BLUETOOTH_SCANNER_H

#include <stdbool.h>
#include "esp_err.h"

esp_err_t bluetooth_scanner_init(void);

esp_err_t bluetooth_scanner_start(void);
esp_err_t bluetooth_scanner_stop(void);
esp_err_t bluetooth_scanner_start_scan(void);
esp_err_t bluetooth_scanner_save_scan(void);

bool bluetooth_scanner_is_started(void);
bool bluetooth_scanner_is_scanning(void);

#endif