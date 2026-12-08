# Vecto-Core

A vector database written from scratch in C++17.

Built incrementally from a tested brute-force baseline before adding SIMD optimizations, graph-based indexing, and disk persistence.

## Current Status (v0.1.0 — Phase 1)

- **In-memory storage:** Fixed-dimension vector storage with runtime dimension validation.
- **Distance metric:** Scalar squared L2 (Euclidean) distance.
- **Exact k-NN search:** Brute-force search using a bounded max-heap to track the top-k closest vectors in $O(N \log k)$ time.
- **Testing:** Automated unit tests via Google Test (fetched with CMake `FetchContent`).

## Project Structure

```text
vecto-core/
├── CMakeLists.txt
├── include/vecto_core/
│   └── database.hpp
├── src/
│   ├── database.cpp
│   └── main.cpp
└── tests/
    └── test_database.cpp
```

## Build & Run Tests

**Requirements:** CMake 3.14+ and a C++17 compiler (MSVC, GCC, or Clang).

```bash
# Configure and fetch Google Test
cmake -S . -B build

# Build library, executable, and tests
cmake --build build

# Run tests (Linux / macOS / MinGW)
ctest --test-dir build --output-on-failure

# Run tests (Windows / MSVC)
ctest --test-dir build -C Debug --output-on-failure
```

## Basic Usage

```cpp
#include "vecto_core/database.hpp"
#include <iostream>

int main() {
    vecto_core::Database db(3);

    db.insert(101, {1.0f, 2.0f, 3.0f});
    db.insert(102, {5.0f, 5.0f, 5.0f});
    db.insert(103, {1.1f, 2.0f, 2.9f});

    auto results = db.search({1.05f, 2.0f, 3.0f}, 2);

    for (const auto& res : results) {
        std::cout << "ID: " << res.id << " | Distance^2: " << res.distance << "\n";
    }

    return 0;
}
```

## Roadmap

- [x] **Phase 1:** Core storage, scalar L2 distance, brute-force k-NN search, unit tests.
- [ ] **Phase 2:** Benchmarking (Google Benchmark), contiguous memory layout, AVX2 SIMD distance math.
- [ ] **Phase 3:** Approximate Nearest Neighbor (HNSW) indexing.
- [ ] **Phase 4:** Disk persistence (`mmap`) and concurrency.
- [ ] **Phase 5:** Python bindings via `pybind11`.

## License

MIT