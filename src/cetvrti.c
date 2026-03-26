#include <pthread.h>
#include <stdio.h>

int counter = 0;

// zameni counter++ sa ovim
// temp = counter;
// temp = temp + 1;
// counter = temp;

void* worker(void* arg)
{
    (void)arg;

    for (int i = 0; i < 100000; i++) {
        counter++;
    }

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Ocekivano: 200000\n");
    printf("Dobijeno : %d\n", counter);

    return 0;
}
