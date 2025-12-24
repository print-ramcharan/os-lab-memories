#include <stdio.h>
#include <pthread.h>

void* download(void* arg) {
    char* url = (char*)arg;
    printf("Downloading from %s\n", url);
    return NULL;
}

int main() {
    pthread_t t;
    char* url = "http://example.com/image.jpg";
    pthread_create(&t, NULL, download, url);
    pthread_join(t, NULL);
    return 0;
}
