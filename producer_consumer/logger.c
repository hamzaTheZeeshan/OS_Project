#include "logger.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

static FILE *log_file = NULL;

void logger_init(const char *filename)
{
    log_file = fopen(filename, "w");
    if (!log_file)
        fprintf(stderr, "Warning: could not open log file.\n");
}

void logger_log(const char *msg)
{
    if (!log_file)
        return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(log_file, "[%02d:%02d:%02d] %s\n",
            t->tm_hour, t->tm_min, t->tm_sec, msg);
    fflush(log_file);
}

void logger_close()
{
    if (log_file)
    {
        fclose(log_file);
        log_file = NULL;
    }
}