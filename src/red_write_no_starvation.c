#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define READER_COUNT 5
#define WRITER_COUNT 2
#define READER_LOOPS 3
#define WRITER_LOOPS 3
#define FILE_NAME "shared.txt"

sem_t room_empty;
sem_t turnstile;
sem_t read_count_mutex;

int read_count = 0;

void initialize_file(void)
{
    FILE* file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Initial file content.\n");
    fclose(file);
}

void* reader(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < READER_LOOPS; i++) {
        sem_wait(&turnstile);
        sem_post(&turnstile);

        sem_wait(&read_count_mutex);
        read_count++;

        if (read_count == 1) {
            sem_wait(&room_empty);
        }
        sem_post(&read_count_mutex);

        FILE* file = fopen(FILE_NAME, "r");
        if (file == NULL) {
            exit(EXIT_FAILURE);
        }

        printf("\n[Reader %d] Poceo sa citanjem:\n", id);

        char buffer[256];
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("[Reader %d] %s", id, buffer);
        }

        printf("[Reader %d] Zavrsio sa citanjem.\n\n", id);

        fclose(file);

        sem_wait(&read_count_mutex);
        read_count--;

        if (read_count == 0) {
            sem_post(&room_empty);
        }
        sem_post(&read_count_mutex);

        usleep((100 + rand() % 300) * 1000);
    }

    return NULL;
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < WRITER_LOOPS; i++) {
        sem_wait(&turnstile);

        sem_wait(&room_empty);

        FILE* file = fopen(FILE_NAME, "a");
        if (file == NULL) {
            exit(EXIT_FAILURE);
        }

        fprintf(file, "Writer %d napisao liniju %d\n", id, i + 1);
        printf("[Writer %d] Dodao liniju %d u fajl.\n", id, i + 1);

        fclose(file);

        sem_post(&room_empty);
        sem_post(&turnstile);

        usleep((150 + rand() % 350) * 1000);
    }

    return NULL;
}

int main(void)
{
    srand((unsigned)time(NULL));

    pthread_t readers[READER_COUNT];
    pthread_t writers[WRITER_COUNT];
    int reader_ids[READER_COUNT];
    int writer_ids[WRITER_COUNT];

    initialize_file();

    sem_init(&room_empty, 0, 1);
    sem_init(&turnstile, 0, 1);
    sem_init(&read_count_mutex, 0, 1);

    for (int i = 0; i < READER_COUNT; i++) {
        reader_ids[i] = i + 1;
        if (pthread_create(&readers[i], NULL, reader, &reader_ids[i]) != 0) {
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < WRITER_COUNT; i++) {
        writer_ids[i] = i + 1;
        if (pthread_create(&writers[i], NULL, writer, &writer_ids[i]) != 0) {
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < READER_COUNT; i++) {
        pthread_join(readers[i], NULL);
    }

    for (int i = 0; i < WRITER_COUNT; i++) {
        pthread_join(writers[i], NULL);
    }

    sem_destroy(&room_empty);
    sem_destroy(&turnstile);
    sem_destroy(&read_count_mutex);

    return 0;
}
