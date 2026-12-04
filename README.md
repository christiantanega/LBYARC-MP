# Dot Product: C and x86-64 Assembly

This Windows x64 project computes `sdot = Σ A[i] * B[i]` for two `double` vectors. Both kernels write to the `sdot` address passed by the C driver.

- [`dot.c`](dot.c) implements the reference in C.
- [`dot.asm`](dot.asm) implements the Windows x64 calling convention in MASM. It loads each element with `movsd`, multiplies with `mulsd`, accumulates with `addsd` in `xmm0`, and stores the result with `movsd`.
- [`main.c`](main.c) runs the correctness checks and benchmarks both kernels.

## Build and run

Install **Visual Studio 2022** (or its Build Tools) with **Desktop development with C++**, the **MSVC v143** toolset, and a Windows 10 or 11 SDK. Open [`DotProduct.sln`](DotProduct.sln), select **x64**, and use **Ctrl+F5** to run without the debugger in each configuration.

Or, from a Visual Studio Developer Command Prompt in this folder:

```bat
msbuild DotProduct.sln /p:Configuration=Debug /p:Platform=x64
x64\Debug\DotProduct.exe
msbuild DotProduct.sln /p:Configuration=Release /p:Platform=x64
x64\Release\DotProduct.exe
```

Pass `--check` to either executable to run only the quick known-answer tests. A failed correctness check returns a nonzero exit code.

## Correctness and timing

The driver first checks the C result against hand-calculated answers for lengths 0, 1, and 3, then compares the assembly result with C. The benchmark uses the same two seeded pseudorandom vectors for both kernels and compares their results after every pair of calls. Each input is a multiple of `2^-8`; products and sums are exactly representable for these vectors, so the checks use exact equality.

`QueryPerformanceCounter` brackets each kernel call. Allocation, input initialization, result checks, and printing are outside the timed interval. The order alternates each repetition so neither kernel always runs first.

### Measured results

Intel Core i5-12450H, Windows x64, MSVC 19.44 / MASM. Values are mean milliseconds per kernel call across **20 runs** per configuration and vector length.

| Elements per vector | Memory for both | Debug C (ms) | Debug x86-64 (ms) | Release C (ms) | Release x86-64 (ms) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 2²⁰ (1,048,576) | 16 MiB | 2.529 | 1.080 | 0.795 | 0.772 |
| 2²⁴ (16,777,216) | 256 MiB | 35.737 | 14.762 | 13.857 | 14.319 |
| 2²⁶ (67,108,864) | 1 GiB | 144.868 | 58.424 | 57.575 | 57.430 |

The requested 2³⁰ case needs **16 GiB** just for the two vectors. The benchmark halves that size until the vectors fit in currently available physical RAM with 128 MiB to spare, or reports an error if it cannot find a size larger than 2²⁴. Both measurements used 2²⁶; the fallback can differ on another run or machine.

Assembly ran about **2.3–2.5× as fast** as unoptimized C in Debug. Release disassembly showed that MSVC unrolled the C loop by a factor of four and used the same scalar double-precision arithmetic instructions as the assembly. The Release means were within **3.4%** of each other, with no consistent winner. The larger arrays also require streaming hundreds of MiB per call, so memory traffic can limit gains from reducing loop instructions.

### Output screenshots

These screenshots show the captured program output, including the C known-answer checks and the x86-64 comparisons against C.

![Debug x64 benchmark output and correctness checks](docs/benchmark-debug.png)

![Release x64 benchmark output and correctness checks](docs/benchmark-release.png)

## Submission video

The 5–10 minute demo has not been recorded. For the recording, show `main.c`, `dot.c`, and `dot.asm`; explain the argument registers and scalar instructions; then build and run both x64 configurations and walk through the correctness checks, memory fallback, and timing table. Add the recording link here before submission and confirm the instructor can access both the GitHub repository and the video.
