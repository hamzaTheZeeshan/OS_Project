#ifndef MONITOR_H
#define MONITOR_H

#include <pthread.h>
#include <semaphore.h>
#include "logger.h"

#define MAX_BUFFER 20
#define HIGH 2
#define LOW 1
#define POISON -999

typedef struct
{
    int value;
    int priority;
} Item;

typedef struct
{
    Item buffer[MAX_BUFFER];
    int buffer_size;
    int count;
    int head; // next empty slot
    int tail; // next filled slot

    pthread_mutex_t mutex;
    sem_t *empty_slots;
    sem_t *filled_slots;
    pthread_cond_t prod_cond;
    pthread_cond_t cons_cond;

    int producer_turn;
    int consumer_turn;
    int num_producers;
    int num_consumers;

    int *producer_counts;
    int *consumer_counts;
    int total_produced;
    int total_consumed;
} Monitor;

void monitor_init(Monitor *m, int buffer_size, int num_producers, int num_consumers);
void monitor_put(Monitor *m, Item item, int producer_id);
Item monitor_get(Monitor *m, int consumer_id);
void monitor_destroy(Monitor *m);
void monitor_print_buffer(Monitor *m);
void monitor_print_stats(Monitor *m);

#endif