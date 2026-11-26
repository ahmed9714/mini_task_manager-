#include "task_monitor.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef struct {
    pid_t pid;
    char name[128];
    TaskStatus status;
    int exit_code;
} MonitoredTask;

static MonitoredTask tasks[MAX_TASKS];
int task_count = 0;

const char *status_str(TaskStatus status) {
    switch (status) {
        case TASK_RUNNING:   return "RUNNING";
        case TASK_COMPLETED: return "COMPLETED";
        case TASK_FAILED:    return "FAILED";
        case TASK_KILLED:    return "KILLED";
        default:             return "UNKNOWN";
    }
}

int task_add(pid_t pid, const char *name) {
    if (task_count >= MAX_TASKS) {
        return -1;
    }
    tasks[task_count].pid = pid;
    strncpy(tasks[task_count].name, name ? name : "unnamed", sizeof(tasks[task_count].name) - 1);
    tasks[task_count].name[sizeof(tasks[task_count].name) - 1] = '\0';
    tasks[task_count].status = TASK_RUNNING;
    tasks[task_count].exit_code = -1;
    task_count++;
    return 0;
}

int task_find(pid_t pid) {
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].pid == pid) {
            return i;
        }
    }
    return -1;
}

void task_update(pid_t pid, int raw_status) {
    int idx = task_find(pid);
    if (idx < 0) {
        return;
    }
    if (WIFEXITED(raw_status)) {
        int code = WEXITSTATUS(raw_status);
        tasks[idx].exit_code = code;
        tasks[idx].status = (code == 0) ? TASK_COMPLETED : TASK_FAILED;
    } else if (WIFSIGNALED(raw_status)) {
        tasks[idx].exit_code = WTERMSIG(raw_status);
        tasks[idx].status = TASK_KILLED;
    }
}

void task_print_all(void) {
    printf("\n%-8s %-25s %-12s %-10s\n", "PID", "NAME", "STATUS", "EXIT CODE");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < task_count; i++) {
        printf("%-8d %-25s %-12s %-10d\n",
               tasks[i].pid,
               tasks[i].name,
               status_str(tasks[i].status),
               tasks[i].exit_code);
    }
}

void monitor_with_wait(void) {
    int raw_status;
    pid_t pid;
    while ((pid = wait(&raw_status)) > 0) {
        task_update(pid, raw_status);
    }
}

int monitor_task(pid_t pid) {
    int raw_status;
    pid_t res = waitpid(pid, &raw_status, 0);
    if (res < 0) {
        return -1;
    }
    task_update(res, raw_status);
    return 0;
}

int monitor_nonblocking(void) {
    int raw_status;
    pid_t pid;
    int running = 0;

    for (int i = 0; i < task_count; i++) {
        if (tasks[i].status == TASK_RUNNING) {
            pid = waitpid(tasks[i].pid, &raw_status, WNOHANG);
            if (pid > 0) {
                task_update(pid, raw_status);
            } else if (pid == 0) {
                running++;
            }
        }
    }
    return running;
}
