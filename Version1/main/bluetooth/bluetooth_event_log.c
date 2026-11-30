#include "bluetooth_event_log.h"

#include <stdio.h>
#include <string.h>
#include "esp_timer.h"

#define BT_LOG_CAPACITY 32
#define C_CYAN   "\033[1;36m"
#define C_GREEN  "\033[1;32m"
#define C_YELLOW "\033[1;33m"
#define C_RED    "\033[1;31m"
#define C_RESET  "\033[0m"

static bt_lab_event_t s_events[BT_LOG_CAPACITY];
static size_t s_count;
static size_t s_next;

static void push_event(const bt_lab_event_t *event)
{
    s_events[s_next] = *event;
    s_next = (s_next + 1U) % BT_LOG_CAPACITY;
    if (s_count < BT_LOG_CAPACITY) s_count++;
}

static void init_event(bt_lab_event_t *event, bt_lab_event_type_t type)
{
    memset(event, 0, sizeof(*event));
    event->timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    event->type = type;
}

void bluetooth_event_log_init(void)
{
    memset(s_events, 0, sizeof(s_events));
    s_count = 0;
    s_next = 0;
}

void bluetooth_event_log_add_device(const char *name, const char *address, int rssi)
{
    bt_lab_event_t event;
    init_event(&event, BT_LAB_EVENT_DEVICE_SEEN);
    snprintf(event.name, sizeof(event.name), "%s", name ? name : "Unknown");
    snprintf(event.address, sizeof(event.address), "%s", address ? address : "--");
    event.rssi = rssi;
    push_event(&event);
}

void bluetooth_event_log_add_scan_finished(void)
{
    bt_lab_event_t event;
    init_event(&event, BT_LAB_EVENT_SCAN_FINISHED);
    snprintf(event.name, sizeof(event.name), "BLE scan finished");
    push_event(&event);
}

void bluetooth_event_log_add_monitor_started(void)
{
    bt_lab_event_t event;
    init_event(&event, BT_LAB_EVENT_MONITOR_STARTED);
    snprintf(event.name, sizeof(event.name), "BLE monitor started");
    push_event(&event);
}

void bluetooth_event_log_add_monitor_stopped(void)
{
    bt_lab_event_t event;
    init_event(&event, BT_LAB_EVENT_MONITOR_STOPPED);
    snprintf(event.name, sizeof(event.name), "BLE monitor stopped");
    push_event(&event);
}

void bluetooth_event_log_add_disconnect_request(unsigned int minutes)
{
    bt_lab_event_t event;
    init_event(&event, BT_LAB_EVENT_DISCONNECT_REQUESTED);
    snprintf(event.name, sizeof(event.name), "Host disconnect requested");
    snprintf(event.address, sizeof(event.address), "%u min", minutes);
    push_event(&event);
}

size_t bluetooth_event_log_count(void)
{
    return s_count;
}

int bluetooth_event_log_get(size_t index, bt_lab_event_t *event)
{
    size_t oldest;
    if (!event || index >= s_count) return 0;
    oldest = (s_next + BT_LOG_CAPACITY - s_count) % BT_LOG_CAPACITY;
    *event = s_events[(oldest + index) % BT_LOG_CAPACITY];
    return 1;
}

void bluetooth_event_log_print(void)
{
    bt_lab_event_t event;
    size_t i;

    printf("\n" C_CYAN "========== BLUETOOTH LAB LOGS ==========" C_RESET "\n\n");

    if (s_count == 0) {
        printf(C_YELLOW "[INFO] Aucun événement enregistré.\n" C_RESET);
    }

    for (i = 0; i < s_count; i++) {
        if (!bluetooth_event_log_get(i, &event)) continue;

        switch (event.type) {
        case BT_LAB_EVENT_DEVICE_SEEN:
            printf(C_GREEN "[EVENT] Device detected: " C_RESET
                   C_YELLOW "%s\n" C_RESET, event.address);
            break;
        case BT_LAB_EVENT_SCAN_FINISHED:
            printf(C_CYAN "[EVENT] BLE scan finished.\n" C_RESET);
            break;
        case BT_LAB_EVENT_MONITOR_STARTED:
            printf(C_GREEN "[EVENT] BLE monitor started.\n" C_RESET);
            break;
        case BT_LAB_EVENT_MONITOR_STOPPED:
            printf(C_YELLOW "[EVENT] BLE monitor stopped.\n" C_RESET);
            break;
        case BT_LAB_EVENT_DISCONNECT_REQUESTED:
            printf(C_RED "[EVENT] Host disconnect request: %s\n" C_RESET,
                   event.address);
            break;
        default:
            break;
        }
    }

    printf("\n" C_CYAN "========================================" C_RESET "\n");
}
