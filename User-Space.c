#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define CHILD_COUNT 3

void print_memory_map(pid_t pid) {
    char maps_path[50], smaps_path[50];
    sprintf(maps_path, "/proc/%d/maps", pid);
    sprintf(smaps_path, "/proc/%d/smaps", pid);

    FILE *maps_file = fopen(maps_path, "r");
    FILE *smaps_file = fopen(smaps_path, "r");

    if (!maps_file || !smaps_file) {
        perror("Error opening memory files");
        return;
    }

    printf("%d:\n", pid);
    printf("Address            Kbytes  RSS  Dirty  Mode  Mapping\n");

    char maps_line[256], smaps_line[256];
    char address[50], perm[10], mapping[100];
    int kbytes = 0, rss = 0, dirty = 0;

    while (fgets(maps_line, sizeof(maps_line), maps_file)) {
        sscanf(maps_line, "%49s %9s %*s %*s %*s %99s",
               address, perm, mapping);

        while (fgets(smaps_line, sizeof(smaps_line), smaps_file)) {
            if (strncmp(smaps_line, "Size:", 5) == 0)
                sscanf(smaps_line, "Size: %d", &kbytes);
            else if (strncmp(smaps_line, "Rss:", 4) == 0)
                sscanf(smaps_line, "Rss: %d", &rss);
            else if (strncmp(smaps_line, "Dirty:", 6) == 0) {
                sscanf(smaps_line, "Dirty: %d", &dirty);
                break;
            }
        }

        printf("%-18s %-6d %-6d %-6d %-5s %s\n",
               address, kbytes, rss, dirty, perm, mapping);
    }

    fclose(maps_file);
    fclose(smaps_file);
}

int main() {
    pid_t parent_pid = getpid();
    printf("Parent PID: %d\n", parent_pid);

    for (int i = 0; i < CHILD_COUNT; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            void *ptr = malloc(1024 * 1024);
            memset(ptr, 1, 1024 * 1024);

            printf(" |-Child PID: %d (PPID: %d)\n", getpid(), getppid());
            printf(" |-Dynamic Memory Address: %p\n", ptr);

            sleep(10);
            print_memory_map(getpid());

            free(ptr);
            exit(0);
        }
        usleep(50000);
    }

    for (int i = 0; i < CHILD_COUNT; i++)
        wait(NULL);

    return 0;
}
