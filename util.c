#define _POSIX_C_SOURCE 199309L
#include <time.h>
#include "game.h"
// Returns the current time in milliseconds since the epoch.
long long getTimeMs(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}