// Hen Amar 318850518
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_PATH 1024
#define MAX_FILES 100

// Function declarations
void findAbsPath(const char *path, char *abs_path, int bytes);
void argValidation(int argc, char *argv[]);
void makeCopy(const char *sourcePath, const char *destPath);
void sortFiles(struct dirent **files, int count);
void syncDir(const char *sourceDir, const char *destDir);
int compareFiles(const char *sourcePath, const char *destPath);
void makeDirectory(const char *path);

// Function to validate command line arguments
void argValidation(int argc, char *argv[])
{
    struct stat st;

    // Check number of arguments
    if (argc != 3)
    {
        printf("Usage: file_sync <source_directory> <destination_directory>");
        exit(1);
    }

    // Check if source directory exists
    if (stat(argv[1], &st) != 0)
    {
        printf("Error: Source directory '%s' does not exist.\n", argv[1]);
        exit(1);
    }

    // Check if it's actually a directory and not a file
    if (!S_ISDIR(st.st_mode))
    {
        printf("Error: '%s' is not a directory.\n", argv[1]);
        exit(1);
    }

    // Check if destination directory exists
    if (stat(argv[2], &st) != 0)
    {
        // If it doesn't exist, create it
        makeDirectory(argv[2]);
    }
}

// Function to find absolute path
void findAbsPath(const char *path, char *absPath, int bytes)
{

    char cwd[MAX_PATH];
    getcwd(cwd, sizeof(cwd));
    snprintf(absPath, bytes, "%s/%s", cwd, path);
}

// Function to create a directory
void makeDirectory(const char *path)
{
    pid_t pid = fork();
    if (pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }
    else if (pid == 0)
    {
        // Child process - create directory using mkdir with -p option to create parent directories
        execlp("mkdir", "mkdir", "-p", path, NULL);
        // Gets here only if execlp fails
        // Print error message and exit
        printf("execlp failed\n");
        exit(1);
    }
    else
    {
        // Parent process
        int status;
        // Wait for child process to finish
        if (waitpid(pid, &status, 0) == -1)
        {
            // Print error message and exit
            printf("waitpid failed\n");
            exit(1);
        }

        // Check if mkdir was successful by checking the exit status
        // WIFEXITED checks if the child terminated normally
        // WEXITSTATUS checks the exit status of the child
        // If the exit status is not 0, it means there was an error
        // Print error message and exit
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        {
            printf("Error: Directory creation failed\n");
            exit(1);
        }
        // If the status is 0, it means the directory was created successfully
        // Print success message
        printf("Created destination directory '%s'.\n", path);
    }
}

// Function to copy files
void makeCopy(const char *sourcePath, const char *destPath)
{
    char src[MAX_PATH];
    char dest[MAX_PATH];

    // Get absolute paths for printing
    findAbsPath(sourcePath, src, sizeof(src));
    findAbsPath(destPath, dest, sizeof(dest));

    pid_t pid = fork();
    if (pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }
    else if (pid == 0)
    {
        // Child process - copy file using cp command
        execlp("cp", "cp", sourcePath, destPath, NULL);
        printf("execlp failed\n");
        exit(1);
    }
    else
    {
        // Parent process
        int status;
        if (waitpid(pid, &status, 0) == -1)
        {
            printf("waitpid failed\n");
            exit(1);
        }

        // Check if copy was successful the same way as specified in makeDirectory
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        {
            printf("Error: Copy operation failed\n");
            exit(1);
        }

        printf("Copied: %s -> %s\n", src, dest);
    }
}

// Function to sort files alphabetically to fit the requirements
void sortFiles(struct dirent **files, int count)
{
    // Simple bubble sort 
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (strcmp(files[j]->d_name, files[j + 1]->d_name) > 0)
            {
                // Swap files
                struct dirent *temp = files[j];
                files[j] = files[j + 1];
                files[j + 1] = temp;
            }
        }
    }
}

// Function to synchronize directories
void syncDir(const char *sourceDir, const char *destDir)
{
    // Open source directory and initialize variables
    DIR *dir = opendir(sourceDir);
    struct dirent *file;
    struct dirent *files[MAX_FILES];
    int count = 0;

    // Check if directory opened successfully
    if (dir == NULL)
    {
        printf("opendir failed\n");
        exit(1);
    }

    // save directory entries to array
    file = readdir(dir);
    while (file != NULL)
    {
        // Check if file is a regular file and not a directory or hidden file
        if (file->d_type == DT_REG && file->d_name[0] != '.')
        { 
            // Add file to array
            files[count] = file;
            count++;
        }
        // Get next file
        file = readdir(dir);
    }
    //Close directory
    closedir(dir);

    // Sort the files alphabetically
    sortFiles(files, count);

    // Synchronize files
    for (int i = 0; i < count; i++)
    {
        char sourcePath[MAX_PATH];
        char destPath[MAX_PATH];

        snprintf(sourcePath, sizeof(sourcePath), "%s/%s", sourceDir, files[i]->d_name);
        snprintf(destPath, sizeof(destPath), "%s/%s", destDir, files[i]->d_name);

        // Check if file exists in destination
        if (access(destPath, F_OK) == 0)
        {
            // Compare the files 
            int result = compareFiles(sourcePath, destPath);
            if (result == 0)
            {
                // Files are identical, skip
                printf("File %s is identical. Skipping...\n", files[i]->d_name);
            }
            else if (result == 1)
            {
                // Source file is newer, copy it
                printf("File %s is newer in source. Updating...\n", files[i]->d_name);
                makeCopy(sourcePath, destPath);
            }
            else if (result == 2)
            {
                // Destination file is newer, skip
                printf("File %s is newer in destination. Skipping...\n", files[i]->d_name);
            }
        }
        else
        {
            // If file doesn't exist in destination, copy it
            printf("New file found: %s\n", files[i]->d_name);
            makeCopy(sourcePath, destPath);
        }
    }
    printf("Synchronization complete.\n");
}

// Function to compare files using diff command
int compareFiles(const char *sourcePath, const char *destPath)
{
    pid_t pid = fork();
    if (pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }
    else if (pid == 0)
    {
        // Child process - compare files using diff command
        int null_fd = open("/dev/null", O_WRONLY);
        dup2(null_fd, STDOUT_FILENO);
        close(null_fd);
        execl("/usr/bin/diff", "diff", "-q", sourcePath, destPath, NULL);
        printf("execl failed\n");
        exit(1);
    }
    else
    {
        // Parent process
        int status;
        if (waitpid(pid, &status, 0) == -1)
        {
            printf("waitpid failed\n");
            exit(1);
        }

        // // Check if the differnce check was successful the same way as specified in makeDirectory
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
        {
            // Files are identical
            return 0; 
        }
        else if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
        {
            // Using stat to check which file is newer
            struct stat stSource, stDest;
            if (stat(sourcePath, &stSource) == -1 || stat(destPath, &stDest) == -1)
            {
                printf("stat failed\n");
                exit(1);
            }
            if (stSource.st_mtime > stDest.st_mtime)
            {
                // If source file is newer
                return 1; 
            }
            else
            {
                // If destination file is newer
                return 2; 
            }
        }
        else
        {
            // If diff command failed
            printf("Error: diff command failed\n");
            exit(1);
        }
    }
}

// Main function
int main(int argc, char *argv[])
{
    char cwd[MAX_PATH];

    // Get current working directory in order to print the absolute path
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        // Print error message and exit
        printf("getcwd failed\n");
        exit(1);
    }
    printf("Current working directory: %s\n", cwd);
    argValidation(argc, argv);
    char src[MAX_PATH];
    char dest[MAX_PATH];
    findAbsPath(argv[1], src, sizeof(src));
    findAbsPath(argv[2], dest, sizeof(dest));
    printf("Synchronizing from %s to %s\n", src, dest);
    syncDir(argv[1], argv[2]);
    return 0;
}