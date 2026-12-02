/* Gestionnaire de pings ICMP : résolution du hôte, lancement de la session
 * et affichage des réponses ainsi que des statistiques finales. */
#include "ping_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "esp_ping.h"
#include "ping/ping_sock.h"
#include "lwip/inet.h"
#include "lwip/ip_addr.h"
#include <netdb.h>
#include <arpa/inet.h>
#include "esp_netif.h"

typedef struct { uint32_t sent, received; } ping_stats_t;

static void on_ping_success(esp_ping_handle_t hdl, void *args)
{
    uint16_t seq = 0;
    uint32_t time_ms = 0;
    uint8_t ttl = 0;

    esp_ping_get_profile(hdl, ESP_PING_PROF_SEQNO, &seq, sizeof(seq));
    esp_ping_get_profile(hdl, ESP_PING_PROF_TIMEGAP, &time_ms, sizeof(time_ms));
    esp_ping_get_profile(hdl, ESP_PING_PROF_TTL, &ttl, sizeof(ttl));

    printf("Reply seq=%u time=%" PRIu32 " ms TTL=%u\n",
           (unsigned int)seq, time_ms, (unsigned int)ttl);
}
static void on_ping_timeout(esp_ping_handle_t hdl, void *args)
{
    uint16_t seq = 0;

    esp_ping_get_profile(hdl, ESP_PING_PROF_SEQNO,
                         &seq, sizeof(seq));

    printf("Request timeout: seq=%u\n", (unsigned int)seq);
}

static void on_ping_end(esp_ping_handle_t hdl, void *args)
{
    ping_stats_t *s = (ping_stats_t *)args;

    uint32_t transmitted = 0;
    uint32_t received = s->received;
    uint32_t packet_loss = 0;

    esp_ping_get_profile(hdl, ESP_PING_PROF_REQUEST,
                         &transmitted, sizeof(transmitted));

    if (transmitted > 0) {
        packet_loss = ((transmitted - received) * 100U) / transmitted;
    }

    printf("\n--- ping statistics ---\n"
           "%" PRIu32 " transmitted, "
           "%" PRIu32 " received, "
           "%" PRIu32 "%% packet loss\n",
           transmitted,
           received,
           packet_loss);
}

esp_err_t ping_manager_start(const char *host, uint32_t count)
{
    if (!host || !host[0] || strlen(host) >= 64 || count == 0 || count > 20)
        return ESP_ERR_INVALID_ARG;
    if (!esp_netif_get_handle_from_ifkey("WIFI_STA_DEF")) return ESP_ERR_INVALID_STATE;
    ping_stats_t *stats = calloc(1, sizeof(*stats));
    if (!stats) return ESP_ERR_NO_MEM;
    esp_ping_config_t cfg = ESP_PING_DEFAULT_CONFIG();
    cfg.count = count;
    cfg.interval_ms = 1000;
    cfg.timeout_ms = 1000;
    ip_addr_t target;
    if (ipaddr_aton(host, &target)) {
        cfg.target_addr = target;
    } else {
        /* Resolution DNS IPv4 avant le lancement de la session ICMP. */
        struct addrinfo hints = {0};
        struct addrinfo *result = NULL;
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        if (getaddrinfo(host, NULL, &hints, &result) != 0 || !result) {
            if (result) freeaddrinfo(result);
            free(stats);
            return ESP_ERR_NOT_FOUND;
        }
        struct sockaddr_in *addr = (struct sockaddr_in *)result->ai_addr;
        ip4_addr_t ipv4;
        ipv4.addr = addr->sin_addr.s_addr;
        IP_ADDR4(&cfg.target_addr, ip4_addr1(&ipv4), ip4_addr2(&ipv4),
                 ip4_addr3(&ipv4), ip4_addr4(&ipv4));
        freeaddrinfo(result);
    }
    esp_ping_callbacks_t cb = { .on_ping_success = on_ping_success,
        .on_ping_timeout = on_ping_timeout, .on_ping_end = on_ping_end, .cb_args = stats };
    esp_ping_handle_t handle = NULL;
    esp_err_t err = esp_ping_new_session(&cfg, &cb, &handle);
    if (err != ESP_OK) { free(stats); return err; }
    printf("PING %s (%u packets)\n", host, (unsigned)count);
    err = esp_ping_start(handle);
    if (err != ESP_OK) { esp_ping_delete_session(handle); free(stats); }
    return err;
}
