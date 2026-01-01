# Recursive Directory Copy

This project implements a **system utility** to recursively backup a directory contents to a destination folder. It demonstrates deep knowledge of Linux file system calls and directory traversal.

## Functionality

-   **Recursive Traversal**: Uses `opendir` and `readdir` to walk through the source directory and all subdirectories.
-   **Structure Replication**: Recreates the destination directory structure using `mkdir` with permissions matching the source (`stat`/`chmod`).
-   **Efficient Copying**: Instead of copying file data, it creates **hard links** (`link`) for regular files, saving disk space.
-   **Symlink Handling**: Correctly preserves symbolic links using `readlink` and `symlink`.

## Components

-   `backup.c`: The main C source code.
-   `tester.sh`: A shell script to verify the backup performed correctly.

## How to Run

### Compilation
Compile the program using gcc:

```bash
gcc -o backup backup.c
```

### Execution
Run the program with source and destination arguments:

```bash
./backup <source_dir> <destination_dir>
```

Example:
```bash
./backup my_data my_backup
```

### Testing
You can run the provided tester script to verify functionality:
```bash
./tester.sh
```

## Technical Details
-   **System Calls**: `lstat` (to check file type without following links), `link` (hard links), `symlink` (replicating soft links).
-   **Error Handling**: Checks for existence of source and non-existence of destination to prevent accidental overwrites.
