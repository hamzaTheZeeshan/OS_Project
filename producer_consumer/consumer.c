#include "consumer.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "display.h"

void *consumer_thread(void *arg)
{
    ConsumerArgs *args = (ConsumerArgs *)arg;
    int id = args->id;
    Monitor *monitor = args->monitor;

    while (1)
    {
        Item item = monitor_get(monitor, id);

        if (item.value == POISON)
        {
            display_shutdown(id);
            free(args);
            return NULL;
        }

        usleep(150000);
    }
}