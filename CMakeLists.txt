cmake_minimum_required(VERSION 3.10)
project(SIMD-FastMath)

set(CMAKE_CXX_STANDARD 17)

# Enable AVX2 and FMA (Fused Multiply-Add) instructions
if(MSVC)
    add_compile_options(/arch:AVX2)
else()
    add_compile_options(-mavx2 -mfma -O3)
endif()

include_directories(include)
add_executable(SIMD_Demo src/main.cpp)