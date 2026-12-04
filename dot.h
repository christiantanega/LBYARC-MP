#ifndef DOT_H
#define DOT_H

#include <stddef.h>

void dot_c(size_t n, const double *a, const double *b, double *sdot);
void dot_asm(size_t n, const double *a, const double *b, double *sdot);

#endif
