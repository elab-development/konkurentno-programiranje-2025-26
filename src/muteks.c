#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define THREAD_COUNT 4
#define INCREMENTS_PER_THREAD 100000

int shared_counter = 0;

sem_t mutex_sem;

void* worker(void* arg)
{
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        sem_wait(&mutex_sem);

        shared_counter++;

        sem_post(&mutex_sem);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];

    sem_init(&mutex_sem, 0, 1);

    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, worker, NULL) != 0) {
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex_sem);

    printf("Ocekivana vrednost: %d\n", THREAD_COUNT * INCREMENTS_PER_THREAD);
    printf("Dobijena vrednost:   %d\n", shared_counter);

    return 0;
}
