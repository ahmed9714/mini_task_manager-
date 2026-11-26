#include "task_exec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void exec_add_task(ExecTask *tasks, int *count, const char *cmd) {
    if (*count >= MAX_TASKS) {
        printf("Task list full (max %d).\n", MAX_TASKS);
        return;
    }

    ExecTask t;
    t.id = *count + 1;
    strncpy(t.command, cmd, MAX_CMD_LEN - 1);
    t.command[MAX_CMD_LEN - 1] = '\0';
    t.pid = -1;
    t.finished = 0;
    t.exit_code = -1;

    tasks[*count] = t;
    (*count)++;
    printf("Added task #%d: %s\n", t.id, t.command);
}

int exec_run_task(ExecTask *task, TaskManager *tm) {
    if (!task) return -1;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        printf("[Child] PID=%d | PPID=%d | Executing: %s\n", getpid(), getppid(), task->command);
        fflush(stdout);
        char *args[] = {"/bin/sh", "-c", task->command, NULL};
        execvp("/bin/sh", args);
        perror("execvp");
        _exit(127);
    }

    task->pid = pid;
    task->finished = 0;
    task_add(pid, task->command);
    if (tm) {
        add_task(tm, pid, task->command, TASK_RUNNING, -1, 0);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return -1;
    }

    task_update(pid, status);
    task->finished = 1;

    if (WIFEXITED(status)) {
        task->exit_code = WEXITSTATUS(status);
        if (tm) {
            update_task_status(tm, pid,
                               (task->exit_code == 0) ? TASK_COMPLETED : TASK_FAILED,
                               task->exit_code, 0);
        }
        printf("Task #%d (PID %d) exited with code %d\n", task->id, pid, task->exit_code);
    } else if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        task->exit_code = -1;
        if (tm) {
            update_task_status(tm, pid, TASK_KILLED, -1, sig);
        }
        printf("Task #%d (PID %d) killed by signal %d\n", task->id, pid, sig);
    }

    return task->exit_code;
}

void exec_list_tasks(const ExecTask *tasks, int count) {
    if (count == 0) {
        printf("No tasks added.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("[%d] %-20s | PID: %-6d | %s (Exit=%d)\n",
               tasks[i].id,
               tasks[i].command,
               tasks[i].pid,
               tasks[i].finished ? "Done" : "Pending",
               tasks[i].exit_code);
    }
}
