#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "task_exec.h"

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main(void) {
    printf("Mini OS Parent PID: %d | Parent PPID: %d\n", getpid(), getppid());

    ExecTask exec_tasks[MAX_TASKS];
    int exec_count = 0;
    char line[MAX_CMD_LEN];

    TaskManager tm;
    init_task_manager(&tm);

    while (1) {
        printf("\n1. Add task\n2. Run task by ID\n3. List exec tasks\n4. Print full task table\n5. Exit\nChoice: ");
        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }
        int choice = atoi(line);

        if (choice == 1) {
            printf("Enter command (e.g., ls -la or echo hello): ");
            if (fgets(line, sizeof(line), stdin)) {
                trim_newline(line);
                if (strlen(line) > 0) {
                    exec_add_task(exec_tasks, &exec_count, line);
                }
            }
        } else if (choice == 2) {
            printf("Enter task ID: ");
            if (fgets(line, sizeof(line), stdin)) {
                int id = atoi(line);
                if (id >= 1 && id <= exec_count) {
                    exec_run_task(&exec_tasks[id - 1], &tm);
                } else {
                    printf("Invalid task ID.\n");
                }
            }
        } else if (choice == 3) {
            exec_list_tasks(exec_tasks, exec_count);
        } else if (choice == 4) {
            task_print_all();
            print_task_table(&tm);
        } else if (choice == 5) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
