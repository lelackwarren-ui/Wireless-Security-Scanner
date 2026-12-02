#include "bluetooth_scanner.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_bt_device.h"

#include "nvs.h"
#include "nvs_flash.h"

#include "serial_interface.h"
#include "distance_estimator.h"
#include "signal_monitor.h"
#include "device_monitor.h"
#include "logger.h"

// =====================================================
// CONFIGURATION
// =====================================================

#define BLE_SCAN_SECONDS       5
#define BLE_RSSI_THRESHOLD     -75
#define BLE_MIN_RSSI_VARIATION 8
#define BLE_MAX_DEVICES        50
#define BLE_NAME_LENGTH        32
#define BLE_ADDRESS_LENGTH     18
#define BLE_APPEARANCE_LENGTH  12

#define BLE_LOST_TIMEOUT_MS    15000

#define BLE_NVS_NAMESPACE      "ble_scan"
#define BLE_NVS_KEY            "last_scan"

// =====================================================
// DATA STRUCTURE
// =====================================================

typedef struct {

    char address[BLE_ADDRESS_LENGTH];
    char name[BLE_NAME_LENGTH];

    int8_t rssi;
    int8_t last_rssi;

    uint32_t last_seen_ms;

    char appearance[BLE_APPEARANCE_LENGTH];

} ble_device_record_t;

// =====================================================
// GLOBAL VARIABLES
// =====================================================

static ble_device_record_t s_devices[BLE_MAX_DEVICES];

static size_t s_device_count = 0;

static bool s_module_initialized = false;
static bool s_controller_initialized = false;
static bool s_bluedroid_initialized = false;

static bool s_bluetooth_started = false;
static bool s_scan_running = false;
static bool s_has_scan_result = false;

static bool s_classic_memory_released = false;

// =====================================================
// TIME
// =====================================================

static uint32_t get_time_ms(void)
{
    return (uint32_t)(
        xTaskGetTickCount() * portTICK_PERIOD_MS
    );
}

// =====================================================
// MAC ADDRESS
// =====================================================

static void format_address(
    const uint8_t *bda,
    char *out,
    size_t out_size
)
{
    snprintf(
        out,
        out_size,
        "%02X:%02X:%02X:%02X:%02X:%02X",
        bda[0],
        bda[1],
        bda[2],
        bda[3],
        bda[4],
        bda[5]
    );
}

// =====================================================
// FIND DEVICE
// =====================================================

static int find_device(const char *address)
{
    for (size_t i = 0; i < s_device_count; i++) {

        if (strcmp(s_devices[i].address, address) == 0) {
            return (int)i;
        }
    }

    return -1;
}

// =====================================================
// BLUETOOTH ADVERTISEMENT FIELD SEARCH
// =====================================================

static bool find_ad_field(
    const uint8_t *data,
    uint8_t data_length,
    uint8_t field_type,
    uint8_t **field_data,
    uint8_t *field_length
)
{
    uint8_t position = 0;

    while (position < data_length) {

        uint8_t field_size = data[position];

        if (field_size == 0) {
            break;
        }

        // Vérification des limites du paquet.
        if (field_size > data_length - position - 1) {
            break;
        }

        uint8_t type = data[position + 1];

        if (type == field_type) {

            *field_data = (uint8_t *)&data[position + 2];
            *field_length = field_size - 1;

            return true;
        }

        position += field_size + 1;
    }

    return false;
}

// =====================================================
// EXTRACT DEVICE NAME AND APPEARANCE
// =====================================================

static void extract_device_information(
    uint8_t *adv_data,
    uint8_t adv_length,
    uint8_t scan_length,
    char *name,
    size_t name_size,
    char *appearance,
    size_t appearance_size
)
{
    uint8_t *field_data = NULL;
    uint8_t field_length = 0;

    bool name_found = false;
    bool appearance_found = false;

    strlcpy(name, "Unknown", name_size);
    strlcpy(appearance, "N/A", appearance_size);

    // Recherche dans les annonces BLE et la réponse au scan.
    for (int segment = 0; segment < 2; segment++) {

        uint8_t *data;
        uint8_t length;

        if (segment == 0) {

            data = adv_data;
            length = adv_length;

        } else {

            if (scan_length == 0) {
                break;
            }

            data = adv_data + adv_length;
            length = scan_length;
        }

        // Recherche du nom complet.
        if (!name_found) {

            if (
                find_ad_field(
                    data,
                    length,
                    ESP_BLE_AD_TYPE_NAME_CMPL,
                    &field_data,
                    &field_length
                )
                ||
                find_ad_field(
                    data,
                    length,
                    ESP_BLE_AD_TYPE_NAME_SHORT,
                    &field_data,
                    &field_length
                )
            ) {

                size_t copy_length =
                    field_length < name_size - 1
                    ? field_length
                    : name_size - 1;

                memcpy(name, field_data, copy_length);
                name[copy_length] = '\0';

                name_found = true;
            }
        }

        // Recherche de l'apparence Bluetooth.
        if (!appearance_found) {

            if (
                find_ad_field(
                    data,
                    length,
                    ESP_BLE_AD_TYPE_APPEARANCE,
                    &field_data,
                    &field_length
                )
                && field_length >= 2
            ) {

                uint16_t value =
                    (uint16_t)field_data[0] |
                    ((uint16_t)field_data[1] << 8);

                snprintf(
                    appearance,
                    appearance_size,
                    "%u",
                    value
                );

                appearance_found = true;
            }
        }
    }
}

// =====================================================
// LOST DEVICE DETECTION
// =====================================================

static void check_lost_devices(void)
{
    uint32_t now = get_time_ms();

    for (size_t i = 0; i < s_device_count; ) {

        uint32_t elapsed =
            now - s_devices[i].last_seen_ms;

        if (elapsed >= BLE_LOST_TIMEOUT_MS) {

            printf(
                "[LOST] %s (%s) - not detected for 15 seconds\n",
                s_devices[i].address,
                s_devices[i].name
            );

            // Suppression de l'appareil absent.
            for (size_t j = i; j < s_device_count - 1; j++) {
                s_devices[j] = s_devices[j + 1];
            }

            s_device_count--;

        } else {

            i++;
        }
    }
}

// =====================================================
// BLE CALLBACK
// =====================================================

static void ble_gap_callback(
    esp_gap_ble_cb_event_t event,
    esp_ble_gap_cb_param_t *param
)
{
    switch (event) {

        // ---------------------------------------------
        // SCAN PARAMETERS CONFIGURED
        // ---------------------------------------------

        case ESP_GAP_BLE_SCAN_PARAM_SET_COMPLETE_EVT:
        {
            if (
                param->scan_param_cmpl.status !=
                ESP_BT_STATUS_SUCCESS
            ) {

                s_scan_running = false;

                LOG_ERROR(
                    "BLE scan parameter configuration failed."
                );

                break;
            }

            esp_err_t err =
                esp_ble_gap_start_scanning(BLE_SCAN_SECONDS);

            if (err != ESP_OK) {

                s_scan_running = false;

                LOG_ERROR(
                    "BLE scan start failed: %s",
                    esp_err_to_name(err)
                );
            }

            break;
        }

        // ---------------------------------------------
        // SCAN RESULTS
        // ---------------------------------------------

        case ESP_GAP_BLE_SCAN_RESULT_EVT:
        {
            // Nouvel appareil détecté.
            if (
                param->scan_rst.search_evt ==
                ESP_GAP_SEARCH_INQ_RES_EVT
            ) {

                int rssi = param->scan_rst.rssi;

                // RSSI FILTER.
                if (rssi < BLE_RSSI_THRESHOLD) {
                    break;
                }

                char address[BLE_ADDRESS_LENGTH];
                char name[BLE_NAME_LENGTH];

                char appearance[BLE_APPEARANCE_LENGTH];

                format_address(
                    param->scan_rst.bda,
                    address,
                    sizeof(address)
                );

                extract_device_information(
                    param->scan_rst.ble_adv,
                    param->scan_rst.adv_data_len,
                    param->scan_rst.scan_rsp_len,
                    name,
                    sizeof(name),
                    appearance,
                    sizeof(appearance)
                );

                int index = find_device(address);

                // -------------------------------------
                // NEW DEVICE
                // -------------------------------------

                if (index < 0) {

                    if (s_device_count >= BLE_MAX_DEVICES) {
                        break;
                    }

                    index = (int)s_device_count++;

                    memset(
                        &s_devices[index],
                        0,
                        sizeof(ble_device_record_t)
                    );

                    strlcpy(
                        s_devices[index].address,
                        address,
                        sizeof(s_devices[index].address)
                    );

                    strlcpy(
                        s_devices[index].name,
                        name,
                        sizeof(s_devices[index].name)
                    );

                    strlcpy(
                        s_devices[index].appearance,
                        appearance,
                        sizeof(s_devices[index].appearance)
                    );

                    printf(
                        "\n[NEW] %s | %s | RSSI: %d dBm | Appearance: %s\n",
                        address,
                        name,
                        rssi,
                        appearance
                    );
                }

                // -------------------------------------
                // EXISTING DEVICE
                // -------------------------------------

                else {

                    // RSSI VARIATION ANALYSIS.
                    int delta = abs(
                        rssi - s_devices[index].rssi
                    );

                    if (
                        s_devices[index].last_seen_ms != 0 &&
                        delta >= BLE_MIN_RSSI_VARIATION
                    ) {

                        printf(
                            "[RSSI CHANGE] %s | %d -> %d dBm (Delta: %d)\n",
                            address,
                            s_devices[index].rssi,
                            rssi,
                            delta
                        );
                    }

                    // Mise à jour du nom.
                    if (
                        strcmp(s_devices[index].name, "Unknown") == 0 &&
                        strcmp(name, "Unknown") != 0
                    ) {

                        strlcpy(
                            s_devices[index].name,
                            name,
                            sizeof(s_devices[index].name)
                        );
                    }

                    // Mise à jour de l'apparence.
                    if (
                        strcmp(s_devices[index].appearance, "N/A") == 0 &&
                        strcmp(appearance, "N/A") != 0
                    ) {

                        strlcpy(
                            s_devices[index].appearance,
                            appearance,
                            sizeof(s_devices[index].appearance)
                        );
                    }
                }

                // -------------------------------------
                // UPDATE DEVICE INFORMATION
                // -------------------------------------

                s_devices[index].last_rssi =
                    s_devices[index].rssi;

                s_devices[index].rssi = (int8_t)rssi;

                s_devices[index].last_seen_ms =
                    get_time_ms();

                s_has_scan_result = true;

                // Existing project monitoring.
                signal_monitor_report(
                    "BLE",
                    s_devices[index].name,
                    rssi
                );

                device_monitor_add_ble();
            }

            // -----------------------------------------
            // SCAN COMPLETED
            // -----------------------------------------

            else if (
                param->scan_rst.search_evt ==
                ESP_GAP_SEARCH_INQ_CMPL_EVT
            ) {

                s_scan_running = false;

                check_lost_devices();

                printf(
                    "\n========== BLE SCAN RESULTS ==========\n"
                );

                printf(
                    "Devices detected: %u\n",
                    (unsigned)s_device_count
                );

                serial_print_success(
                    "Scan BLE terminé."
                );
            }

            break;
        }

        default:
            break;
    }
}

// =====================================================
// BLUETOOTH INITIALIZATION
// =====================================================

esp_err_t bluetooth_scanner_init(void)
{
    if (s_module_initialized) {
        return ESP_OK;
    }

    esp_err_t err = nvs_flash_init();

    if (err != ESP_OK) {

        LOG_ERROR(
            "NVS initialization failed: %s",
            esp_err_to_name(err)
        );

        return err;
    }

    s_module_initialized = true;

    LOG_INFO(
        "Bluetooth module ready. Use ble start to activate it."
    );

    return ESP_OK;
}

// =====================================================
// BLUETOOTH START
// =====================================================

esp_err_t bluetooth_scanner_start(void)
{
    if (!s_module_initialized) {

        esp_err_t init_err =
            bluetooth_scanner_init();

        if (init_err != ESP_OK) {
            return init_err;
        }
    }

    if (s_bluetooth_started) {
        return ESP_OK;
    }

    esp_err_t err;

    if (!s_classic_memory_released) {

        err = esp_bt_controller_mem_release(
            ESP_BT_MODE_CLASSIC_BT
        );

        if (
            err != ESP_OK &&
            err != ESP_ERR_INVALID_STATE
        ) {
            return err;
        }

        s_classic_memory_released = true;
    }

    if (!s_controller_initialized) {

        esp_bt_controller_config_t bt_cfg =
            BT_CONTROLLER_INIT_CONFIG_DEFAULT();

        err = esp_bt_controller_init(&bt_cfg);

        if (err != ESP_OK) {
            return err;
        }

        s_controller_initialized = true;
    }

    if (
        esp_bt_controller_get_status() ==
        ESP_BT_CONTROLLER_STATUS_INITED
    ) {

        err = esp_bt_controller_enable(
            ESP_BT_MODE_BLE
        );

        if (err != ESP_OK) {
            return err;
        }
    }

    if (!s_bluedroid_initialized) {

        err = esp_bluedroid_init();

        if (err != ESP_OK) {
            return err;
        }

        s_bluedroid_initialized = true;
    }

    if (
        esp_bluedroid_get_status() ==
        ESP_BLUEDROID_STATUS_INITIALIZED
    ) {

        err = esp_bluedroid_enable();

        if (err != ESP_OK) {
            return err;
        }
    }

    err = esp_ble_gap_register_callback(
        ble_gap_callback
    );

    if (err != ESP_OK) {
        return err;
    }

    s_bluetooth_started = true;

    serial_print_success(
        "Bluetooth BLE démarré."
    );

    return ESP_OK;
}

// =====================================================
// BLE SCAN
// =====================================================

esp_err_t bluetooth_scanner_start_scan(void)
{
    if (!s_bluetooth_started) {
        return ESP_ERR_INVALID_STATE;
    }

    if (s_scan_running) {
        return ESP_ERR_INVALID_STATE;
    }

    // On ne vide plus la liste ici.
    // Cela permet de comparer les appareils
    // entre plusieurs scans.

    s_scan_running = true;

    esp_ble_scan_params_t scan_params = {

        // Active scan, comme dans le code Arduino.
        .scan_type = BLE_SCAN_TYPE_ACTIVE,

        .own_addr_type = BLE_ADDR_TYPE_PUBLIC,

        .scan_filter_policy =
            BLE_SCAN_FILTER_ALLOW_ALL,

        .scan_interval = 0x50,

        .scan_window = 0x30,

        .scan_duplicate =
            BLE_SCAN_DUPLICATE_DISABLE
    };

    serial_print_status(
        "Starting active BLE scan (5 seconds)..."
    );

    esp_err_t err = esp_ble_gap_set_scan_params(
        &scan_params
    );

    if (err != ESP_OK) {
        s_scan_running = false;
    }

    return err;
}

// =====================================================
// SAVE BLE SCAN
// =====================================================

esp_err_t bluetooth_scanner_save_scan(void)
{
    if (!s_has_scan_result || s_device_count == 0) {
        return ESP_ERR_NOT_FOUND;
    }

    nvs_handle_t handle;

    esp_err_t err = nvs_open(
        BLE_NVS_NAMESPACE,
        NVS_READWRITE,
        &handle
    );

    if (err != ESP_OK) {
        return err;
    }

    size_t data_size =
        s_device_count * sizeof(ble_device_record_t);

    err = nvs_set_blob(
        handle,
        BLE_NVS_KEY,
        s_devices,
        data_size
    );

    if (err == ESP_OK) {
        err = nvs_commit(handle);
    }

    nvs_close(handle);

    if (err == ESP_OK) {

        printf(
            "BLE results saved: %u device(s).\n",
            (unsigned)s_device_count
        );
    }

    return err;
}

// =====================================================
// BLUETOOTH STOP
// =====================================================

esp_err_t bluetooth_scanner_stop(void)
{
    if (!s_bluetooth_started) {
        return ESP_OK;
    }

    if (s_scan_running) {

        esp_err_t scan_err =
            esp_ble_gap_stop_scanning();

        if (
            scan_err != ESP_OK &&
            scan_err != ESP_ERR_INVALID_STATE
        ) {
            return scan_err;
        }

        s_scan_running = false;
    }

    esp_err_t err = esp_bluedroid_disable();

    if (
        err != ESP_OK &&
        err != ESP_ERR_INVALID_STATE
    ) {
        return err;
    }

    err = esp_bt_controller_disable();

    if (
        err != ESP_OK &&
        err != ESP_ERR_INVALID_STATE
    ) {
        return err;
    }

    s_bluetooth_started = false;

    serial_print_success(
        "Bluetooth BLE arrêté."
    );

    return ESP_OK;
}

// =====================================================
// STATUS
// =====================================================

// Returns whether Bluetooth has been started.
bool bluetooth_scanner_is_started(void)
{
    return s_bluetooth_started;
}

bool bluetooth_scanner_is_scanning(void)
{
    return s_scan_running;
}