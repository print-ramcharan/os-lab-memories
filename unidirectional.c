#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MSG_SIZE 50

void print_diagram_one_way() {
    printf("\n");
    printf("     +---------+         +---------+\n");
    printf("     | Parent  | --pipe->|  Child  |\n");
    printf("     +---------+         +---------+\n");
    printf("          |                  ^\n");
    printf("     write fd[1]        read fd[0]\n");
    printf("\n");
}

int main() {
    int fd[2];
    pid_t pid;
    char message[] = "Hello from parent (unidirectional)!";
    char buffer[MSG_SIZE];

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent process: write
        close(fd[0]); // Close unused read end
        printf("Parent: Diagram of unidirectional communication:\n");
        print_diagram_one_way();

        printf("Parent: Sending message to child...\n");
        write(fd[1], message, strlen(message) + 1);
        close(fd[1]); // Close write end after sending
        wait(NULL);
        printf("Parent: Child process finished.\n");

    } else {
        // Child process: read
        close(fd[1]); // Close unused write end
        printf("Child: Waiting for message from parent...\n");
        read(fd[0], buffer, MSG_SIZE);
        printf("Child: Received message: \"%s\"\n", buffer);
        close(fd[0]); // Close read end after reading
        exit(EXIT_SUCCESS);
    }

    return 0;
}
