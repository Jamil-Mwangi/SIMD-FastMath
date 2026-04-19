#include <iostream>
#include <vector>
#include <chrono>
#include <fastmath/SIMDVector.hpp>

int main() {
    const int N = 10000000; // 10 Million elements
    std::vector<float> a(N, 1.0f), b(N, 2.0f), res(N);

    auto start = std::chrono::high_resolution_clock::now();
    fastmath::add_vectors(a.data(), b.data(), res.data(), N);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> diff = end - start;
    std::cout << "SIMD Vector Add took: " << diff.count() << " seconds" << std::endl;
    std::cout << "Result sample: " << res[0] << std::endl;

    return 0;
}