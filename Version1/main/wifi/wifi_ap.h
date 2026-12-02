#ifndef WIFI_AP_H
#define WIFI_AP_H
#include "esp_err.h"
esp_err_t wifi_ap_start(const char *ssid, const char *password, unsigned max_clients);
esp_err_t wifi_ap_stop(void);
void wifi_ap_print_clients(void);
#endif
