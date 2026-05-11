#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>

void logger_init(const char *filename);
void logger_log(const char *msg);
void logger_close();

#endif