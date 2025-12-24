#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static void print_mem(pid_t pid) {              /* show VmPeak / VmSize / VmRSS */
    char path[64], line[256];
    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    FILE *f = fopen(path, "r");
    if (!f) { perror("status"); return; }
    printf("--Memory status for PID %d --\n", pid);
    while (fgets(line, sizeof line, f))
        if (!strncmp(line,"VmP",3) || !strncmp(line,"VmS",3) || !strncmp(line,"VmR",3))
            fputs(line, stdout);
    fclose(f);
}

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {                              /* child */
        printf("Child process (PID: %d) started.\n", getpid());
        size_t size = 50 * 1024 * 1024;          /* 50 MB */
        char *mem = malloc(size);
        if (!mem) { perror("malloc"); return 1; }
        memset(mem, 1, size);                    /* touch pages */
        printf("Child process (PID: %d) allocated 50 MB and initialized it.\n", getpid());
        print_mem(getpid());
        printf("Child process finished.\n");
        free(mem);
        return 0;
    }

    printf("Parent process (PID: %d) forked child with PID: %d.\n", getpid(), pid);
    wait(NULL);                                  /* wait for child */
    return 0;
}
