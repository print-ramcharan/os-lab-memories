/* tiny_threads.c */
#include <pthread.h>
#include <stdio.h>

void *say_hi(void *_) { // Thread entry: ignore argument
    puts("Hi from a thread!");
    return NULL;
}

int main(void) {
    pthread_t tid;      // Thread handle

    pthread_create(&tid, NULL, say_hi, NULL);// start the thread

    pthread_join(tid, NULL); // wait for it to finish
    puts("Back in main.");
    return 0;
}
