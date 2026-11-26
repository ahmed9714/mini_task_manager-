#include "task_status.h"
#include <stdio.h>
#include <string.h>

void init_task_manager(TaskManager *tm) {
    if (!tm) return;
    tm->count = 0;
}

int add_task(TaskManager *tm, pid_t pid, const char *name, TaskStatus status, int exit_code, int term_signal) {
    if (!tm || tm->count >= MAX_TASKS) {
        return -1;
    }

    TaskEntry *entry = &tm->tasks[tm->count];
    entry->pid = pid;
    if (name) {
        strncpy(entry->name, name, MAX_NAME_LEN - 1);
        entry->name[MAX_NAME_LEN - 1] = '\0';
    } else {
        snprintf(entry->name, MAX_NAME_LEN, "task_%d", pid);
    }
    entry->status = status;
    entry->exit_code = exit_code;
    entry->term_signal = term_signal;

    tm->count++;
    return 0;
}

int update_task_status(TaskManager *tm, pid_t pid, TaskStatus new_status, int exit_code, int term_signal) {
    if (!tm) return -1;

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
    if (!tm) return;

    printf("\n==================== MINI OS TASK MANAGER ====================\n");
    printf("%-8s | %-20s | %-10s | %-9s | %-6s\n",
           "PID", "NAME", "STATUS", "EXIT_CODE", "SIGNAL");
    printf("--------------------------------------------------------------\n");

    if (tm->count == 0) {
        printf("No tasks found.\n");
    } else {
        for (int i = 0; i < tm->count; i++) {
            const TaskEntry *t = &tm->tasks[i];
            printf("%-8d | %-20s | %-10s | %-9d | %-6d\n",
                   t->pid,
                   t->name,
                   status_to_string(t->status),
                   t->exit_code,
                   t->term_signal);
        }
    }
    printf("==============================================================\n\n");
}
