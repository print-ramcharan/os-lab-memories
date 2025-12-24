/* nice_demo.c */
#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>

int main() {
    int old = getpriority(PRIO_PROCESS, 0);
    int new = nice(5);               /* increase niceness (= lower priority) */
    printf("Old nice=%d, new nice=%d\n", old, new);
    printf("Sleeping 5 s …\n");
    sleep(5);
    return 0;
}
