#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

//sta se desava sa i bez join

void* worker(void* arg)
{
    (void)arg;

    for (int i = 1; i <= 5; i++) {
        printf("Radna nit: %d\n", i);
        usleep(30000);
    }

    return NULL;
}

int main(void)
{
    pthread_t t;

    pthread_create(&t, NULL, worker, NULL);

    printf("Main ceka nit.\n");
    // pthread_join(t, NULL);
    //
    // printf("Main: nit je zavrsila.\n");
    return 0;
}
