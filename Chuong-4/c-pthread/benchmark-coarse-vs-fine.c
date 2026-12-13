#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>

#define INIT_BALANCE 50
#define MAX_AMOUNT 100

int balance = INIT_BALANCE;
int credits = 0;
int debits = 0;
int num_trans = 50000;
int use_fine = 0;

pthread_mutex_t coarse_lock;
pthread_mutex_t b_lock, c_lock, d_lock;

static inline unsigned int xorshift32(unsigned int *state) {
    unsigned int x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static inline int simulate_tx_work(unsigned int *seed) {
    unsigned int acc = xorshift32(seed);
    for (int k = 0; k < 200; k++) {
        acc = acc * 1664525u + 1013904223u;
    }
    return (int)(acc % MAX_AMOUNT);
}

void * transactions(void * args) {
    long tid = (long)(intptr_t)args;
    unsigned int seed = (unsigned int)(time(NULL) ^ ((uintptr_t)tid * 2654435761u) ^ 0x9e3779b9u);
    if (seed == 0) seed = 1;

    for (int i = 0; i < num_trans; i++) {
        if (!use_fine) {
            pthread_mutex_lock(&coarse_lock);

            int v = simulate_tx_work(&seed);
            int is_credit = (xorshift32(&seed) & 1u);
            if (is_credit) {
                balance = balance + v;
                credits = credits + v;
            } else {
                balance = balance - v;
                debits = debits + v;
            }

            pthread_mutex_unlock(&coarse_lock);
        } else {
            int v = simulate_tx_work(&seed);
            int is_credit = (xorshift32(&seed) & 1u);

            if (is_credit) {
                pthread_mutex_lock(&b_lock);
                balance = balance + v;
                pthread_mutex_unlock(&b_lock);

                pthread_mutex_lock(&c_lock);
                credits = credits + v;
                pthread_mutex_unlock(&c_lock);
            } else {
                pthread_mutex_lock(&b_lock);
                balance = balance - v;
                pthread_mutex_unlock(&b_lock);

                pthread_mutex_lock(&d_lock);
                debits = debits + v;
                pthread_mutex_unlock(&d_lock);
            }
        }
    }

    return NULL;
}

int main(int argc, char * argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <coarse|fine> <n_threads> <num_trans>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "fine") == 0) {
        use_fine = 1;
    } else if (strcmp(argv[1], "coarse") == 0) {
        use_fine = 0;
    } else {
        fprintf(stderr, "ERROR: mode must be 'coarse' or 'fine'\n");
        return 1;
    }

    int n_threads = atoi(argv[2]);
    num_trans = atoi(argv[3]);
    if (n_threads <= 0 || num_trans <= 0) {
        fprintf(stderr, "ERROR: Invalid n_threads or num_trans\n");
        return 1;
    }

    pthread_mutex_init(&coarse_lock, NULL);
    pthread_mutex_init(&b_lock, NULL);
    pthread_mutex_init(&c_lock, NULL);
    pthread_mutex_init(&d_lock, NULL);

    pthread_t * threads = calloc(n_threads, sizeof(pthread_t));
    struct timespec t_start, t_end;
    clock_gettime(CLOCK_MONOTONIC, &t_start);

    for (int i = 0; i < n_threads; i++) {
        pthread_create(&threads[i], NULL, transactions, (void *)(intptr_t)(i + 1));
    }
    for (int i = 0; i < n_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &t_end);
    double elapsed_ms = (t_end.tv_sec - t_start.tv_sec) * 1000.0 +
                        (t_end.tv_nsec - t_start.tv_nsec) / 1000000.0;

    printf("\tMode:\t%s\n", use_fine ? "fine" : "coarse");
    printf("\tCredits:\t%d\n", credits);
    printf("\t Debits:\t%d\n\n", debits);
    printf("%d+%d-%d= \t%d\n", INIT_BALANCE, credits, debits,
           INIT_BALANCE + credits - debits);
    printf("\t Balance:\t%d\n", balance);
    printf("\t Elapsed:\t%.3f ms\n", elapsed_ms);

    pthread_mutex_destroy(&coarse_lock);
    pthread_mutex_destroy(&b_lock);
    pthread_mutex_destroy(&c_lock);
    pthread_mutex_destroy(&d_lock);
    free(threads);

    return 0;
}
