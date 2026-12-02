#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
/* Enregistrer uniquement les taches applicatives creees par ton programme. */
esp_err_t task_manager_register(const char *name, TaskHandle_t handle);
void task_manager_print_tasks(void);
esp_err_t task_manager_kill(const char *name);
#endif
