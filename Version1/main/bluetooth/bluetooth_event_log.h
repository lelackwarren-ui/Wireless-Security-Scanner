#ifndef BLUETOOTH_EVENT_LOG_H
#define BLUETOOTH_EVENT_LOG_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    BT_LAB_EVENT_DEVICE_SEEN = 0,
    BT_LAB_EVENT_SCAN_FINISHED,
    BT_LAB_EVENT_MONITOR_STARTED,
    BT_LAB_EVENT_MONITOR_STOPPED,
    BT_LAB_EVENT_DISCONNECT_REQUESTED
} bt_lab_event_type_t;

typedef struct {
    uint32_t timestamp_ms;
    bt_lab_event_type_t type;
    char name[32];
    char address[18];
    int rssi;
} bt_lab_event_t;

void bluetooth_event_log_init(void);
void bluetooth_event_log_add_device(const char *name, const char *address, int rssi);
void bluetooth_event_log_add_scan_finished(void);
void bluetooth_event_log_add_monitor_started(void);
void bluetooth_event_log_add_monitor_stopped(void);
void bluetooth_event_log_add_disconnect_request(unsigned int minutes);

size_t bluetooth_event_log_count(void);
int bluetooth_event_log_get(size_t index, bt_lab_event_t *event);
void bluetooth_event_log_print(void);

#endif
