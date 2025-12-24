#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MSG_SIZE 50

void print_diagram_two_way() {
    printf("\n");
    printf("     +---------+                +---------+\n");
    printf("     | Parent  | --- Pipe 1 --> |  Child  |\n");
    printf("     | Process |                | Process |\n");
    printf("     |         | <-- Pipe 2 --- |         |\n");
    printf("     +---------+                +---------+\n");
    printf("\n");
}

int main() {
    int p1[2], p2[2]; // Two pipes for two-way communication
    pid_t pid;
    char parent_msg[] = "Hello from parent!";
    char child_msg[] = "Hi, parent!";
    char buffer[MSG_SIZE];

    // Create pipe 1 (parent writes, child reads)
    if (pipe(p1) == -1) {
        perror("pipe p1");
        exit(EXIT_FAILURE);
    }

    // Create pipe 2 (child writes, parent reads)
    if (pipe(p2) == -1) {
        perror("pipe p2");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        // Close unused pipe ends
        close(p1[0]); // Parent doesn't read from p1
        close(p2[1]); // Parent doesn't write to p2

        printf("Parent: Diagram of two-way communication:\n");
        print_diagram_two_way();

        printf("Parent: Sending message to child...\n");
        write(p1[1], parent_msg, strlen(parent_msg) + 1);
        printf("Parent: Waiting for reply from child...\n");
        read(p2[0], buffer, MSG_SIZE);
        printf("Parent: Received message: \"%s\"\n", buffer);

        // Close remaining pipe ends
        close(p1[1]);
        close(p2[0]);
        wait(NULL); // Wait for child to exit
        printf("Parent: Child process finished.\n");

    } else { // Child process
        // Close unused pipe ends
        close(p1[1]); // Child doesn't write to p1
        close(p2[0]); // Child doesn't read from p2

        printf("Child: Waiting for message from parent...\n");
        read(p1[0], buffer, MSG_SIZE);
        printf("Child: Received message: \"%s\"\n", buffer);

        printf("Child: Replying to parent...\n");
        write(p2[1], child_msg, strlen(child_msg) + 1);

        // Close remaining pipe ends
        close(p1[0]);
        close(p2[1]);
        exit(EXIT_SUCCESS);
    }

    return 0;
}
