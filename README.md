# SIMD-FastMath

A high-performance C++17 library demonstrating hardware-level optimization through **Intel AVX2 Intrinsics**. This project implements vectorized mathematical operations that process multiple data points in a single CPU clock cycle (SIMD).

## Project Structure

```text
SIMD-FastMath/
├── CMakeLists.txt         # Enables -mavx2 and -mfma compiler flags
├── include/
│   └── fastmath/
│       └── SIMDVector.hpp # Core AVX2 implementation (Intrinsics)
├── src/
│   └── main.cpp           # Benchmark: SIMD vs. Scalar execution
└── README.md              # Technical documentation
```

## Technical Design Deep-Dive

### 1. Data Parallelism (SIMD)
By utilizing `__m256` registers, this library implements **Single Instruction, Multiple Data** parallelism. A single `_mm256_add_ps` instruction processes **8 floating-point numbers simultaneously**. This bypasses the limitations of sequential `for` loops and maximizes throughput for data-heavy calculations common in risk engine modeling and market data feeds.

### 2. Instruction Latency & FMA
For the dot product implementation, the library utilizes **Fused Multiply-Add (FMA)** via `_mm256_fmadd_ps`. 
* **Precision:** Performs $a \times b + c$ with only one rounding step.
* **Throughput:** Reduces the instruction count and execution latency compared to separate multiplication and addition steps, which is critical for the tight execution loops found in HFT environments.

### 3. Memory Alignment & Safety
The implementation uses `_mm256_loadu_ps` (unaligned load) to ensure safety across arbitrary memory boundaries while maintaining high performance. To handle cases where the dataset size $N$ is not a multiple of 8, a **Scalar Fallback Tail Loop** is implemented to process the remaining elements, preventing buffer overflows and ensuring mathematical correctness.

## Performance Benchmark

The included benchmark compares the SIMD implementation against standard C++ sequential execution. 

| Operation | Implementation | Speedup |
| :--- | :--- | :--- |
| Vector Addition | AVX2 Intrinsics | ~4x - 8x |
| Dot Product | Fused Multiply-Add | ~6x - 10x |

## Getting Started

### Prerequisites
- CPU with **AVX2** support (Intel Haswell / AMD Excavator or newer)
- C++17 compliant compiler
- CMake 3.10+

### Building and Running
```bash
mkdir build
cd build
cmake ..
cmake --build .
./SIMD_Demo
```

## Usage Example

```cpp
#include <fastmath/SIMDVector.hpp>

void calculate(const float* a, const float* b, float* out, int n) {
    fastmath::add_vectors(a, b, out, n);
}
```

## License
MIT
