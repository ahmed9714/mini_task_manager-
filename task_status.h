#ifndef TASK_STATUS_H
#define TASK_STATUS_H

#include <sys/types.h>
#include "task_monitor.h"

#define MAX_NAME_LEN 128

typedef struct {
    pid_t pid;
    char name[MAX_NAME_LEN];
    TaskStatus status;
    int exit_code;
    int term_signal;
} TaskEntry;

typedef struct {
    TaskEntry tasks[MAX_TASKS];
    int count;
} TaskManager;

void init_task_manager(TaskManager *tm);
int add_task(TaskManager *tm, pid_t pid, const char *name, TaskStatus status, int exit_code, int term_signal);
int update_task_status(TaskManager *tm, pid_t pid, TaskStatus new_status, int exit_code, int term_signal);
const char *status_to_string(TaskStatus status);
void print_task_table(const TaskManager *tm);

#endif
