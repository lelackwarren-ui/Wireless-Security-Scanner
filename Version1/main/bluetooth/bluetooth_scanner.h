#ifndef BLUETOOTH_SCANNER_H
#define BLUETOOTH_SCANNER_H

#include "esp_err.h"
#include <stdbool.h>

esp_err_t bluetooth_scanner_init(void);

/* Scan ponctuel de 10 secondes. */
esp_err_t bluetooth_scanner_start_scan(void);
esp_err_t bluetooth_scanner_start_signal_scan(void);
esp_err_t bluetooth_scanner_start_interference_scan(void);

/* Surveillance BLE continue : arrêter avec bluetooth_scanner_stop_scan(). */
esp_err_t bluetooth_scanner_start_continuous_scan(void);
esp_err_t bluetooth_scanner_stop_scan(void);

bool bluetooth_scanner_is_scanning(void);

#endif
