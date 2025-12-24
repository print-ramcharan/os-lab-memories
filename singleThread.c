#include<stdio.h>
#include<unistd.h>
int first(){
    int i;
    for(i = 0;i < 5;i ++){
        printf("\nFirst: %d",i);
        sleep(1);
    }
    return 0;
}
int main(){
    int i;
    first();
    
    for(i = 0; i < 5; i ++){
        printf("\nMain: %d", i);
        sleep(1);
    }
    return 0;
}