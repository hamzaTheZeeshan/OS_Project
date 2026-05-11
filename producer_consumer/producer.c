#include "producer.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void *producer_thread(void *arg)
{
    ProducerArgs *args = (ProducerArgs *)arg;
    int id = args->id;
    int num_items = args->num_items;
    Monitor *monitor = args->monitor;

    for (int i = 0; i < num_items; i++)
    {
        Item item;
        item.value = (id * 100) + i;

        // randomly assign priority
        item.priority = (rand() % 2 == 0) ? HIGH : LOW;

        monitor_put(monitor, item, id);
        usleep(100000); // 0.1 sec
    }

    // send poison pill to signal done
    // send one poison pill per consumer
    Item poison;
    poison.value = POISON;
    poison.priority = LOW;
    printf("[Producer %d] Sending poison pill 💊\n", id);
    for (int i = 0; i < monitor->num_consumers; i++)
        monitor_put(monitor, poison, id);

    free(args);
    return NULL;
}