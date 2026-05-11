#include "display.h"
#include <stdio.h>
#include <string.h>

// ─── Banner ───────────────────────────────────────────────
void display_banner()
{
    printf(BOLD CYAN);
    printf("╔══════════════════════════════════════════╗\n");
    printf("║   Producer-Consumer Simulation System    ║\n");
    printf("║        OS Project — Spring 2026          ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf(RESET "\n");
}

// ─── Buffer Bar ───────────────────────────────────────────
static void print_bar(int filled, int total, const char *fill_color)
{
    printf("[");
    for (int i = 0; i < total; i++)
    {
        if (i < filled)
            printf("%s█" RESET, fill_color);
        else
            printf(WHITE "░" RESET);
    }
    printf("]");
}

// ─── Buffer Display ───────────────────────────────────────
void display_buffer(Monitor *m)
{
    printf("  " BOLD "Buffer [%d/%d] " RESET, m->count, m->buffer_size);
    print_bar(m->count, m->buffer_size,
              m->count == m->buffer_size ? RED : m->count == 0 ? WHITE
                                                               : GREEN);
    printf("  ");

    printf("[");
    for (int i = 0; i < m->buffer_size; i++)
    {
        if (m->buffer[i].value == POISON)
            printf(RED " 💊" RESET);
        else if (m->buffer[i].value != -1)
        {
            const char *col = m->buffer[i].priority == HIGH ? YELLOW : WHITE;
            printf("%s %s%d" RESET,
                   col,
                   m->buffer[i].priority == HIGH ? "H:" : "L:",
                   m->buffer[i].value);
        }
        else
        {
            printf(WHITE "  _" RESET);
        }
    }
    printf(" ]\n");
}

// ─── Stats Panel ──────────────────────────────────────────
void display_stats(Monitor *m)
{
    int produced = m->total_produced;
    int consumed = m->total_consumed;
    int max = m->num_producers * 50; // rough max
    if (max == 0)
        max = 1;

    printf(BOLD "\n  ┌─────────────────────────────┐\n");
    printf("  │       LIVE STATISTICS        │\n");
    printf("  ├─────────────────────────────┤\n");
    printf("  │ " RESET);
    printf(GREEN "Produced: %3d " RESET, produced);
    print_bar(produced % (m->buffer_size + 1), m->buffer_size, GREEN);
    printf(BOLD "  │\n");

    printf("  │ " RESET);
    printf(CYAN "Consumed: %3d " RESET, consumed);
    print_bar(consumed % (m->buffer_size + 1), m->buffer_size, CYAN);
    printf(BOLD "  │\n");
    printf("  └─────────────────────────────┘\n" RESET);
}

// ─── Producer Action ──────────────────────────────────────
void display_producer_action(int id, int value, int priority, int slot)
{
    printf(BOLD "%s[Producer %d]" RESET " PUT  ",
           PROD_COLOR(id), id);
    if (priority == HIGH)
        printf(YELLOW BOLD "item %3d [HIGH]" RESET, value);
    else
        printf(WHITE "item %3d [LOW] " RESET, value);
    printf(" → slot %d\n", slot);
}

// ─── Consumer Action ──────────────────────────────────────
void display_consumer_action(int id, int value, int priority, int slot)
{
    printf(BOLD "%s[Consumer %d]" RESET " GOT  ",
           CONS_COLOR(id), id);
    if (priority == HIGH)
        printf(YELLOW BOLD "item %3d [HIGH]" RESET, value);
    else
        printf(WHITE "item %3d [LOW] " RESET, value);
    printf(" ← slot %d\n", slot);
}

// ─── Poison Pill ──────────────────────────────────────────
void display_poison(int id, const char *role)
{
    printf(BOLD RED "[%s %d] 💊 POISON PILL\n" RESET, role, id);
}

// ─── Dynamic Thread ───────────────────────────────────────
void display_dynamic(const char *role, int id)
{
    printf(BOLD MAGENTA "\n>>> [DYNAMIC] Added %s %d <<<\n\n" RESET,
           role, id);
}

// ─── Shutdown ─────────────────────────────────────────────
void display_shutdown(int id)
{
    printf(BOLD RED "[Consumer %d] 💊 Shutting down gracefully.\n" RESET, id);
}