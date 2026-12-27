/*
 * Some useful functions
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "ANSI-color-codes.h"

#ifndef utils_h
#define utils_h

/*
 * A simple logging function.
 * Severities are:
 * 0 = critical
 * 1 = error
 * 2 = warning
 * 3 = information
 * 4+ = normal message, no color, no prefix
 */
void print_message(uint8_t severity, char* message);

void seconds_to_timestamp(int seconds, char* output);

#endif // utils_h
