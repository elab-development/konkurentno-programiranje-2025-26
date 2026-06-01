#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define QSIZE 16
#define NTHREADS 4

typedef struct {
    void (*f)(void *);
    void *arg;
} task_t;

task_t queue[QSIZE];
int head = 0, tail = 0;

sem_t slots;
sem_t items;
sem_t qsem;

pthread_t threads[NTHREADS];

void demo_task(void *arg) {
    int x = *(int *)arg;
    printf("thread %lu radi task %d\n", (unsigned long)pthread_self(), x);
    usleep((100 + rand() % 300) * 1000);
    free(arg);
}

void *worker(void *arg) {
    while (1) {
        sem_wait(&items);
        sem_wait(&qsem);

        task_t t = queue[head];
        head = (head + 1) % QSIZE;

        sem_post(&qsem);
        sem_post(&slots);

        if (t.f == NULL)
            break;

        t.f(t.arg);
    }

    return NULL;
}

void submit(void (*f)(void *), void *arg) {
    sem_wait(&slots);
    sem_wait(&qsem);

    queue[tail].f = f;
    queue[tail].arg = arg;
    tail = (tail + 1) % QSIZE;

    sem_post(&qsem);
    sem_post(&items);
}

int main() {
    srand(time(NULL));

    sem_init(&slots, 0, QSIZE);
    sem_init(&items, 0, 0);
    sem_init(&qsem, 0, 1);

    for (int i = 0; i < NTHREADS; i++)
        pthread_create(&threads[i], NULL, worker, NULL);

    for (int i = 0; i < 12; i++) {
        int *x = malloc(sizeof(int));
        *x = i;
        submit(demo_task, x);
    }

    for (int i = 0; i < NTHREADS; i++)
        submit(NULL, NULL); /* poison pill */

    for (int i = 0; i < NTHREADS; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&slots);
    sem_destroy(&items);
    sem_destroy(&qsem);

    return 0;
}
