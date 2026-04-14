#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];
sem_t waiter;

void* philosopher(void* arg) {
    int id = *(int*)arg;
    int left = id;
    int right = (id + 1) % N;

    for (int i = 0; i < 3; i++) {
        printf("Philosopher %d is thinking\n", id);
        usleep(200000);

        // waiter dozvoljava da najvise N-1 filozofa pokusava da uzme viljuske
        sem_wait(&waiter);

        // uzimanje viljuski
        sem_wait(&forks[left]);
        sem_wait(&forks[right]);

        printf("Philosopher %d is eating\n", id);
        usleep(300000);

        // vracanje viljuski
        sem_post(&forks[right]);
        sem_post(&forks[left]);

        sem_post(&waiter);

        printf("Philosopher %d finished eating\n", id);
        usleep(100000);
    }

    return NULL;
}

int main() {
    pthread_t philosophers[N];
    int ids[N];

    sem_init(&waiter, 0, N - 1);

    for (int i = 0; i < N; i++) {
        sem_init(&forks[i], 0, 1);
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(philosophers[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        sem_destroy(&forks[i]);
    }
    sem_destroy(&waiter);

    return 0;
}
