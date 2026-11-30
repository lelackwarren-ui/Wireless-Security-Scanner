#ifndef BLUETOOTH_DISCONNECT_H
#define BLUETOOTH_DISCONNECT_H

#include "esp_err.h"
#include <stdbool.h>

/*
 * Demande au programme hôte Ubuntu d'effectuer une déconnexion contrôlée
 * entre les deux appareils du laboratoire.
 *
 * IMPORTANT : cette fonction émet une demande de protocole sur la console.
 * Elle ne coupe pas elle-même une connexion Bluetooth externe.
 */
esp_err_t bluetooth_disconnect_request(unsigned int duration_minutes);
bool bluetooth_disconnect_is_pending(void);
void bluetooth_disconnect_host_result(bool disconnected, bool reconnected);

#endif
