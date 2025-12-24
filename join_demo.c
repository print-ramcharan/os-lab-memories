/* join_demo.c */
#include <pthread.h>
#include <stdio.h>

void* work(void* p){
    printf("thread %d\n",*(int*)p);
    return NULL;
}

int main(){
    pthread_t a,b; int x=1,y=2;
    pthread_create(&a,NULL,work,&x);
    pthread_create(&b,NULL,work,&y);
    pthread_join(a,NULL);
    pthread_join(b,NULL);
    puts("both done");
    return 0;
}
