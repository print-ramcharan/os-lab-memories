/* setuid_demo.c */
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Before: UID=%d\n", getuid());
    if (setuid(1000) == -1) { perror("setuid"); return 1; }
    printf("After: UID=%d\n", getuid());
    return 0;
}
