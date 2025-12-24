#include <stdio.h>
#include <pthread.h>

void* func1(void* arg) { printf("Hello from thread 1\n"); return NULL; }
void* func2(void* arg) { printf("Hello from thread 2\n"); return NULL; }

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, func1, NULL);
    pthread_create(&t2, NULL, func2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
