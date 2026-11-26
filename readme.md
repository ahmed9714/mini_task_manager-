# Mini OS Task Manager — Project Phase 1 (Processes & System Calls)

## 1. Brief Description of Implemented Functionality
This project implements a modular **Mini OS Task Manager** in C for Linux. It allows users through an interactive command-line menu to:
- Add tasks (commands) up to a maximum capacity (`MAX_TASKS`).
- Execute tasks by ID using child processes.
- List added execution tasks along with their PID, completion state, and exit code.
- Monitor process states (`RUNNING`, `COMPLETED`, `FAILED`, `KILLED`), exit codes, and termination signals, and display organized task tables.

The codebase is organized into modular components:
- `main.c`: Initializes structures, prints parent process identifiers, and runs the interactive menu loop.
- `task_exec.h` / `task_exec.c`: Manages task queuing (`ExecTask`), process creation/execution (`exec_add_task`, `exec_run_task`, `exec_list_tasks`).
- `task_monitor.h` / `task_monitor.c`: Tracks monitored processes (`MonitoredTask`), parses wait status macros, and provides blocking, per-PID, and non-blocking (`WNOHANG`) monitoring helpers.
- `task_status.h` / `task_status.c`: Manages the `TaskManager` table (`TaskEntry`) and prints formatted status reports (`print_task_table`).

---

## 2. Role of Each Process in the Application
- **Parent Process (`mini_os`)**:
  - Starts the interactive CLI, maintains task lists/tables, and handles user choices.
  - Forks a child process whenever a user runs a task by ID.
  - Records the child's PID in the monitoring and task manager structures, waits for the child using `waitpid()` to prevent zombie processes, updates task status/exit/signal info, and keeps the main application responsive.
- **Child Process (Forked per Task)**:
  - Created via `fork()` inside `exec_run_task()`.
  - Prints its own `PID` and its parent's `PPID` (`getpid()` and `getppid()`), flushes `stdout`, and replaces its program image using `execvp()` with `/bin/sh -c <command>`.
  - If `execvp()` fails, it reports the error and exits immediately with `_exit(127)` so it does not continue executing parent code.

---

## 3. Explanation of System Calls Used and Their Purposes
- **`fork()`**: Duplicates the calling process into a parent process (receives child `PID`) and a new child process (receives `0`), enabling isolated execution of each task command.
- **`execvp()`**: Replaces the child process image with `/bin/sh` executing `"-c"` and the task command string, allowing shell commands and arguments to run cleanly inside the child.
- **`waitpid()`**: Used by the parent in `exec_run_task()` (blocking wait) to synchronize with the child, collect its termination status, and prevent zombie processes; also used with `WNOHANG` in `monitor_nonblocking()` for non-blocking status checks.
- **`wait()`**: Used in `monitor_with_wait()` to reap terminated child processes and update their recorded status.
- **`getpid()` and `getppid()`**: Retrieve the current process ID and parent process ID to display and verify parent-child relationships.
- **Status Inspection Macros (`WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`, `WTERMSIG`)**: Determine whether a child exited normally (and retrieve its exit code) or was terminated by a signal (and retrieve the signal number).

---

## 4. Instructions for Compiling and Running on Linux

### Compile
From the project directory containing all `.c` and `.h` files, run:
```bash
gcc -Wall -Wextra -o mini_os main.c task_exec.c task_status.c task_monitor.c
```

### Run
```bash
./mini_os
```

### Suggested Verification Flow
1. Note the printed **Parent PID** and **PPID** at startup.
2. Select `1` to add commands (for example, `echo hello` or `ls -la`).
3. Select `2` and enter a task ID to fork/execute it and observe child `PID`/`PPID` and exit status.
4. Select `3` or `4` to inspect the task lists and full `TaskManager` table.
5. Select `5` to exit cleanly.