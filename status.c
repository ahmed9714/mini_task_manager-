#include <stdio.h>
#include <string.h>
#include "task.h"

void init_task_manager(TaskManager *tm) {
    tm->count = 0;
}

int add_task(TaskManager *tm, pid_t pid, const char *name, TaskStatus status, int exit_code, int term_signal) {
    if (tm->count >= MAX_TASKS) {
        printf("Task table is full.\n");
        return -1;
    }

    Task *t = &tm->tasks[tm->count];
    t->pid = pid;
    snprintf(t->name, sizeof(t->name), "%s", name);
    t->status = status;
    t->exit_code = exit_code;
    t->term_signal = term_signal;

    tm->count++;
    return 0;
}

int update_task_status(TaskManager *tm, pid_t pid, TaskStatus new_status, int exit_code, int term_signal) {
    for (int i = 0; i < tm->count; i++) {
        if (tm->tasks[i].pid == pid) {
            tm->tasks[i].status = new_status;
            tm->tasks[i].exit_code = exit_code;
            tm->tasks[i].term_signal = term_signal;
            return 0;
        }
    }
    return -1;
}

const char *status_to_string(TaskStatus status) {
    switch (status) {
        case TASK_RUNNING:   return "RUNNING";
        case TASK_COMPLETED: return "COMPLETED";
        case TASK_FAILED:    return "FAILED";
        case TASK_KILLED:    return "KILLED";
        default:             return "UNKNOWN";
    }
}

void print_task_table(const TaskManager *tm) {
    printf("\n====================== MINI OS TASK MANAGER ======================\n");
    printf("%-8s | %-20s | %-12s | %-9s | %-6s\n",
           "PID", "NAME", "STATUS", "EXIT_CODE", "SIGNAL");
    printf("------------------------------------------------------------------\n");

    if (tm->count == 0) {
        printf("No tasks found.\n");
    } else {
        for (int i = 0; i < tm->count; i++) {
            const Task *t = &tm->tasks[i];
            printf("%-8d | %-20s | %-12s | %-9d | %-6d\n",
                   t->pid,
                   t->name,
                   status_to_string(t->status),
                   t->exit_code,
                   t->term_signal);
        }
    }
    printf("==================================================================\n\n");
}
