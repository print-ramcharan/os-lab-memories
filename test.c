#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void* background(void* arg) {
    for (int i = 0; i < 5; i++) {
        printf("Background running... %d\n", i+1);
        sleep(1);
    }
    printf("Background thread exits\n");
    return NULL;
}
int main() {
    pthread_t t;
    pthread_create(&t, NULL, background, NULL);

    sleep(2);
    printf("Main thread exits\n");
    return 0;   // process ends, background killed
}
