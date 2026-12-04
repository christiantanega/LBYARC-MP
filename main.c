#include "dot.h"

#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUNS 20
#define MIDDLE_SIZE ((size_t)1 << 24)

static int check_kernels(void)
{
    const double a[] = {2.0, -3.0, 0.5};
    const double b[] = {4.0, 2.0, -8.0};
    const size_t lengths[] = {0, 1, 3};
    const double expected[] = {0.0, 8.0, -2.0};
    int passed = 1;

    puts("Known-answer checks:");
    for (size_t i = 0; i < sizeof lengths / sizeof lengths[0]; ++i) {
        size_t n = lengths[i];
        double c = 99.0, assembly = 99.0;
        dot_c(n, n ? a : NULL, n ? b : NULL, &c);
        dot_asm(n, n ? a : NULL, n ? b : NULL, &assembly);
        int c_ok = c == expected[i];
        int asm_ok = c_ok && assembly == c;

        printf("  n=%zu, expected sdot=%g\n", n, expected[i]);
        printf("    C      sdot=%g [%s]\n", c, c_ok ? "PASS" : "FAIL");
        printf("    x86-64 sdot=%g [%s vs C]\n", assembly, asm_ok ? "PASS" : "FAIL");
        passed &= c_ok && asm_ok;
    }
    return passed;
}

static int benchmark(size_t n, int allow_fallback, LONGLONG frequency)
{
    const size_t requested = n;
    double *a = NULL, *b = NULL;
    for (;;) {
        size_t bytes = n * sizeof *a;
        if (allow_fallback) {
            MEMORYSTATUSEX memory = {0};
            memory.dwLength = sizeof memory;
            if (!GlobalMemoryStatusEx(&memory)) {
                fputs("Could not query available physical memory.\n", stderr);
                return 0;
            }
            // shortcut: RAM changes after this snapshot; leave headroom rather than force allocation.
            const ULONGLONG reserve = 128ULL << 20;
            if (2 * bytes + reserve > memory.ullAvailPhys) {
                n /= 2;
                if (n > MIDDLE_SIZE)
                    continue;
                break;
            }
        }
        a = malloc(bytes);
        b = malloc(bytes);
        if (a && b)
            break;
        free(a);
        free(b);
        a = b = NULL;
        if (!allow_fallback || (n /= 2) <= MIDDLE_SIZE)
            break;
    }
    if (!a || !b) {
        fprintf(stderr, "Not enough available memory for n=%zu%s.\n",
                requested, allow_fallback ? " or a fallback larger than 2^24" : "");
        return 0;
    }
    if (n != requested)
        printf("\nMemory fallback: requested n=%zu, using n=%zu.\n", requested, n);

    // Each product is a multiple of 2^-16, so sums through n=2^30 are exact.
    uint32_t state = 1;
    for (size_t i = 0; i < n; ++i) {
        state = state * 1664525u + 1013904223u;
        a[i] = (state >> 24) / 256.0;
        state = state * 1664525u + 1013904223u;
        b[i] = (state >> 24) / 256.0;
    }

    void (*const kernels[])(size_t, const double *, const double *, double *) = {
        dot_c, dot_asm
    };
    double sdot[2];
    LONGLONG ticks[2] = {0, 0};
    int passed = 1;
    for (int run = 0; run < RUNS; ++run) {
        sdot[0] = sdot[1] = NAN;
        for (int order = 0; order < 2; ++order) {
            int k = (run + order) % 2;
            LARGE_INTEGER start, stop;
            QueryPerformanceCounter(&start);
            kernels[k](n, a, b, &sdot[k]);
            QueryPerformanceCounter(&stop);
            ticks[k] += stop.QuadPart - start.QuadPart;
        }
        if (sdot[0] != sdot[1]) {
            fprintf(stderr, "n=%zu, run %d: C=%.17g, x86-64=%.17g\n",
                    n, run + 1, sdot[0], sdot[1]);
            passed = 0;
        }
    }
    const double ms_per_tick = 1000.0 / (double)frequency;
    printf("\nn=%zu (%.0f MiB for both vectors)\n", n, (double)(2 * n * sizeof *a) / (1 << 20));
    printf("  C      sdot=%.17g  average=%.3f ms\n", sdot[0], (double)ticks[0] * ms_per_tick / RUNS);
    printf("  x86-64 sdot=%.17g  average=%.3f ms\n", sdot[1], (double)ticks[1] * ms_per_tick / RUNS);
    printf("  x86-64 kernel %s C on %d runs.\n", passed ? "matched" : "did not always match", RUNS);
    free(a);
    free(b);
    return passed;
}

int main(int argc, char *argv[])
{
    if (argc > 2 || (argc == 2 && strcmp(argv[1], "--check") != 0)) {
        fputs("Usage: DotProduct.exe [--check]\n", stderr);
        return EXIT_FAILURE;
    }
    if (!check_kernels())
        return EXIT_FAILURE;
    if (argc == 2)
        return EXIT_SUCCESS;

    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency)) {
        fputs("High-resolution timer is unavailable.\n", stderr);
        return EXIT_FAILURE;
    }

#ifdef _DEBUG
    const char *mode = "Debug";
#else
    const char *mode = "Release";
#endif
    printf("\n%s x64 benchmark (%d timed calls per kernel and size)\n", mode, RUNS);
    int passed = benchmark((size_t)1 << 20, 0, frequency.QuadPart);
    passed &= benchmark(MIDDLE_SIZE, 0, frequency.QuadPart);
    passed &= benchmark((size_t)1 << 30, 1, frequency.QuadPart);
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
