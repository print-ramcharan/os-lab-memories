
#include <stdio.h>
#include <unistd.h>

int main() {
    void *start = sbrk(0);
    printf("Program break initially at %p\n", start);
    sbrk(4096);                       /* add 4 KB */
    printf("Program break after sbrk: %p\n", sbrk(0));
    return 0;
}
