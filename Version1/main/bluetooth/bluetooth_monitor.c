#include "bluetooth_monitor.h"

#include <stdio.h>
#include "bluetooth_scanner.h"
#include "bluetooth_event_log.h"

static unsigned int s_devices_seen;
static bool s_initialized;
static bool s_monitor_running;

void bluetooth_monitor_init(void)
{
    if (s_initialized) return;
    bluetooth_event_log_init();
    s_devices_seen = 0;
    s_monitor_running = false;
    s_initialized = true;
}

esp_err_t bluetooth_monitor_start(void)
{
    esp_err_t err;
    if (!s_initialized) bluetooth_monitor_init();

    if (s_monitor_running) return ESP_ERR_INVALID_STATE;

    s_devices_seen = 0;
    err = bluetooth_scanner_start_continuous_scan();
    if (err == ESP_OK) {
        s_monitor_running = true;
        bluetooth_event_log_add_monitor_started();
        printf("[MONITOR] Surveillance BLE continue démarrée.\n");
    }
    return err;
}

esp_err_t bluetooth_monitor_stop(void)
{
    esp_err_t err;
    if (!s_monitor_running) return ESP_ERR_INVALID_STATE;

    err = bluetooth_scanner_stop_scan();
    if (err == ESP_OK) {
        s_monitor_running = false;
        bluetooth_event_log_add_monitor_stopped();
        printf("[MONITOR] Surveillance BLE arrêtée.\n");
    }
    return err;
}

bool bluetooth_monitor_is_running(void)
{
    return s_monitor_running;
}

void bluetooth_monitor_device_seen(const char *name, const char *address, int rssi)
{
    if (!s_initialized) bluetooth_monitor_init();
    s_devices_seen++;
    bluetooth_event_log_add_device(name, address, rssi);
}

void bluetooth_monitor_scan_finished(void)
{
    if (!s_initialized) bluetooth_monitor_init();
    bluetooth_event_log_add_scan_finished();
    s_monitor_running = false;
}

void bluetooth_monitor_print_summary(void)
{
    printf("\n========== BLE MONITOR ==========\n");
    printf("Etat surveillance : %s\n", s_monitor_running ? "RUNNING" : "STOPPED");
    printf("Annonces reçues   : %u\n", s_devices_seen);
    printf("Evénements stockés: %u\n", (unsigned int)bluetooth_event_log_count());
    printf("Note : les annonces BLE ne prouvent pas l'état de connexion entre deux appareils.\n");
    printf("=================================\n");
}
