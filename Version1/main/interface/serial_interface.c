#include "serial_interface.h"

/* Bibliothèques standard utilisées pour les chaînes et les affichages. */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* Bibliothèques ESP-IDF nécessaires à l'accès au port UART série. */
#include "driver/uart.h"
#include "esp_vfs_dev.h"
#include "freertos/FreeRTOS.h"

/* =====================================================
   INITIALISATION UART
   ===================================================== */

/*
 * Initialise le pilote UART et redirige l'entrée/sortie standard
 * vers le terminal série de l'ESP32.
 */
void serial_interface_init(void)
{
    /* Installe le pilote UART numéro 0 avec une file de réception de 256 octets. */
    esp_err_t result = uart_driver_install(
        UART_NUM_0,
        256,
        0,
        0,
        NULL,
        0
    );

    /*
     * ESP_ERR_INVALID_STATE signifie que le pilote
     * est déjà installé.
     */
    if (result != ESP_OK && result != ESP_ERR_INVALID_STATE)
    {
        printf("Erreur initialisation UART : %s\n",
               esp_err_to_name(result));
        return;
    }

    /* Utiliser le pilote UART pour les entrées/sorties */
    esp_vfs_dev_uart_use_driver(UART_NUM_0);
}

/* =====================================================
   BANNIERE
   ===================================================== */

/* Affiche la bannière de démarrage et les informations matérielles. */
void serial_print_banner(void)
{
    printf("\n");

    printf(COLOR_CYAN COLOR_BOLD);

    printf("============================================\n");
    printf("       W-TECH WIRELESS SECURITY SCANNER     \n");
    printf("                 VERSION 1                  \n");
    printf("============================================\n");

    printf(COLOR_RESET);

    printf(COLOR_GREEN "SYSTEM STATUS : READY\n" COLOR_RESET);

    printf("HARDWARE : ESP32-WROOM-32\n");
    printf("INTERFACE : SERIAL TERMINAL\n");
    printf("MODE : PASSIVE SCANNING\n\n");
}

/* =====================================================
   AIDE
   ===================================================== */

/* Affiche la liste des commandes disponibles, réparties par catégorie. */
void serial_print_help(void)
{
    printf("\n");
    printf(COLOR_CYAN COLOR_BOLD "================ COMMAND CENTER ================\n" COLOR_RESET);
    printf(COLOR_YELLOW "SYSTEM\n" COLOR_RESET);
    printf("  help                  : Afficher les commandes\n");
    printf("  clear                 : Nettoyer le terminal\n");
    printf("  status                : Etat du systeme\n");
    printf("  devices               : Appareils detectes\n");
    printf("  connections           : Connexions gerees\n");
    printf("  ps                    : Taches applicatives gerees\n");
    printf("  kill <nom>            : Arreter une tache enregistree\n\n");
    printf(COLOR_YELLOW "WIFI\n" COLOR_RESET);
    printf("  wifi scan             : Scanner les reseaux\n");
    printf("  wifi signal           : Analyser les signaux\n");
    printf("  wifi interference     : Analyser les canaux\n");
    printf("  wifi connect <ssid> <password> : Se connecter\n");
    printf("  wifi disconnect       : Deconnecter l'ESP32\n");
    printf("  wifi status           : Etat de la connexion\n");
    printf("  wifi ap start <ssid> <password> : Demarrer le point d'acces\n");
    printf("  wifi ap stop          : Arreter le point d'acces\n");
    printf("  wifi clients          : Lister les clients du point d'acces\n");
    printf("  wifi share start|stop : Activer/desactiver le NAT\n\n");
    printf(COLOR_YELLOW "NETWORK\n" COLOR_RESET);
    printf("  ip addr               : Afficher les interfaces IP\n");
    printf("  ping <host> [count]   : Tester la connectivite (1-20)\n\n");
    printf(COLOR_YELLOW "BLUETOOTH\n" COLOR_RESET);
    printf("  ble scan              : Scanner les appareils BLE\n");
    printf("  ble signal            : Analyser les signaux BLE\n");
    printf("  ble interference      : Observer l'activite BLE\n");
    printf("  ble monitor           : Afficher le resume Bluetooth\n");
    printf("  ble lab start         : Demarrer le Bluetooth Lab\n");
    printf("  ble lab stop          : Arreter le Bluetooth Lab\n");
    printf("  ble lab status        : Afficher l'etat du Bluetooth Lab\n");
    printf("  ble lab logs          : Afficher les evenements Bluetooth\n\n");
    printf(COLOR_CYAN "=============================================\n" COLOR_RESET);
}
/* =====================================================
   MESSAGES
   ===================================================== */

/* Affiche un message informatif de type statut. */
void serial_print_status(const char *message)
{
    printf(COLOR_CYAN "[STATUS] " COLOR_RESET "%s\n", message);
}

/* Affiche un message d'erreur en rouge dans le terminal. */
void serial_print_error(const char *message)
{
    printf(COLOR_RED "[ERROR] " COLOR_RESET "%s\n", message);
}

/* Affiche un message de réussite en vert dans le terminal. */
void serial_print_success(const char *message)
{
    printf(COLOR_GREEN "[SUCCESS] " COLOR_RESET "%s\n", message);
}

/* =====================================================
   WIFI AFFICHAGE
   ===================================================== */

/* Affiche les titres des colonnes du tableau des réseaux Wi-Fi. */
void serial_print_wifi_header(void)
{
    printf("\n");

    printf(COLOR_BLUE COLOR_BOLD);
    printf("========================== WIFI SCANNER ==========================\n");
    printf(COLOR_RESET);

    printf("%-30s %-17s CH RSSI  SECURITY\n",
           "SSID", "BSSID");

    printf("---------------------------------------------------------------\n");
}

/* Affiche les caractéristiques d'un réseau Wi-Fi détecté et sa puissance estimée. */
void serial_print_wifi_network(
    const char *ssid,
    const char *bssid,
    int channel,
    int rssi,
    const char *security,
    float distance_m)
{
    const char *signal_color;

    /* Détermine la couleur du signal Wi-Fi selon sa puissance RSSI. */
    if (rssi >= -50)
        signal_color = COLOR_GREEN;
    else if (rssi >= -70)
        signal_color = COLOR_YELLOW;
    else
        signal_color = COLOR_RED;

    /* Affiche l'adresse, le canal, la puissance et la sécurité du réseau. */
    printf("%-30.30s %-17s %2d ",
           ssid, bssid, channel);

    printf("%s%4d%s ",
           signal_color, rssi, COLOR_RESET);

    printf("%-10s %.2f m\n",
           security, distance_m);
}

/* =====================================================
   BLUETOOTH AFFICHAGE
   ===================================================== */

/* Affiche les informations d'un appareil Bluetooth Low Energy détecté. */
void serial_print_ble_device(
    const char *name,
    const char *address,
    int rssi,
    float distance_m)
{
    const char *signal_color;

    /* Détermine la couleur du signal BLE selon sa puissance RSSI. */
    if (rssi >= -50)
        signal_color = COLOR_GREEN;
    else if (rssi >= -70)
        signal_color = COLOR_YELLOW;
    else
        signal_color = COLOR_RED;

    /* Affiche le nom, l'adresse, le RSSI et la distance estimée. */
    printf(COLOR_MAGENTA "[BLE] " COLOR_RESET);

    printf("%-24.24s | %s | ",
           name, address);

    printf("%s%d dBm%s | %.2f m\n",
           signal_color, rssi, COLOR_RESET, distance_m);
}

/* =====================================================
   LECTURE DES COMMANDES
   ===================================================== */

/* Lit une ligne de commande depuis le port série jusqu'à recevoir Entrée. */
void serial_read_command(char *buffer, size_t buffer_size)
{
    if (buffer == NULL || buffer_size < 2)
    {
        return;
    }

    /* Permet d'ignorer le caractère LF suivant un retour chariot CR. */
    static bool previous_was_cr = false;

    /* Compte le nombre de caractères déjà placés dans la commande. */
    size_t index = 0;
    uint8_t character;

    /* Vide le tampon avant de commencer la nouvelle saisie. */
    memset(buffer, 0, buffer_size);

    /* Attend et traite les caractères jusqu'à la validation de la commande. */
    while (1)
    {
        int received = uart_read_bytes(
            UART_NUM_0,
            &character,
            1,
            pdMS_TO_TICKS(100)
        );

        if (received <= 0)
        {
            continue;
        }

        /* Ignore le saut de ligne LF qui suit un retour chariot CR. */
        if (character == '\n' && previous_was_cr)
        {
            previous_was_cr = false;
            continue;
        }

        /* Valide la commande lorsque l'utilisateur appuie sur Entrée. */
        if (character == '\r' || character == '\n')
        {
            previous_was_cr = (character == '\r');

            buffer[index] = '\0';

            printf("\n");
            fflush(stdout);

            return;
        }

        previous_was_cr = false;

        /* Gère la touche Retour arrière ou la touche Supprimer. */
        if (character == 8 || character == 127)
        {
            if (index > 0)
            {
                index--;
                buffer[index] = '\0';

                printf("\b \b");
                fflush(stdout);
            }

            continue;
        }

        /* Ajoute uniquement les caractères ASCII imprimables au tampon. */
        if (character >= 32 && character <= 126)
        {
            if (index < buffer_size - 1)
            {
                buffer[index++] = (char)character;

                putchar(character);
                fflush(stdout);
            }
        }
    }
}

/* =====================================================
   NETTOYAGE TERMINAL
   ===================================================== */

/* Envoie les codes ANSI qui effacent l'écran du terminal. */
void serial_clear(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}