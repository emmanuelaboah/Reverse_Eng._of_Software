#include "clip.h"

int8_t clip(int8_t x, int8_t ceiling) {
    if (x > ceiling) {
        x = ceiling;
    }
    if (x < 0) {
        x = 0;
    }
    return x;
}
