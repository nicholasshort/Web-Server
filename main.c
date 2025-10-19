#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>


static void* hello_thread(void* args) {
    printf("Hello: Hello From thread\n");
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    
    if (argc <=1) {
        perror("Not enough arguments");
        return 1;
    }

    int num_threads = atoi(argv[1]);

    for (int i = 0; i < num_threads; i++) {
        pthread_t tid;

        if (pthread_create(&tid, NULL, hello_thread, NULL) != 0) {
            perror("pthread_error");
            return 1;
        }

        if (pthread_join(tid, NULL) != 0) {
            perror("pthread_join");
        }
    }

    printf("Main: In main code\n");

    printf("Exiting main code\n");
    return 0;
}