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

void * transactions(void * args) {
    int i, v;

    for (i = 0; i < num_trans; i++) {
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
    }

    return 0;
}

int main(int argc, char * argv[]) {
    int n_threads, i;
    pthread_t * threads;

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

    // allocate array of thread identifiers
    threads = calloc(n_threads, sizeof(pthread_t));

    // start all threads
    for (i = 0; i < n_threads; i++) {
        pthread_create(&threads[i], NULL, transactions, NULL);
    }

    // wait for all threads finish its jobs
    for (i = 0; i < n_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\tCredits:\t%d\n", credits);
    printf("\t Debits:\t%d\n\n", debits);
    printf("%d+%d-%d= \t%d\n", INIT_BALANCE, credits, debits,
           INIT_BALANCE + credits - debits);
    printf("\t Balance:\t%d\n", balance);

    // free array
    free(threads);

    return 0;
}
