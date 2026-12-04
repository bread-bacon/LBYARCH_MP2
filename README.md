# LBYARCH_MP2
Gabrielle Enerio
Maria Sofia Crisologo
LBYARCH_S30B

Write the kernel in (1) C program and (2) an x86-64 assembly language.  The kernel is to perform a dot product between vector A and vector B and place the result in sdot.

*Required to use functional scalar SIMD registers

*Required to use functional scalar SIMD floating-point instructions

Input: Scalar variable n (integer) contains the length of the vector;  Vectors A and B are both single-precision float. Scalar sdot is a single-precision float.

Output: store the result in memory location sdot.  Display the result for all versions of the kernel (i.e., C and  x86-64).

## Comparative execution time and short analysis of the performance of the kernels

### Debug mode

| n | C (ms) | x86-64 ASM (ms) | ASM speedup (C ÷ ASM) | sdot (C = ASM) | Correct |
|---|-------:|----------------:|----------------------:|---------------:|:-------:|
| 2^20 = 1,048,576 | 3.1025 | 1.2343 | 2.51x | -388.848297 | PASS |
| 2^24 = 16,777,216 | 51.2239 | 13.0797 | 3.92x | -76.794014 | PASS |
| 2^30 = 1,073,741,824 | 3274.6852 | 1019.2904 | 3.21x | 732.278748 | PASS |

### Release mode

| n | C (ms) | x86-64 ASM (ms) | ASM speedup (C ÷ ASM) | sdot (C = ASM) | Correct |
|---|-------:|----------------:|----------------------:|---------------:|:-------:|
| 2^20 = 1,048,576 | 0.9143 | 1.4226 | 0.64x | -388.848297 | PASS |
| 2^24 = 16,777,216 | 17.8870 | 20.6060 | 0.87x | -76.794014 | PASS |
| 2^30 = 1,073,741,824 | 1217.9937 | 1015.0199 | 1.20x | 732.278748 | PASS |

**Correctness.** The assembly kernel produced exactly the same result as the C kernel at every size in both builds, so the x86-64 version is correct against the C answer key.

**Debug mode.** The assembly kernel is about 2.5x to 3.9x faster than C. Debug builds compile with no optimization, so the C loop keeps `sum` and `i` in memory and reloads and stores them on every iteration. The assembly keeps the running sum in `xmm0` and the index in `rax` the whole time, so it avoids that overhead.

**Release mode.** The gap mostly disappears. With optimization on, the compiler also keeps everything in registers, and the C kernel does the same scalar work as the assembly (`mulss` and `addss` into one accumulator). 

C is faster at 2^20 and 2^24, and the assembly is about 20% faster at 2^30. These small differences could come from loop structure (the assembly has an extra jump per iteration) and from cache and run-to-run variation. Since both kernels are one dependent chain of scalar adds, speed is limited by add latency and memory access, not by the number of instructions, so hand-written scalar assembly has little room to beat optimized C.

**Debug vs. Release.** The C kernel is around 2.7x to 3.4x faster from compiler optimization. The assembly is the same code in both builds, so its differences (for example 13.1 ms vs. 20.6 ms at 2^24) probably come from the environment, such as heap memory alignment and cache effects, and not from the kernel itself.

**Scaling.** Time grows roughly linearly with n, as expected for an O(n) loop. It rises slightly faster at 2^30, where the 8 GB of data no longer fits in cache and memory speed matters more.

**Takeaway.** Hand-written scalar assembly gives a large advantage over unoptimized C, but an optimized compiler matches it for a simple loop.

## Screenshots
![alt text](<Screenshot 2026-12-04 220303.png>)
![alt text](<Screenshot 2026-12-04 220334.png>)

## Short video showing your source code, compilation, and execution of the C and x86-64 program

Demo Video Link: 
https://youtu.be/zyRRk9CHjGk