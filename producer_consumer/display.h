#ifndef DISPLAY_H
#define DISPLAY_H

struct Monitor;
#include "monitor.h"

// ─── ANSI Color Codes ─────────────────────────────────────
#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BG_DARK "\033[40m"

// thread colors by ID
#define PROD_COLOR(id) ((id) == 1 ? GREEN : (id) == 2 ? YELLOW \
                                                      : MAGENTA)
#define CONS_COLOR(id) ((id) == 1 ? CYAN : (id) == 2 ? BLUE \
                                                     : WHITE)

// ─── Display Functions ────────────────────────────────────
void display_banner();
void display_buffer(Monitor *m);
void display_stats(Monitor *m);
void display_producer_action(int id, int value, int priority, int slot);
void display_consumer_action(int id, int value, int priority, int slot);
void display_poison(int id, const char *role);
void display_dynamic(const char *role, int id);
void display_shutdown(int id);

#endif