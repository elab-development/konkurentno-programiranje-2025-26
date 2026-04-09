#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

sem_t a_done;
sem_t b_done;

void* thread_A(void* arg)
{

    printf("A: a1\n");
    sem_post(&a_done);

    sem_wait(&b_done);

    printf("A: a2\n");

    return NULL;
}

void* thread_B(void* arg)
{
    printf("B: b1\n");

    sem_post(&b_done);

    sem_wait(&a_done);

    printf("B: b2\n");

    return NULL;
}

int main(void)
{
    pthread_t A, B;

    sem_init(&a_done, 0, 0);
    sem_init(&b_done, 0, 0);

    if (pthread_create(&A, NULL, thread_A, NULL) != 0) {
        perror("pthread_create A");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&B, NULL, thread_B, NULL) != 0) {
        perror("pthread_create B");
        exit(EXIT_FAILURE);
    }

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    sem_destroy(&a_done);
    sem_destroy(&b_done);

    return 0;
}
