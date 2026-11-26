#ifndef TASK_MONITOR_H
#define TASK_MONITOR_H

#include <sys/types.h>

#define MAX_TASKS 64

typedef enum {
    TASK_RUNNING = 0,
    TASK_COMPLETED,
    TASK_FAILED,
    TASK_KILLED
} TaskStatus;

extern int task_count;

const char *status_str(TaskStatus status);
int task_add(pid_t pid, const char *name);
int task_find(pid_t pid);
void task_update(pid_t pid, int raw_status);
void task_print_all(void);
void monitor_with_wait(void);
int monitor_task(pid_t pid);
int monitor_nonblocking(void);

#endif
