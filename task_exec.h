#ifndef TASK_EXEC_H
#define TASK_EXEC_H

#include <sys/types.h>
#include "task_monitor.h"
#include "task_status.h"

#define MAX_CMD_LEN 256

typedef struct {
    int id;
    char command[MAX_CMD_LEN];
    pid_t pid;
    int finished;
    int exit_code;
} ExecTask;

void exec_add_task(ExecTask *tasks, int *count, const char *cmd);
int exec_run_task(ExecTask *task, TaskManager *tm);
void exec_list_tasks(const ExecTask *tasks, int count);

#endif
