#include "clip.h"

#include <stdio.h>

int main(void) {
    unsigned long cases = 0;
    /* Use wider loop counters so advancing past INT8_MAX is well defined. */
    for (int limit = INT8_MIN; limit <= INT8_MAX; ++limit) {
        for (int value = INT8_MIN; value <= INT8_MAX; ++value) {
            int expected = 0;
            if (limit > 0 && value > 0) {
                expected = value < limit ? value : limit;
            }
            const int actual = clip((int8_t)value, (int8_t)limit);
            if (actual != expected) {
                fprintf(stderr, "clip(%d, %d) returned %d, expected %d\n",
                        value, limit, actual, expected);
                return 1;
            }
            ++cases;
        }
    }
    printf("Verified %lu input pairs.\n", cases);
    return 0;
}
