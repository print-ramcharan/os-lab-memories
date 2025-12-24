#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void* background(void* arg) {
    while (1) { printf("Daemon running...\n"); sleep(1); }
    return NULL;
}

int main() {
    pthread_t t;
    pthread_create(&t, NULL, background, NULL);
    pthread_detach(t); // daemon-like
    sleep(3); // main exits, background ends
    // pthread_join(t, NULL);
    printf("Main thread exits\n");
    // pthread_join(t,NULL);

    return 0;
}
