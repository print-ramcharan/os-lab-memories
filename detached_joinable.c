/* detached_joinable.c */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* detached(void* p){ puts("detached");  sleep(1); return NULL; }
void* joinable(void*  p){ puts("joinable"); sleep(1); return NULL; }

int main(){
    pthread_t t1,t2;
    pthread_create(&t1,NULL,detached,NULL);
    pthread_detach(t1);                    /* daemon-like */
    pthread_create(&t2,NULL,joinable,NULL);
    pthread_join(t2,NULL);
    puts("main exit");
    return 0;
}
