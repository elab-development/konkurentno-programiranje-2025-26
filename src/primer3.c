#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int *shared = NULL;

void *init_resource(void *arg) {
    char *name = (char *)arg;

    if (shared == NULL) {
        usleep(10000);
        shared = malloc(sizeof(int));
        *shared = 42;
        printf("%s je inicijalizovao resurs\n", name);
    } else {
        printf("%s je video da resurs vec postoji\n", name);
    }

    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, init_resource, "Nit A");
    pthread_create(&t2, NULL, init_resource, "Nit B");

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    if (shared != NULL) {
        printf("shared = %d\n", *shared);
        free(shared);
    }

    return 0;
}
