#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define ROUNDS 6

sem_t agent_sem;
sem_t smoker_sem[3];

// 0 = has tobacco
// 1 = has paper
// 2 = has matches

void* agent(void* arg) {
    for (int i = 0; i < ROUNDS; i++) {
        sem_wait(&agent_sem);

        int choice = rand() % 3;

        if (choice == 0) {
            // smoker 0 ima tobacco i moze da pusi
            printf("Agent puts paper + matches on the table\n");
            sem_post(&smoker_sem[0]);
        } else if (choice == 1) {
            // smoker 1 ima paper
            printf("Agent puts tobacco + matches on the table\n");
            sem_post(&smoker_sem[1]);
        } else {
            // smoker 2 ima matches
            printf("Agent puts tobacco + paper on the table\n");
            sem_post(&smoker_sem[2]);
        }
    }

    return NULL;
}

void* smoker(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < ROUNDS / 2 + 2; i++) {
        sem_wait(&smoker_sem[id]);

        if (id == 0) {
            printf("Smoker %d (has tobacco) makes cigarette and smokes\n", id);
        } else if (id == 1) {
            printf("Smoker %d (has paper) makes cigarette and smokes\n", id);
        } else {
            printf("Smoker %d (has matches) makes cigarette and smokes\n", id);
        }

        usleep(300000);

        // nakon sto zavrsi, agent moze ponovo da postavi sastojke
        sem_post(&agent_sem);
    }

    return NULL;
}

int main() {
    pthread_t agent_thread;
    pthread_t smokers[3];
    int ids[3] = {0, 1, 2};

    srand((unsigned int)time(NULL));

    sem_init(&agent_sem, 0, 1);
    for (int i = 0; i < 3; i++) {
        sem_init(&smoker_sem[i], 0, 0);
    }

    pthread_create(&agent_thread, NULL, agent, NULL);

    for (int i = 0; i < 3; i++) {
        pthread_create(&smokers[i], NULL, smoker, &ids[i]);
    }

    pthread_join(agent_thread, NULL);

    sleep(2);

    for (int i = 0; i < 3; i++) {
        sem_destroy(&smoker_sem[i]);
    }
    sem_destroy(&agent_sem);

    return 0;
}
