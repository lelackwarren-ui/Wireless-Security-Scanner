#include "wifi_sharing.h"
#include <stdio.h>
#include "esp_netif.h"
#include "esp_log.h"

/*
 * Le NAT depend de la version ESP-IDF et des options lwIP du projet.
 * Active CONFIG_LWIP_IP_FORWARD et CONFIG_LWIP_IPV4_NAPT dans menuconfig
 * si ces options existent dans ta version. Le point d'acces doit deja etre actif.
 */
esp_err_t wifi_sharing_start(void)
{
#if defined(CONFIG_LWIP_IP_FORWARD) && defined(CONFIG_LWIP_IPV4_NAPT)
    esp_netif_t *ap = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
    if (!ap) return ESP_ERR_INVALID_STATE;
    esp_err_t err = esp_netif_napt_enable(ap);
    if (err == ESP_OK) printf("NAT active sur WIFI_AP_DEF.\n");
    return err;
#else
    printf("NAT non compile: active le forwarding/NAPT lwIP dans menuconfig.\n");
    return ESP_ERR_NOT_SUPPORTED;
#endif
}

esp_err_t wifi_sharing_stop(void)
{
#if defined(CONFIG_LWIP_IP_FORWARD) && defined(CONFIG_LWIP_IPV4_NAPT)
    esp_netif_t *ap = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
    if (!ap) return ESP_ERR_INVALID_STATE;
    return esp_netif_napt_disable(ap);
#else
    return ESP_ERR_NOT_SUPPORTED;
#endif
}
