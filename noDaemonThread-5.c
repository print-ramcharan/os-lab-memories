#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void* background(void* arg) {
    for (int i = 0; i < 5; i++) {   // finite loop
        printf("Background running... %d\n", i+1);
        sleep(1);
    }
    printf("Background thread exits\n");
    return NULL;
}

int main() {
    pthread_t t;
    pthread_create(&t, NULL, background, NULL);

    // Wait for the background thread (normal thread behavior)
    pthread_join(t, NULL);

    printf("Main thread exits\n");
    return 0;
}
