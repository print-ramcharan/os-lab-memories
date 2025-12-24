/* arg_threads.c */
#include <pthread.h>
#include <stdio.h>

void* show(void* p){
    printf("id %d\n",*(int*)p);
    return NULL;
}

int main(){
    const int N = 5;
    pthread_t th[N]; int id[N];
    for(int i=0;i<N;i++){ id[i]=i+1;
        pthread_create(&th[i],NULL,show,&id[i]); }
    for(int i=0;i<N;i++) pthread_join(th[i],NULL);
    return 0;
}
