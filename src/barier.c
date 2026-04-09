#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREAD_COUNT 5

sem_t count_mutex;
sem_t barrier_sem;

/*
 * Broj niti koje su stigle do barijere.
 */
int arrived_count = 0;

void barrier_point(void)
{
    /*
     * Više niti može stići skoro istovremeno, pa ++ mora biti zaštićen.
     */
    sem_wait(&count_mutex);

    arrived_count++;

    /*
     * Ako je ova nit poslednja koja je stigla do barijere.
     *
     * Pošto imamo THREAD_COUNT niti, i svaka mora proći dalje,
     * poslednja nit radi sem_post onoliko puta koliko ima niti.
     *
     */
    if (arrived_count == THREAD_COUNT) {
        for (int i = 0; i < THREAD_COUNT; i++) {
            sem_post(&barrier_sem);
        }
    }

    sem_post(&count_mutex);

    /*
     * Svaka nit ovde čeka dok barrier_sem ne bude otvoren.
     * Sve niti koje su stigle pre poslednje će ovde biti blokirane.
     * Poslednja nit ih oslobađa.
     */
    sem_wait(&barrier_sem);
}

void* worker(void* arg)
{
    int id = *(int*)arg;

    printf("Thread %d: Prvi deo posla\n", id);
    usleep((rand() % 500) * 1000);
    /*
     * Tačka barijere.
     */
    barrier_point();

    printf("Thread %d: Drugi deo posla\n", id);

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT];

    sem_init(&count_mutex, 0, 1);
    sem_init(&barrier_sem, 0, 0);

    for (int i = 0; i < THREAD_COUNT; i++) {
        ids[i] = i;
        if (pthread_create(&threads[i], NULL, worker, &ids[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&count_mutex);
    sem_destroy(&barrier_sem);

    return 0;
}
