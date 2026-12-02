// Gestionnaire des tâches applicatives : enregistrement, affichage et arrêt.
#include "task_manager.h"
#include <stdio.h>
#include <string.h>
#define MANAGED_TASKS_MAX 8
#define TASK_NAME_LEN 16
typedef struct { char name[TASK_NAME_LEN]; TaskHandle_t handle; } managed_task_t;
static managed_task_t tasks[MANAGED_TASKS_MAX];

esp_err_t task_manager_register(const char *name, TaskHandle_t handle)
{
    if (!name || !name[0] || !handle || strlen(name) >= TASK_NAME_LEN) return ESP_ERR_INVALID_ARG;
    for (int i = 0; i < MANAGED_TASKS_MAX; ++i) {
        if (tasks[i].handle == handle) return ESP_ERR_INVALID_STATE;
        if (!tasks[i].handle) { strlcpy(tasks[i].name, name, sizeof(tasks[i].name)); tasks[i].handle = handle; return ESP_OK; }
    }
    return ESP_ERR_NO_MEM;
}

void task_manager_print_tasks(void)
{
    printf("\nManaged application tasks:\nNAME             STATE       PRIORITY\n");
    for (int i = 0; i < MANAGED_TASKS_MAX; ++i) {
        if (!tasks[i].handle) continue;
        eTaskState st = eTaskGetState(tasks[i].handle);
        const char *state = st == eRunning ? "RUNNING" : st == eReady ? "READY" :
            st == eBlocked ? "BLOCKED" : st == eSuspended ? "SUSPENDED" : "DELETED";
        printf("%-16s %-11s %u\n", tasks[i].name, state,
               (unsigned)uxTaskPriorityGet(tasks[i].handle));
    }
    printf("Note: seules les taches explicitement enregistrees sont gerees.\n");
}

esp_err_t task_manager_kill(const char *name)
{
    if (!name || !name[0]) return ESP_ERR_INVALID_ARG;
    for (int i = 0; i < MANAGED_TASKS_MAX; ++i) {
        if (tasks[i].handle && strcmp(tasks[i].name, name) == 0) {
            TaskHandle_t h = tasks[i].handle;
            tasks[i].handle = NULL;
            tasks[i].name[0] = '\0';
            vTaskDelete(h);
            return ESP_OK;
        }
    }
    return ESP_ERR_NOT_FOUND;
}
