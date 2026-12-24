#ifndef CLIP_H
#define CLIP_H

#include <stdint.h>

/* Clamp x to [0, ceiling]. A negative ceiling disables the output. */
int8_t clip(int8_t x, int8_t ceiling);

#endif
