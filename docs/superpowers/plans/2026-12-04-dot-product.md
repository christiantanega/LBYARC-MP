# Dot Product Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build, benchmark, and verify the C and x86-64 dot-product kernels.

**Architecture:** A Windows x64 C executable calls separately compiled C and MASM functions through the same interface. The executable checks a hand-calculated result before using C as the benchmark reference.

**Tech Stack:** Visual Studio 2022, MSVC, MASM, Windows performance counters.

**Spec:** [specs.md](../../../specs.md)

## Global Constraints

- Use functional scalar SIMD registers and scalar floating-point instructions in assembly.
- Store both kernels' results through the `sdot` pointer and display both.
- Time only the kernel calls, at least 20 times per size and version in Debug and Release.
- Try `2^20`, `2^24`, and `2^30`, reducing the largest size when RAM is insufficient.

## Review Focus

- Empty vectors cannot be dereferenced; a single element and an odd-length mixed-sign case must work.
- An unwritten output must not pass; initialize test outputs to a non-answer.
- The largest size must not cause deliberate paging; check available RAM before allocating and recover from an allocation failure.
- Optimized builds must still execute both kernels; compile them separately and verify release disassembly.

### Task 1: Implement and check the kernels

- [x] Define `void dot_c(size_t n, const double *a, const double *b, double *sdot)` and the identical `dot_asm` interface in `dot.h`.
- [x] Write the checks in `main.c` first: with `A = {2, -3, 0.5}` and `B = {4, 2, -8}`, expect `0`, `8`, and `-2` for lengths `0`, `1`, and `3`. The empty case passes null vector pointers. Confirm that a non-writing stub fails.
- [x] Implement `dot_c` in `dot.c` and `dot_asm` in `dot.asm`, then verify the checks pass.

### Task 2: Benchmark and document

- [x] Add `DotProduct.sln` and `DotProduct.vcxproj` for Debug and Release x64 with MASM enabled.
- [x] Add the paired, alternating 20-run benchmark to `main.c`; compare each assembly result against the C result and report per-kernel averages.
- [x] Run both configurations without a debugger. Verify reported sizes, iteration counts, correctness and scalar release disassembly.
- [x] Document actual measurements, analysis, build instructions and screenshots in `README.md`.
- [ ] Record the demo and publish the project and video with instructor access.
