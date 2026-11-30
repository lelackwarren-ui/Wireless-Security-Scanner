#include "bluetooth_lab.h"

#include <stdio.h>
#include "bluetooth_monitor.h"
#include "bluetooth_event_log.h"
#include "bluetooth_disconnect.h"

void bluetooth_lab_init(void)
{
    bluetooth_monitor_init();
}

void bluetooth_lab_print_status(void)
{
    printf("\n========== W-TECH BLUETOOTH LAB ==========\n");
    printf("BLE monitor : %s\n",
           bluetooth_monitor_is_running() ? "RUNNING" : "STOPPED");
    printf("Journal     : %u événement(s)\n",
           (unsigned int)bluetooth_event_log_count());
    printf("Déconnexion temporaire : %s\n",
           bluetooth_disconnect_is_pending() ? "REQUEST PENDING" : "IDLE");
    printf("==========================================\n");
}
