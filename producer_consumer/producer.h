#ifndef PRODUCER_H
#define PRODUCER_H

#include "monitor.h"

typedef struct
{
    int id;
    int num_items;
    Monitor *monitor;
} ProducerArgs;

void *producer_thread(void *arg);

#endif