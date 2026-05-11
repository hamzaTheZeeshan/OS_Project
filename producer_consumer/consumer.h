#ifndef CONSUMER_H
#define CONSUMER_H

#include "monitor.h"

typedef struct
{
    int id;
    Monitor *monitor;
} ConsumerArgs;

void *consumer_thread(void *arg);

#endif