#ifndef BLUETOOTH_MONITOR_H
#define BLUETOOTH_MONITOR_H

#include "esp_err.h"
#include <stdbool.h>

void bluetooth_monitor_init(void);
esp_err_t bluetooth_monitor_start(void);
esp_err_t bluetooth_monitor_stop(void);
bool bluetooth_monitor_is_running(void);

void bluetooth_monitor_device_seen(const char *name, const char *address, int rssi);
void bluetooth_monitor_scan_finished(void);
void bluetooth_monitor_print_summary(void);

#endif
