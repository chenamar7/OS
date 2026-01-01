# Smart Directory Synchronization

This project is a **File Synchronization Tool** that syncs files from a source to a destination directory based on content differences and modification timestamps.

## Functionality

-   **Intelligent Sync**: Copies files only if they are new or have been modified (source is newer than destination).
-   **Content Comparison**: Uses the system `diff` command via `fork` and `exec` to check if files differ before deciding to update.
-   **Timestamp Check**: Uses `stat` to compare modification times (`st_mtime`) to ensure we don't overwrite newer files with older ones.

## Components

-   `file_sync.c`: Main C program containing the synchronization logic.

## How to Run

### Compilation
Compile the program using gcc:

```bash
gcc -o file_sync file_sync.c
```

### Execution
Run the program by specifying source and destination directories:

```bash
./file_sync <source_dir> <destination_dir>
```

Example:
```bash
./file_sync updates current_version
```

## Technical Details
-   **Process Management**: Uses `fork()` and `exec()` to invoke the `cp` command for copying and `diff` for comparison.
-   **IPC**: Uses `wait` to get the exit status of child processes (e.g., checking if `diff` found differences).
-   **File Metadata**: Uses `stat` struct to access file timestamps.
