#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int tickets = 1;
pthread_mutex_t lock;

void *buy_ticket(void *arg) {
    char *name = (char *)arg;

    pthread_mutex_lock(&lock);

    if (tickets > 0) {
        usleep(10000);
        tickets--;
        printf("%s je kupio kartu. Preostalo: %d\n", name, tickets);
    } else {
        printf("%s nije kupio kartu.\n", name);
    }

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&t1, NULL, buy_ticket, "Nit A");
    pthread_create(&t2, NULL, buy_ticket, "Nit B");

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}
