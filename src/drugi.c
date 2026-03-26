#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* worker(void* arg)
{
    int id = *(int*)arg;

    for (int i = 1; i <= 3; i++) {
        printf("Nit %d: korak %d\n", id, i);
        usleep(20000);
    }

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    int id1 = 1;
    int id2 = 2;

    pthread_create(&t1, NULL, worker, &id1);
    pthread_create(&t2, NULL, worker, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
