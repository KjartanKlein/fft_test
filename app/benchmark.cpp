#include <benchmark/benchmark.h>
#include <vector>
#include <complex>
#include <random>
#include <cmath>
#include <cstddef>
#include "fft.hpp"

using vecc = std::vector<std::complex<double>>;

static vecc generate_random_data(size_t n) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(-1.0, 1.0);
    vecc data(n);
    for (auto& val : data) {
        val = {dis(gen), dis(gen)};
    }
    return data;
}

static void BM_RecursiveFFT(benchmark::State& state) {
    const size_t n = state.range(0);
    vecc data = generate_random_data(n);
    vecc data_copy = data;

    for (auto _ : state) {
        data_copy = data;
        rec_fft(data_copy);
        benchmark::DoNotOptimize(data_copy.data());
    }
    state.SetComplexityN(n);
}

static void BM_IterativeFFT(benchmark::State& state) {
    const size_t n = state.range(0);
    vecc data = generate_random_data(n);
    vecc data_copy = data;

    for (auto _ : state) {
        data_copy = data;
        const size_t length_n = data_copy.size();
        bit_reversal(data_copy, length_n);
        iter_fft(data_copy, length_n);
        benchmark::DoNotOptimize(data_copy.data());
    }
    state.SetComplexityN(n);
}

BENCHMARK(BM_RecursiveFFT)->RangeMultiplier(2)->Range(16, 1 << 16)->Complexity(benchmark::oNLogN);
BENCHMARK(BM_IterativeFFT)->RangeMultiplier(2)->Range(16, 1 << 16)->Complexity(benchmark::oNLogN);

BENCHMARK_MAIN();
