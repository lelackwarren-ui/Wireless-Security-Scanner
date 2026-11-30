#include "bluetooth_disconnect.h"

#include <stdio.h>
#include "bluetooth_event_log.h"

#define BT_DISCONNECT_MAX_MINUTES 60

static bool s_request_pending;

esp_err_t bluetooth_disconnect_request(unsigned int duration_minutes)
{
    if (s_request_pending) return ESP_ERR_INVALID_STATE;
    if (duration_minutes == 0 || duration_minutes > BT_DISCONNECT_MAX_MINUTES) {
        return ESP_ERR_INVALID_ARG;
    }

    /*
     * Protocole à consommer par le futur service hôte Ubuntu/BlueZ.
     * Aucun paquet de brouillage ou de déconnexion radio n'est envoyé.
     */
    printf("\n[HOST_REQUEST] BLE_LAB_DISCONNECT duration_minutes=%u\n",
           duration_minutes);
    printf("[INFO] En attente du service Ubuntu/BlueZ.\n");

    bluetooth_event_log_add_disconnect_request(duration_minutes);
    s_request_pending = true;
    return ESP_OK;
}

bool bluetooth_disconnect_is_pending(void)
{
    return s_request_pending;
}

void bluetooth_disconnect_host_result(bool disconnected, bool reconnected)
{
    if (disconnected) {
        printf("[HOST_EVENT] Connexion interrompue et confirmée par Ubuntu.\n");
    } else {
        printf("[HOST_EVENT] Déconnexion non confirmée.\n");
    }

    if (reconnected) {
        printf("[HOST_EVENT] Reconnexion confirmée par Ubuntu.\n");
        s_request_pending = false;
    } else if (disconnected) {
        printf("[HOST_EVENT] Reconnexion non confirmée ou encore en attente.\n");
    } else {
        s_request_pending = false;
    }
}
