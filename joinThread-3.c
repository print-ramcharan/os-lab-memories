#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* worker(void* arg) {
    sleep(2);
    printf("Worker done\n");
    return NULL;
}

int main() {
    pthread_t t;
    pthread_create(&t, NULL, worker, NULL);
    // pthread_join(t, NULL); // with join -> waits
    printf("Main may exit before worker!\n");
    pthread_join(t, NULL); 
    return 0;
}
