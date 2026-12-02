#include "network_info.h"
#include <stdio.h>
#include "esp_netif.h"
#include "esp_mac.h"
#include "esp_wifi.h"

/* Affiche les informations réseau d'une interface : adresse IP,
 * masque, passerelle et adresse MAC lorsqu'elles sont disponibles. */
static void print_interface(const char *label, esp_netif_t *netif, wifi_interface_t iface)
{
    if (!netif) {
        printf("%s : interface indisponible\n", label);
        return;
    }
    esp_netif_ip_info_t ip = {0};
    uint8_t mac[6] = {0};
    esp_err_t e = esp_netif_get_ip_info(netif, &ip);
    esp_err_t m = esp_wifi_get_mac(iface, mac);
    printf("\nInterface: %s\n", label);
    printf("Status   : %s\n", e == ESP_OK && ip.ip.addr ? "UP" : "DOWN / sans IP");
    if (e == ESP_OK) {
        printf("inet     : " IPSTR "\n", IP2STR(&ip.ip));
        printf("netmask  : " IPSTR "\n", IP2STR(&ip.netmask));
        printf("gateway  : " IPSTR "\n", IP2STR(&ip.gw));
    }
    if (m == ESP_OK) printf("ether    : " MACSTR "\n", MAC2STR(mac));
}

void network_info_print_ip_addr(void)
{
    printf("\n========== IP ADDR ==========\n");
    print_interface("WIFI_STA", esp_netif_get_handle_from_ifkey("WIFI_STA_DEF"), WIFI_IF_STA);
    print_interface("WIFI_AP", esp_netif_get_handle_from_ifkey("WIFI_AP_DEF"), WIFI_IF_AP);
    printf("=============================\n");
}
