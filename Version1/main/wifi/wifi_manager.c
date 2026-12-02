#include "wifi_manager.h"
#include <stdio.h>
#include <string.h>
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_log.h"

static const char *TAG = "WIFI_MANAGER";
static bool s_connected; // Mémorise l'état de connexion demandé par le gestionnaire.

/* wifi_scanner_init() doit avoir été appelé avant ce module.
 * Ce gestionnaire configure la connexion Wi-Fi en mode client. */
esp_err_t wifi_manager_connect(const char *ssid, const char *password)
{
    if (!ssid || ssid[0] == '\0' || strlen(ssid) > 32 ||
        (password && strlen(password) > 64)) return ESP_ERR_INVALID_ARG;

    wifi_config_t cfg = {0};
    strlcpy((char *)cfg.sta.ssid, ssid, sizeof(cfg.sta.ssid));
    if (password) strlcpy((char *)cfg.sta.password, password, sizeof(cfg.sta.password));

    wifi_mode_t current_mode = WIFI_MODE_STA;
    esp_err_t err = esp_wifi_get_mode(&current_mode);
    if (err != ESP_OK) return err;
    /* Ne pas désactiver le point d'accès si APSTA est déjà actif. */
    if (current_mode != WIFI_MODE_APSTA && current_mode != WIFI_MODE_AP) {
        err = esp_wifi_set_mode(WIFI_MODE_STA);
        if (err != ESP_OK) return err;
    } else if (current_mode == WIFI_MODE_AP) {
        err = esp_wifi_set_mode(WIFI_MODE_APSTA);
        if (err != ESP_OK) return err;
    }
    err = esp_wifi_set_config(WIFI_IF_STA, &cfg);
    if (err != ESP_OK) return err;
    s_connected = false;
    err = esp_wifi_connect();
    if (err == ESP_OK) ESP_LOGI(TAG, "Connexion demandee au SSID: %s", ssid);
    return err;
}

/* Coupe la connexion Wi-Fi et réinitialise l'état enregistré. */
esp_err_t wifi_manager_disconnect(void)
{
    s_connected = false;
    return esp_wifi_disconnect();
}

/* Vérifie directement la connexion auprès du pilote Wi-Fi. */
bool wifi_manager_is_connected(void)
{
    wifi_ap_record_t ap;
    s_connected = (esp_wifi_sta_get_ap_info(&ap) == ESP_OK);
    return s_connected;
}

/* Affiche l'état de la connexion, le SSID et la puissance du signal. */
void wifi_manager_print_status(void)
{
    wifi_ap_record_t ap;
    if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) {
        printf("Wi-Fi : CONNECTED\nSSID : %s\nRSSI : %d dBm\n",
               (const char *)ap.ssid, ap.rssi);
    } else {
        printf("Wi-Fi : DISCONNECTED\n");
    }
}
