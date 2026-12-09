#include <benchmark/benchmark.h>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

#include "vecto_core/database.hpp"

namespace {

std::vector<float> generate_random_vector(std::size_t dim, std::mt19937& rng) {
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
    std::vector<float> vec(dim);
    for (float& val : vec) {
        val = dist(rng);
    }
    return vec;
}

void BM_L2DistanceSquared_768D(benchmark::State& state) {
    constexpr std::size_t kDim = 768;
    std::mt19937 rng(42);

    const auto a = generate_random_vector(kDim, rng);
    const auto b = generate_random_vector(kDim, rng);

    for (auto _ : state) {
        float dist = vecto_core::Database::l2_distance_squared(a, b);
        benchmark::DoNotOptimize(dist);
    }

    state.SetBytesProcessed(
        static_cast<std::int64_t>(state.iterations()) *
        static_cast<std::int64_t>(kDim * 2 * sizeof(float))
    );
}

void BM_Search_10k_128D(benchmark::State& state) {
    constexpr std::size_t kNumVectors = 10000;
    constexpr std::size_t kDim = 128;
    constexpr std::size_t kTopK = 10;

    std::mt19937 rng(42);
    vecto_core::Database db(kDim);

    for (int i = 0; i < static_cast<int>(kNumVectors); ++i) {
        db.insert(i, generate_random_vector(kDim, rng));
    }

    const auto query = generate_random_vector(kDim, rng);

    for (auto _ : state) {
        auto results = db.search(query, kTopK);
        benchmark::DoNotOptimize(results);
    }

    state.SetItemsProcessed(
        static_cast<std::int64_t>(state.iterations()) *
        static_cast<std::int64_t>(kNumVectors)
    );
}

}

BENCHMARK(BM_L2DistanceSquared_768D)->Unit(benchmark::kNanosecond);
BENCHMARK(BM_Search_10k_128D)->Unit(benchmark::kMillisecond);