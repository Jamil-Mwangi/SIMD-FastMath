#include <immintrin.h>
#include <vector>
#include <stdexcept>

namespace fastmath {

// Process vector addition using AVX2 (8 floats at once)
inline void add_vectors(const float* a, const float* b, float* out, int n) {
    int i = 0;
    // Main loop: process 8 floats per iteration
    for (; i <= n - 8; i += 8) {
        __m256 va = _mm256_loadu_ps(&a[i]); // Load 8 floats
        __m256 vb = _mm256_loadu_ps(&b[i]);
        __m256 vres = _mm256_add_ps(va, vb); // Add them in one cycle
        _mm256_storeu_ps(&out[i], vres);    // Store result
    }
    // Tail loop: process remaining elements normally
    for (; i < n; ++i) {
        out[i] = a[i] + b[i];
    }
}

// SIMD Dot Product
inline float dot_product(const float* a, const float* b, int n) {
    __m256 vsum = _mm256_setzero_ps();
    int i = 0;
    for (; i <= n - 8; i += 8) {
        __m256 va = _mm256_loadu_ps(&a[i]);
        __m256 vb = _mm256_loadu_ps(&b[i]);
        vsum = _mm256_fmadd_ps(va, vb, vsum); // Fused Multiply-Add
    }
    
    // Horizontal add of the 8 floats in vsum
    float temp[8];
    _mm256_storeu_ps(temp, vsum);
    float total = 0;
    for (int j = 0; j < 8; ++j) total += temp[j];
    
    // Tail loop
    for (; i < n; ++i) total += a[i] * b[i];
    
    return total;
}

} // namespace fastmath