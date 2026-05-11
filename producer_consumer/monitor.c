#include "monitor.h"
#include "display.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void monitor_init(Monitor *m, int buffer_size, int num_producers, int num_consumers)
{
    m->buffer_size = buffer_size;
    m->count = 0;
    m->head = 0;
    m->tail = 0;
    m->num_producers = num_producers;
    m->num_consumers = num_consumers;
    m->producer_turn = 1;
    m->consumer_turn = 1;
    m->total_produced = 0;
    m->total_consumed = 0;

    for (int i = 0; i < buffer_size; i++)
    {
        m->buffer[i].value = -1;
        m->buffer[i].priority = LOW;
    }

    m->producer_counts = calloc(num_producers + 1, sizeof(int));
    m->consumer_counts = calloc(num_consumers + 1, sizeof(int));

    pthread_mutex_init(&m->mutex, NULL);
    pthread_cond_init(&m->prod_cond, NULL);
    pthread_cond_init(&m->cons_cond, NULL);

    sem_unlink("/mon_empty");
    sem_unlink("/mon_filled");
    m->empty_slots = sem_open("/mon_empty", O_CREAT, 0644, buffer_size);
    m->filled_slots = sem_open("/mon_filled", O_CREAT, 0644, 0);
}

void monitor_print_buffer(Monitor *m)
{
    display_buffer(m);
}

static int find_best_item(Monitor *m)
{
    int best_real = -1;
    int best_poison = -1;

    for (int i = 0; i < m->buffer_size; i++)
    {
        if (m->buffer[i].value == -1)
            continue;

        if (m->buffer[i].value == POISON)
        {
            if (best_poison == -1)
                best_poison = i;
            continue;
        }

        if (best_real == -1)
            best_real = i;
        else if (m->buffer[i].priority > m->buffer[best_real].priority)
            best_real = i;
    }

    return (best_real != -1) ? best_real : best_poison;
}

void monitor_put(Monitor *m, Item item, int producer_id)
{
    sem_wait(m->empty_slots);
    pthread_mutex_lock(&m->mutex);

    while (m->producer_turn != producer_id)
        pthread_cond_wait(&m->prod_cond, &m->mutex);

    int slot = -1;
    for (int i = 0; i < m->buffer_size; i++)
    {
        if (m->buffer[i].value == -1)
        {
            m->buffer[i] = item;
            slot = i;
            break;
        }
    }
    m->count++;

    if (item.value != POISON)
    {
        m->total_produced++;
        m->producer_counts[producer_id]++;
    }

    char msg[128];
    if (item.value == POISON)
    {
        sprintf(msg, "Producer %d PUT POISON PILL", producer_id);
        display_poison(producer_id, "Producer");
    }
    else
    {
        sprintf(msg, "Producer %d PUT item %d [%s priority]",
                producer_id, item.value,
                item.priority == HIGH ? "HIGH" : "LOW");
        display_producer_action(producer_id, item.value, item.priority, slot);
    }
    logger_log(msg);
    display_buffer(m);

    m->producer_turn = (m->producer_turn % m->num_producers) + 1;
    pthread_cond_broadcast(&m->prod_cond);

    pthread_mutex_unlock(&m->mutex);
    sem_post(m->filled_slots);
}

Item monitor_get(Monitor *m, int consumer_id)
{
    sem_wait(m->filled_slots);
    pthread_mutex_lock(&m->mutex);

    while (m->consumer_turn != consumer_id)
        pthread_cond_wait(&m->cons_cond, &m->mutex);

    int idx = find_best_item(m);
    Item item = m->buffer[idx];
    m->buffer[idx].value = -1;
    m->buffer[idx].priority = LOW;
    m->count--;

    if (item.value != POISON)
    {
        m->total_consumed++;
        m->consumer_counts[consumer_id]++;

        char msg[128];
        sprintf(msg, "Consumer %d GOT item %d [%s priority]",
                consumer_id, item.value,
                item.priority == HIGH ? "HIGH" : "LOW");
        display_consumer_action(consumer_id, item.value, item.priority, idx);
        logger_log(msg);
        display_buffer(m);
    }

    m->consumer_turn = (m->consumer_turn % m->num_consumers) + 1;
    pthread_cond_broadcast(&m->cons_cond);

    pthread_mutex_unlock(&m->mutex);
    sem_post(m->empty_slots);

    return item;
}

void monitor_print_stats(Monitor *m)
{
    printf("\n=== Thread Statistics ===\n");
    for (int i = 1; i <= m->num_producers; i++)
        printf("  Producer %d produced: %d items\n", i, m->producer_counts[i]);
    for (int i = 1; i <= m->num_consumers; i++)
        printf("  Consumer %d consumed: %d items\n", i, m->consumer_counts[i]);
    printf("  Total produced: %d\n", m->total_produced);
    printf("  Total consumed: %d\n", m->total_consumed);
}

void monitor_destroy(Monitor *m)
{
    pthread_mutex_destroy(&m->mutex);
    pthread_cond_destroy(&m->prod_cond);
    pthread_cond_destroy(&m->cons_cond);
    sem_close(m->empty_slots);
    sem_close(m->filled_slots);
    sem_unlink("/mon_empty");
    sem_unlink("/mon_filled");
    free(m->producer_counts);
    free(m->consumer_counts);
}