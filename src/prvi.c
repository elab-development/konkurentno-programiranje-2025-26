#include <pthread.h>
#include <stdio.h>


void* worker(void* arg)
{
    (void)arg;
    printf("Zdravo iz radne niti.\n");
    return NULL;
}

int main(void)
{
    pthread_t t;

    printf("Main: pre kreiranja niti.\n");

    pthread_create(&t, NULL, worker, NULL);

    // pthread_join(t, NULL);
    //
    // printf("Main: nakon zavrsetka niti.\n");
    return 0;
}
