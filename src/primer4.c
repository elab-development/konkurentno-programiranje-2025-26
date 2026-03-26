#include <pthread.h>
#include <stdio.h>

int arr[2] = {0, 0};

void *worker(void *arg) {
    int idx = *(int *)arg;

    for (int i = 0; i < 100000; i++) {
        arr[idx]++;
    }

    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    int a = 0, b = 1;

    pthread_create(&t1, NULL, worker, &a);
    pthread_create(&t2, NULL, worker, &b);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("arr[0] = %d\n", arr[0]);
    printf("arr[1] = %d\n", arr[1]);

    return 0;
}
