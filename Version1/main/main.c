#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

#include "serial_interface.h"
#include "wifi_scanner.h"
#include "bluetooth_scanner.h"
#include "device_monitor.h"
#include "connection_monitor.h"
#include "logger.h"
#include "connection_manager.h"
#include "bluetooth/bluetooth_lab.h"
#include "bluetooth/bluetooth_monitor.h"
#include "bluetooth/bluetooth_event_log.h"
#include "bluetooth/bluetooth_disconnect.h"

#include "wifi_manager.h"
#include "wifi_ap.h"
#include "wifi_sharing.h"
#include "network_info.h"
#include "ping_manager.h"
#include "task_manager.h"

/* Main application entry point and command-line interface. */
#define COMMAND_BUFFER_SIZE 128
#define BLE_SCAN_DURATION_MS 11000

static esp_err_t s_wifi_status = ESP_FAIL;
static esp_err_t s_ble_status = ESP_FAIL;

static void print_usage(const char *usage)
{
    printf("Usage: %s\n", usage);
}

static void run_ble_scan(esp_err_t result)
{
    if (result != ESP_OK) {
        printf(COLOR_RED "Erreur BLE : %s\n" COLOR_RESET, esp_err_to_name(result));
        return;
    }
    printf(COLOR_YELLOW "Observation des appareils pendant 10 secondes...\n" COLOR_RESET);
    vTaskDelay(pdMS_TO_TICKS(BLE_SCAN_DURATION_MS));
}

/* Découpe une commande en arguments séparés par des espaces.
   Les SSID contenant des espaces ne sont pas pris en charge ici. */
static int split_args(char *line, char *argv[], int max_args)
{
    int argc = 0;
    char *save = NULL;
    char *token = strtok_r(line, " \t", &save);
    while (token && argc < max_args) {
        argv[argc++] = token;
        token = strtok_r(NULL, " \t", &save);
    }
    return argc;
}

static void process_command(const char *input)
{
    char buffer[COMMAND_BUFFER_SIZE];
    char *argv[5] = {0};
    int argc;

    if (!input || !input[0]) return;
    strlcpy(buffer, input, sizeof(buffer));
    argc = split_args(buffer, argv, 5);
    if (argc == 0) return;

    /* AIDE / SYSTEME */
    if (strcmp(argv[0], "help") == 0) {
        serial_print_help();
    } else if (strcmp(argv[0], "clear") == 0) {
        serial_clear();
        serial_print_banner();
    } else if (strcmp(argv[0], "status") == 0) {
        connection_monitor_report();
    } else if (strcmp(argv[0], "devices") == 0) {
        device_monitor_print_summary();
    } else if (strcmp(argv[0], "connections") == 0) {
        connection_monitor_report();
        wifi_manager_print_status();
    } else if (strcmp(argv[0], "ip") == 0 && argc >= 2 && strcmp(argv[1], "addr") == 0) {
        network_info_print_ip_addr();
    } else if (strcmp(argv[0], "ping") == 0) {
        uint32_t count = 4;
        if (argc < 2) { print_usage("ping <adresse-ip-ou-domaine> [nombre]"); return; }
        if (argc >= 3) {
            char *end = NULL;
            unsigned long parsed = strtoul(argv[2], &end, 10);
            if (!end || *end || parsed == 0 || parsed > 20) {
                serial_print_error("Le nombre de paquets doit être compris entre 1 et 20."); return;
            }
            count = (uint32_t)parsed;
        }
        esp_err_t err = ping_manager_start(argv[1], count);
        if (err != ESP_OK) printf(COLOR_RED "Ping impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
    } else if (strcmp(argv[0], "ps") == 0) {
        task_manager_print_tasks();
    } else if (strcmp(argv[0], "kill") == 0) {
        if (argc != 2) { print_usage("kill <nom_tache_enregistree>"); return; }
        esp_err_t err = task_manager_kill(argv[1]);
        if (err == ESP_OK) serial_print_success("Tâche applicative arrêtée.");
        else printf(COLOR_RED "Arrêt impossible : %s\n" COLOR_RESET, esp_err_to_name(err));

    /* WIFI SCANNER EXISTANT */
    } else if (strcmp(input, "wifi scan") == 0) {
        if (s_wifi_status != ESP_OK) { serial_print_error("Scanner Wi-Fi indisponible."); return; }
        esp_err_t err = wifi_scanner_scan();
        if (err == ESP_OK) serial_print_success("Scan Wi-Fi terminé.");
        else printf(COLOR_RED "Erreur Wi-Fi : %s\n" COLOR_RESET, esp_err_to_name(err));
    } else if (strcmp(input, "wifi signal") == 0) {
        if (s_wifi_status != ESP_OK) { serial_print_error("Scanner Wi-Fi indisponible."); return; }
        esp_err_t err = wifi_scanner_scan();
        if (err == ESP_OK) wifi_scanner_print_signal();
        else serial_print_error("Impossible d'analyser les signaux Wi-Fi.");
    } else if (strcmp(input, "wifi interference") == 0) {
        if (s_wifi_status != ESP_OK) { serial_print_error("Scanner Wi-Fi indisponible."); return; }
        esp_err_t err = wifi_scanner_scan();
        if (err == ESP_OK) wifi_scanner_analyze_interference();
        else serial_print_error("Analyse Wi-Fi impossible.");
    } else if (strcmp(input, "wifi disconnect") == 0) {
        esp_err_t err = wifi_manager_disconnect();
        if (err == ESP_OK) serial_print_success("Déconnexion Wi-Fi demandée.");
        else printf(COLOR_RED "Déconnexion impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
    } else if (strcmp(input, "wifi status") == 0) {
        wifi_manager_print_status();
    } else if (strcmp(input, "wifi clients") == 0) {
        wifi_ap_print_clients();
    } else if (strcmp(argv[0], "wifi") == 0 && argc >= 2 && strcmp(argv[1], "connect") == 0) {
        if (argc < 4) { print_usage("wifi connect <SSID_sans_espace> <mot_de_passe>"); return; }
        esp_err_t err = wifi_manager_connect(argv[2], argv[3]);
        if (err == ESP_OK) serial_print_status("Demande de connexion Wi-Fi envoyée.");
        else printf(COLOR_RED "Connexion impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
    } else if (strcmp(argv[0], "wifi") == 0 && argc >= 3 && strcmp(argv[1], "ap") == 0) {
        if (strcmp(argv[2], "start") == 0) {
            if (argc < 5) { print_usage("wifi ap start <SSID_sans_espace> <mot_de_passe>"); return; }
            esp_err_t err = wifi_ap_start(argv[3], argv[4], 4);
            if (err == ESP_OK) serial_print_success("Point d'accès activé.");
            else printf(COLOR_RED "Démarrage AP impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
        } else if (strcmp(argv[2], "stop") == 0) {
            esp_err_t err = wifi_ap_stop();
            if (err == ESP_OK) serial_print_success("Point d'accès arrêté.");
            else printf(COLOR_RED "Arrêt AP impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
        } else print_usage("wifi ap start|stop ...");
    } else if (strcmp(argv[0], "wifi") == 0 && argc >= 3 && strcmp(argv[1], "share") == 0) {
        esp_err_t err;
        if (strcmp(argv[2], "start") == 0) err = wifi_sharing_start();
        else if (strcmp(argv[2], "stop") == 0) err = wifi_sharing_stop();
        else { print_usage("wifi share start|stop"); return; }
        if (err == ESP_OK) serial_print_success("Partage Wi-Fi mis à jour.");
        else printf(COLOR_RED "Partage indisponible : %s\n" COLOR_RESET, esp_err_to_name(err));

    /* BLUETOOTH */
    } else if (strcmp(input, "ble scan") == 0) {
        if (s_ble_status != ESP_OK) { serial_print_error("Bluetooth indisponible."); return; }
        run_ble_scan(bluetooth_scanner_start_scan());

    } else if (strcmp(input, "ble signal") == 0) {
        if (s_ble_status != ESP_OK) { serial_print_error("Bluetooth indisponible."); return; }
        run_ble_scan(bluetooth_scanner_start_signal_scan());

    } else if (strcmp(input, "ble interference") == 0) {
        if (s_ble_status != ESP_OK) { serial_print_error("Bluetooth indisponible."); return; }
        run_ble_scan(bluetooth_scanner_start_interference_scan());

    } else if (strcmp(argv[0], "ble") == 0 && argc >= 2 &&
               strcmp(argv[1], "monitor") == 0) {

        if (s_ble_status != ESP_OK) { serial_print_error("Bluetooth indisponible."); return; }
        if (argc != 3) { print_usage("ble monitor start|stop"); return; }

        if (strcmp(argv[2], "start") == 0) {
            esp_err_t err = bluetooth_monitor_start();
            if (err == ESP_OK) serial_print_success("Surveillance BLE démarrée.");
            else printf(COLOR_RED "Démarrage monitor impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
        } else if (strcmp(argv[2], "stop") == 0) {
            esp_err_t err = bluetooth_monitor_stop();
            if (err == ESP_OK) serial_print_success("Surveillance BLE arrêtée.");
            else printf(COLOR_RED "Arrêt monitor impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
        } else {
            print_usage("ble monitor start|stop");
        }

    } else if (strcmp(input, "ble status") == 0) {
        bluetooth_lab_print_status();

    } else if (strcmp(input, "ble logs") == 0) {
        bluetooth_event_log_print();

    } else if (strcmp(argv[0], "ble") == 0 && argc == 4 &&
               strcmp(argv[1], "lab") == 0 &&
               strcmp(argv[2], "disconnect") == 0) {

        char *end = NULL;
        unsigned long minutes = strtoul(argv[3], &end, 10);
        if (!end || *end || minutes == 0 || minutes > 60) {
            print_usage("ble lab disconnect <minutes:1-60>");
            return;
        }

        esp_err_t err = bluetooth_disconnect_request((unsigned int)minutes);
        if (err == ESP_OK) {
            serial_print_status("Demande transmise au service hôte Ubuntu (à intégrer).");
        } else {
            printf(COLOR_RED "Demande impossible : %s\n" COLOR_RESET, esp_err_to_name(err));
        }

    } else {
        serial_print_error("Commande inconnue. Tapez help.");
    }

}


void app_main(void)
{
    char command[COMMAND_BUFFER_SIZE];
    serial_interface_init();
    serial_clear();

    connection_manager_init();

    s_wifi_status = wifi_scanner_init();
    if (s_wifi_status == ESP_OK) serial_print_success("Scanner Wi-Fi initialisé.");
    else serial_print_error("Initialisation Wi-Fi échouée.");

    s_ble_status = bluetooth_scanner_init();
    if (s_ble_status == ESP_OK) {
        serial_print_success("Scanner Bluetooth initialisé.");
        bluetooth_lab_init();
    } else {
        serial_print_error("Initialisation Bluetooth échouée.");
    }

    serial_print_banner();
    printf("\nTapez " COLOR_YELLOW "help" COLOR_RESET " pour afficher les commandes.\n");

    while (1) {
        printf("\n" COLOR_GREEN "W-TECH@ESP32" COLOR_RESET ":~$ ");
        fflush(stdout);
        serial_read_command(command, sizeof(command));
        process_command(command);
    }
}
