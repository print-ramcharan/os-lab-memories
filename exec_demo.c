/* exec_demo.c */
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("About to run `ls -l` via execvp …\n");
    char *args[] = {"ls", "-l", NULL};
    execvp("ls", args);           /* only runs this line on success */
    perror("execvp failed");      /* reached only if exec fails */
    return 1;
}
