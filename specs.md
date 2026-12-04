# Dot Product Kernel: C and x86-64 Assembly

## Task

Write the kernel in:

1. C
2. x86-64 assembly language

The kernel performs a **dot product** between vector `A` and vector `B` and places the result in `sdot`.

> **Required:** Use functional **scalar SIMD registers**.
> **Required:** Use functional **scalar SIMD floating-point instructions**.

## Specification

| Item | Description |
|------|-------------|
| **Input** | `n` (integer): length of the vector |
| | `A`, `B`: double-precision float vectors |
| | `sdot`: double-precision float scalar |
| **Process** | Dot product of `A` and `B` |
| **Output** | Store the result in memory location `sdot`. Display the result for **all** kernel versions (C and x86-64). |

## Notes

1. Write a **C main program** that calls the kernels of the C version and the x86-64 assembly version.
2. **Time the kernel portion only**, in both **debug mode** and **release mode**.
3. For each kernel version, time the process for vector size **n = {2^20, 2^24, 2^30}**. If 2^30 is impossible, reduce it to what your machine can support (e.g., 2^28 or 2^29).
4. Run **at least 20 times** for each version to get the average execution time.
5. You may initialize each vector with the same or different random values.
6. Check the correctness of your output. The C version is the "sanity check answer key", so the x86-64 output must be checked against the C version and reported accordingly (e.g., "x86-64 kernel output is correct").
7. Output in **GitHub** (make sure the instructor can access your GitHub):

### a) GitHub README (x86-64) containing:

- [ ] **i.** Comparative execution time and a short analysis of the performance of the kernels
- [ ] **ii.** Screenshot of the program output with the correctness check (C)
- [ ] **iii.** Screenshot of the program output, including the correctness check (x86-64)
- [ ] **iv.** Short videos (5-10 mins) showing your source code, compilation, and execution of the C and x86-64 programs

### b) Visual Studio project folder

Complete files (source code: C, x86-64, and all other required files) so others can load and execute your program.

## Rubric

| Criteria | Points |
|----------|:------:|
| C main program with initialization and correct call/passing of parameters to C and x86-64 | 10 |
| Correct output (C version) | 10 |
| Correct output (x86-64) | 40 |
| Comparative result | 20 |
| Analysis of result | 10 |
| Video | 10 |
| **Total** | **100** |

**Deductions:** Not following instructions: **-10 per instruction**.

> **Warning:** No usage of functional scalar SIMD registers and scalar SIMD instructions → **grade = 0**