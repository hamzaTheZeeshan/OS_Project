#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "monitor.h"
#include "producer.h"
#include "consumer.h"
#include "logger.h"
#include "display.h"

// ─── Dynamic Thread Tracking ──────────────────────────────
#define MAX_THREADS 20

pthread_t prod_threads[MAX_THREADS];
pthread_t cons_threads[MAX_THREADS];
int prod_count = 0;
int cons_count = 0;

Monitor monitor;
int num_items;

// ─── Spawn a new producer ─────────────────────────────────
void add_producer(int id)
{
    ProducerArgs *args = malloc(sizeof(ProducerArgs));
    args->id = id;
    args->num_items = num_items;
    args->monitor = &monitor;
    pthread_create(&prod_threads[prod_count++], NULL, producer_thread, args);
    display_dynamic("Producer", id);
}

// ─── Spawn a new consumer ─────────────────────────────────
void add_consumer(int id)
{
    ConsumerArgs *args = malloc(sizeof(ConsumerArgs));
    args->id = id;
    args->monitor = &monitor;
    pthread_create(&cons_threads[cons_count++], NULL, consumer_thread, args);
    display_dynamic("Consumer", id);
}

// ─── Dynamic Control Thread ───────────────────────────────
void *control_thread(void *arg)
{
    char input[10];
    int next_prod_id = *(int *)arg + 1;
    int next_cons_id = *(int *)arg + 1;

    printf("\n[Control] Commands: +p (add producer)  +c (add consumer)  q (quit)\n\n");

    while (1)
    {
        fgets(input, sizeof(input), stdin);

        if (input[0] == '+' && input[1] == 'p')
        {
            if (prod_count < MAX_THREADS)
            {
                add_producer(next_prod_id++);
                monitor.num_producers++;
            }
            else
            {
                printf("[Control] Max producers reached.\n");
            }
        }
        else if (input[0] == '+' && input[1] == 'c')
        {
            if (cons_count < MAX_THREADS)
            {
                add_consumer(next_cons_id++);
                monitor.num_consumers++;
            }
            else
            {
                printf("[Control] Max consumers reached.\n");
            }
        }
        else if (input[0] == 'q')
        {
            printf("[Control] Quit requested.\n");
            break;
        }
    }
    return NULL;
}

// ─── CLI Menu ─────────────────────────────────────────────
void print_banner()
{
    display_banner();
}

int get_int(const char *prompt, int min, int max)
{
    int val;
    while (1)
    {
        printf("%s (%d-%d): ", prompt, min, max);
        if (scanf("%d", &val) == 1 && val >= min && val <= max)
            break;
        printf("  Invalid input. Try again.\n");
        while (getchar() != '\n')
            ; // flush
    }
    return val;
}

// ─── Main ─────────────────────────────────────────────────
int main()
{
    print_banner();

    // CLI configuration
    printf("=== Configure Simulation ===\n");
    int buffer_size = get_int("Buffer size", 2, MAX_BUFFER);
    int num_producers = get_int("Number of producers", 1, 10);
    int num_consumers = get_int("Number of consumers", 1, 10);
    num_items = get_int("Items per producer", 1, 50);
    while (getchar() != '\n')
        ; // flush stdin for control thread

    printf("\n=== Starting Simulation ===\n\n");

    // init logger and monitor
    logger_init("log.txt");
    monitor_init(&monitor, buffer_size, num_producers, num_consumers);

    // spawn initial producers
    for (int i = 1; i <= num_producers; i++)
        add_producer(i);

    // spawn initial consumers
    for (int i = 1; i <= num_consumers; i++)
        add_consumer(i);

    // start dynamic control thread
    int starting_id = num_producers > num_consumers ? num_producers : num_consumers;
    pthread_t ctrl;
    pthread_create(&ctrl, NULL, control_thread, &starting_id);

    // wait for all producers
    for (int i = 0; i < prod_count; i++)
        pthread_join(prod_threads[i], NULL);

    // wait for all consumers
    for (int i = 0; i < cons_count; i++)
        pthread_join(cons_threads[i], NULL);

    // print final stats
    monitor_print_stats(&monitor);

    // cleanup
    monitor_destroy(&monitor);
    logger_close();

    printf("\n✅ Simulation complete. Log saved to log.txt\n");
    return 0;
}