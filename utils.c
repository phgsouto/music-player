/*
 * Some useful functions
 */

#include "utils.h"

void print_message(uint8_t severity, char* message) {
    switch (severity) {
        case 0:
            fprintf(stderr, BRED"[CRITICAL] %s"COLOR_RESET"\n", message);
            break;
        case 1:
            fprintf(stderr, RED"[ERROR] %s"COLOR_RESET"\n", message);
            break;
        case 2:
            fprintf(stderr, YEL"[WARNING] %s"COLOR_RESET"\n", message);
            break;
        case 3:
            fprintf(stdout, CYN"[INFO] %s"COLOR_RESET"\n", message);
            break;
        default:
            printf("%s\n", message);
    }
}

void seconds_to_timestamp(int seconds, char *output) {
    int h, m, s;
    h = (seconds/3600);
    m = (seconds -(3600*h))/60;
    s = (seconds -(3600*h)-(m*60));

    if (h == 0) {
        sprintf(output, "%02d:%02d", m, s);
    } else {
        sprintf(output, "%02d:%02d:%02d", h, m, s);
    }
}
