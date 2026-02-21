# Matrix-Multiplication-Cache-Benchmark
Exploring how CPU cache affects performance using matrix multiplication experiments.

## Overview

This mini-project benchmarks different matrix multiplication implementations to analyze how cache locality, loop ordering, and blocking affect performance. The performance differences between these implementations are not related to their time complexity. All four versions of the matrix multiplication algorithm have a time complexity of `O(n^3)`. Google Benchmark is used to measure performance across all implementations. We compare runtime and operations per second (ops/s).

## Background

At this point, it is well known that an `O(n^3)` matrix multiplication algorithm is relatively easy to implement. This project is based on that standard algorithm. When we talk about cache locality, we are referring to techniques that optimize memory access in order to minimize cache misses and avoid frequent accesses to RAM. A crucial detail is that modern processors, when accessing a location in RAM, usually load about 64 contiguous bytes (a cache line) into the cache. This means that accessing adjacent elements afterward becomes much faster. In this project, we test multiple loop orderings and techniques to determine which one allows us to iterate more frequently over elements that are adjacent in memory.

## Variants

- ### Loop ordering `IJK`
  This arrangement is the usual way matrix multiplication is implemented, but it has a significant disadvantage. It results in poor cache locality for the second matrix. In the innermost loop (`K`), we access elements using `B[k*n + j]`, which causes the program to jump through memory in steps of `n`. This non-contiguous access pattern reduces spatial locality and increases cache misses.

  ```cpp
  for (int i = 0; i < n; i++) {
  	for (int j = 0; j < n; j++) {
  		for (int k = 0; k < n; k++) {
  			C[i * n + j] += A[i * n + k] * B[k * n + j];
  		}
  	}
  }
  ```
  
- ### Loop ordering `IKJ`
  In the IKJ arrangement, cache locality improves because the innermost loop iterates over `j`. This means `B[k*n + j]` and `C[i*n + j]` are accessed contiguously in memory, which increases spatial locality and reduces cache misses. As a result, performance typically improves compared to IJK.

  ```cpp
  for (int i = 0; i < n; i++) {
  	for (int k = 0; k < n; k++) {
  		for (int j = 0; j < n; j++) {
  			C[i * n + j] += A[i * n + k] * B[k * n + j];
  		}
  	}
  }
  ```
  
- ### Loop ordering `KIJ`
  In the KIJ arrangement, the innermost loop also iterates over `j`, allowing contiguous access to `B` and `C`. However, access to `A[i*n + k]` becomes less cache-friendly as `i` changes across rows. Even so, overall locality is still better than in the IJK ordering.

  ```cpp
  for (int k = 0; k < n; k++) {
  	for (int i = 0; i < n; i++) {
  		for (int j = 0; j < n; j++) {
  			C[i * n + j] += A[i * n + k] * B[k * n + j];
  		}
  	}
  }
  ```
  
- ### Loop ordering `IKJ` and blocking
  The blocked version of IKJ keeps the same good memory access pattern for `B` and `C`, but it works on smaller chunks of the matrices instead of full rows. By splitting the matrices into smaller blocks, the data stays in cache longer and gets reused more before being replaced. This improves runtime for large `n`.

  ```cpp
  for (int ii = 0; ii < n; ii += BLOCK) {
  	int mnI = min(n, ii + BLOCK);
  	for (int kk = 0; kk < n; kk += BLOCK) {
  		int mnK = min(n, kk + BLOCK);
  		for (int jj = 0; jj < n; jj += BLOCK) {
  			int mnJ = min(n, jj + BLOCK);
  			for (int i = ii; i < mnI; i++) {
  				for (int k = kk; k < mnK; k++) {
  					int64_t Aik = A[i * n + k]; // so that we dont have to jump more than necessary
  					for (int j = jj; j < mnJ; j++) {
  						C[i * n + j] += Aik * B[k * n + j];
  					}
  				}
  			}
  		}
  	}
  }
  ```
  
## Benchmark Setup

| Component                     | Details                                      |
|-------------------------------|----------------------------------------------|
| **CPU**                       | 12th Gen Intel(R) Core(TM) i7-1255U          |
| **Architecture**              | x86_64                                       |
| **Build System**              | CMake (minimum version 3.14)                 |
| **C++ Standard**              | C++20                                        |
| **Compiler**                  | MSVC (via Visual Studio / CMake)             |
| **Build Mode**                | Release                                      |
| **Optimization**              | Default Release optimizations (/O2)          |
| **Benchmark Library**         | Google Benchmark v1.8.3                      |
| **Matrix Sizes Tested**       | 64, 128, 256, 512, 1024, 2048                |
| **Block Size (Blocked Version)** | 64                                        |

## Results

The results show a significant performance gap between loop orderings. For small matrices (64..256) all versions perform similarly. However, as `n` increases, the differences become very clear.
At `n = 2048`:

- IJK: ~206M ops/s
- IKJ: ~2.95G ops/s
- KIJ: ~2.49G ops/s
- Blocked IKJ: ~3.01G ops/s

This means that IKJ and Blocked IKJ are roughly 10-15x faster than IJK at large sizes.

```
Run on (12 X 2611 MHz CPU s)
CPU Caches:
  L1 Data 48 KiB (x6)
  L1 Instruction 32 KiB (x6)
  L2 Unified 1280 KiB (x6)
  L3 Unified 12288 KiB (x1)
-----------------------------------------------------------------------------------------
Benchmark                               Time             CPU   Iterations UserCounters...
-----------------------------------------------------------------------------------------
BM_Int_IJK_Square/64                  130 us          119 us         4978 items_per_second=4.39563G/s
BM_Int_IJK_Square/128                1263 us         1283 us          560 items_per_second=3.26791G/s
BM_Int_IJK_Square/256               11106 us        11230 us           64 items_per_second=2.9878G/s
BM_Int_IJK_Square/512              289499 us       296875 us            2 items_per_second=904.204M/s
BM_Int_IJK_Square/1024            3365207 us      3328125 us            1 items_per_second=645.253M/s
BM_Int_IJK_Square/2048           84142912 us     83171875 us            1 items_per_second=206.559M/s
BM_Int_IJK_Square_BigO               9.69 N^3        9.58 N^3
BM_Int_IJK_Square_RMS                  20 %            20 %
BM_Int_IKJ_Square/64                  158 us          157 us         4073 items_per_second=3.33335G/s
BM_Int_IKJ_Square/128                1131 us         1116 us          560 items_per_second=3.7581G/s
BM_Int_IKJ_Square/256                8777 us         8542 us           75 items_per_second=3.92832G/s
BM_Int_IKJ_Square/512               67920 us        68182 us           11 items_per_second=3.93705G/s
BM_Int_IKJ_Square/1024             595512 us       562500 us            1 items_per_second=3.81775G/s
BM_Int_IKJ_Square/2048            5889930 us      5828125 us            1 items_per_second=2.94775G/s
BM_Int_IKJ_Square_BigO               0.68 N^3        0.68 N^3
BM_Int_IKJ_Square_RMS                   5 %             6 %
BM_Int_KIJ_Square/64                  157 us          157 us         4480 items_per_second=3.34053G/s
BM_Int_KIJ_Square/128                1164 us         1172 us          640 items_per_second=3.57914G/s
BM_Int_KIJ_Square/256                9016 us         8958 us           75 items_per_second=3.74561G/s
BM_Int_KIJ_Square/512               79086 us        78125 us            9 items_per_second=3.43597G/s
BM_Int_KIJ_Square/1024             681400 us       671875 us            1 items_per_second=3.19625G/s
BM_Int_KIJ_Square/2048            6948941 us      6906250 us            1 items_per_second=2.48758G/s
BM_Int_KIJ_Square_BigO               0.81 N^3        0.80 N^3
BM_Int_KIJ_Square_RMS                   6 %             6 %
BM_Int_IKJ_Square_Blocked/64          175 us          176 us         4073 items_per_second=2.97103G/s
BM_Int_IKJ_Square_Blocked/128        1394 us         1412 us          498 items_per_second=2.97069G/s
BM_Int_IKJ_Square_Blocked/256       11287 us        11230 us           64 items_per_second=2.9878G/s
BM_Int_IKJ_Square_Blocked/512       92066 us        93750 us            7 items_per_second=2.86331G/s
BM_Int_IKJ_Square_Blocked/1024     692702 us       671875 us            1 items_per_second=3.19625G/s
BM_Int_IKJ_Square_Blocked/2048    5719781 us      5703125 us            1 items_per_second=3.01236G/s
BM_Int_IKJ_Square_Blocked_BigO       0.67 N^3        0.66 N^3
BM_Int_IKJ_Square_Blocked_RMS           1 %             2 %
```
