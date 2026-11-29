#include "wifi_ap.h"
#include <stdio.h>
#include <string.h>
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"

// Interface réseau ESP-IDF utilisée par le point d'accès.
static esp_netif_t *s_ap_netif;
// Indique si l'interface du point d'accès a déjà été créée.
static bool s_ap_created;

// Configure et démarre le mode point d'accès avec les paramètres fournis.
esp_err_t wifi_ap_start(const char *ssid, const char *password, unsigned max_clients)
{
    if (!ssid || !ssid[0] || strlen(ssid) > 32 || !password ||
        strlen(password) < 8 || strlen(password) > 63 ||
        max_clients < 1 || max_clients > 10) return ESP_ERR_INVALID_ARG;

    if (!s_ap_created) {
        s_ap_netif = esp_netif_create_default_wifi_ap();
        if (!s_ap_netif) return ESP_FAIL;
        s_ap_created = true;
    }

    wifi_config_t ap = {0};
    strlcpy((char *)ap.ap.ssid, ssid, sizeof(ap.ap.ssid));
    strlcpy((char *)ap.ap.password, password, sizeof(ap.ap.password));
    ap.ap.ssid_len = strlen(ssid);
    ap.ap.channel = 1;
    ap.ap.max_connection = max_clients;
    ap.ap.authmode = WIFI_AUTH_WPA2_PSK;

    esp_err_t err = esp_wifi_set_mode(WIFI_MODE_APSTA);
    if (err != ESP_OK) return err;
    err = esp_wifi_set_config(WIFI_IF_AP, &ap);
    if (err != ESP_OK) return err;
// Arrête le mode point d'accès en revenant au mode station seul.
    return ESP_OK; /* Le pilote est deja demarre par wifi_scanner_init(). */
}

esp_err_t wifi_ap_stop(void)
{
// Affiche la liste des appareils actuellement connectés au point d'accès.
    esp_err_t err = esp_wifi_set_mode(WIFI_MODE_STA);
    return err;
}

void wifi_ap_print_clients(void)
{
    wifi_sta_list_t list = {0};
    esp_err_t err = esp_wifi_ap_get_sta_list(&list);
    if (err != ESP_OK) {
        printf("Impossible de lire les clients AP: %s\n", esp_err_to_name(err));
        return;
    }
    printf("Clients connectes: %u\n", (unsigned)list.num);
    for (int i = 0; i < list.num; ++i) {
        printf("%02X:%02X:%02X:%02X:%02X:%02X  RSSI %d dBm\n",
               list.sta[i].mac[0], list.sta[i].mac[1], list.sta[i].mac[2],
               list.sta[i].mac[3], list.sta[i].mac[4], list.sta[i].mac[5],
               list.sta[i].rssi);
    }
}
