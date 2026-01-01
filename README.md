# Operating Systems (OS) Workspace

This workspace contains various projects demonstrating core Operating System concepts, ranging from shell scripting to process management, concurrency, and file system operations.

## Projects Overview

### 1. [News Broadcasting System](./News_Broadcasting_System)
A C++ **concurrency simulation** implementing the Producer-Consumer pattern.
-   **Concepts**: Threads, Semaphores, Mutexes, Bounded Buffers, Dispatching.
-   **Goal**: Safely route news items (Sports, News, Weather) from multiple producers to a screen through concurrent queues.

### 2. [Bash Chess Demonstrator](./Bash_Chess_Demonstrator)
A **Bash scripting** project that simulates chess games.
-   **Concepts**: Shell scripting, File I/O, Python integration, String parsing.
-   **Goal**: Read PGN files and visualize the game board state step-by-step in the terminal.

### 3. [Process Management Tournament](./Process_Management_Tournament)
A C process management simulation representing a gladiator fight.
-   **Concepts**: `fork()`, `exec()`, `wait()`, PID management, Process synchronization.
-   **Goal**: Spawn multiple child processes that "fight" (interact/wait) until a winner (last process standing) is determined.

### 4. [Recursive Directory Copy](./Recursive_Dir_Copy)
A C system utility for backing up directories.
-   **Concepts**: File System API (`opendir`, `readdir`), Hard/Symbolic links, Inodes.
-   **Goal**: Recursively copy a directory structure while using hard links for regular files to save space.

### 5. [Smart Directory Synchronization](./Smart_Dir_Sync)
A C tool for synchronizing file contents between folders.
-   **Concepts**: `stat` (Timestamps), `fork`/`exec` (External commands like `diff`), `cp`.
-   **Goal**: Update destination files only if the source version is different and newer.