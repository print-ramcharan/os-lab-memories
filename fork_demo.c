#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {                       /* child */
        printf("Child PID=%d UID=%d\n", getpid(), getuid());
        size_t sz = 50 * 1024 * 1024;     /* 50 MB */
        char *mem = malloc(sz);
        if (!mem) { perror("malloc"); return 1; }
        memset(mem, 1, sz);               /* touch pages */
        sleep(2);  /* time to inspect /proc/<pid>/status */
        free(mem);
        exit(42);
    }

    printf("Parent %d created child %d\n", getpid(), pid);
    int st; wait(&st);
    if (WIFEXITED(st))
        printf("Child exit status %d\n", WEXITSTATUS(st));
    return 0;
}
