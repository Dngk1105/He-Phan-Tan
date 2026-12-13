#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>

#define INIT_BALANCE 50
#define NUM_TRANS 100

int balance = INIT_BALANCE;
int credits = 0;
int debits = 0;
int num_trans = NUM_TRANS;
pthread_mutex_t mutex;

void * transactions(void * args) {
    int i, v;

    for (i = 0; i < num_trans; i++) {
        pthread_mutex_lock(&mutex);

        // choose a random value
        srand(time(NULL));
        v = rand() % NUM_TRANS;

        // randomly choose to credit or debit
        if (rand() % 2) {
            // credit
            balance = balance + v;
            credits = credits + v;
        } else {
            // debit
            balance = balance - v;
            debits = debits + v;
        }

        pthread_mutex_unlock(&mutex);
    }

    return 0;
}

int main(int argc, char * argv[]) {
    int n_threads, i;
    pthread_t * threads;
    struct timespec t_start, t_end;
    double elapsed_ms;

    // error check
    if (argc < 2) {
        fprintf(stderr, "ERROR: Require number of threads\n");
        exit(1);
    }

    // convert string to int
    n_threads = atol(argv[1]);
    if (argc >= 3) {
        num_trans = atoi(argv[2]);
    }

    // error check
    if (n_threads <= 0 || num_trans <= 0) {
        fprintf(stderr, "ERROR: Invalid value for number of threads or transactions\n");
        exit(1);
    }

    pthread_mutex_init(&mutex, NULL);

    // allocate array of thread identifiers
    threads = calloc(n_threads, sizeof(pthread_t));

    clock_gettime(CLOCK_MONOTONIC, &t_start);

    // start all threads
    for (i = 0; i < n_threads; i++) {
        pthread_create(&threads[i], NULL, transactions, NULL);
    }

    // wait for all threads finish its jobs
    for (i = 0; i < n_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &t_end);
    elapsed_ms = (t_end.tv_sec - t_start.tv_sec) * 1000.0 +
                 (t_end.tv_nsec - t_start.tv_nsec) / 1000000.0;

    printf("\tCredits:\t%d\n", credits);
    printf("\t Debits:\t%d\n\n", debits);
    printf("%d+%d-%d= \t%d\n", INIT_BALANCE, credits, debits,
           INIT_BALANCE + credits - debits);
    printf("\t Balance:\t%d\n", balance);
    printf("\t Elapsed:\t%.3f ms\n", elapsed_ms);

    pthread_mutex_destroy(&mutex);
    free(threads);

    return 0;
}
