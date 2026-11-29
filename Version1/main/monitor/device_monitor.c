#include "device_monitor.h"
#include <stdio.h>

static unsigned int wifi_count;
static unsigned int ble_count;

// Réinitialise les compteurs des appareils surveillés.
void device_monitor_reset(void)
{
    wifi_count = 0;
    ble_count = 0;
}

// Incrémente le nombre de réseaux Wi-Fi détectés.
void device_monitor_add_wifi(void) { wifi_count++; }

// Incrémente le nombre d'appareils BLE observés.
void device_monitor_add_ble(void) { ble_count++; }

// Affiche un résumé des réseaux Wi-Fi et appareils BLE détectés.
void device_monitor_print_summary(void)
{
    printf("\n[DEVICES] Réseaux Wi-Fi détectés : %u | Appareils BLE observés : %u\n",
           wifi_count, ble_count);
}