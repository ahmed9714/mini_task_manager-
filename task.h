#ifndef TASK_H
#define TASK_H

#include "task_monitor.h"

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskManager;

void init_task_manager(TaskManager *tm);
int add_task(TaskManager *tm, pid_t pid, const char *name, TaskStatus status, int exit_code, int term_signal);
int update_task_status(TaskManager *tm, pid_t pid, TaskStatus new_status, int exit_code, int term_signal);
const char *status_to_string(TaskStatus status);
void print_task_table(const TaskManager *tm);

#endif
