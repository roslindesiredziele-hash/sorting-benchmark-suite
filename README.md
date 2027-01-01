# Sorting Benchmark Suite

[![CI](https://github.com/roslindesiredziele-hash/sorting-benchmark-suite/actions/workflows/ci.yml/badge.svg)](https://github.com/roslindesiredziele-hash/sorting-benchmark-suite/actions/workflows/ci.yml)

A C++17 benchmark comparing six classical sorting algorithms with the standard-library sort. The implementation uses std::vector so benchmark results are not affected by a second, project-specific container implementation.

## Algorithms and inputs

- Bubble Sort, Insertion Sort, Merge Sort, Quick Sort, Heap Sort and Shell Sort
- std::sort as a standard-library baseline
- Random, sorted, reversed, nearly sorted and duplicate-heavy distributions
- Input sizes from 1,000 to 1,000,000 elements

## Measurement design

- A fixed mt19937 seed (20261220) makes input generation repeatable.
- Each algorithm receives the same values for a given input configuration.
- One untimed warm-up is performed per algorithm/configuration.
- Samples are interleaved: the first algorithm rotates on each repetition to reduce systematic order bias.
- Every output is compared with a separately sorted reference outside the timed interval.
- Results report median, Q1, Q3 and IQR. Bubble and Insertion Sort are skipped above 10,000 elements because their quadratic cost dominates the experiment.

The CSV includes operating system, compiler/version, build type and available hardware thread count, alongside the seed, input configuration and timing statistics. Hardware thread count is not a substitute for a full CPU model; record the machine model separately when publishing a machine-specific report.

## Build and test

Requirements: CMake 3.16+ and a C++17 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

Run from the repository root:

```bash
./build/benchmark
```

The benchmark writes long-format results to data/data.csv. The full performance run is intentionally not part of CI; CI builds the benchmark and runs correctness tests only.

## Tests

Catch2 tests compare each implementation against std::sort and cover empty, singleton, sorted, reversed, duplicate-heavy and mixed-value inputs. Quick Sort also has large sorted/reversed cases to exercise adversarial input behaviour.

## Project structure

```text
src/
  main.cpp       benchmark driver and environment metadata
  sorts.h        sorting API over std::vector<int>
  sorts.cpp      sorting implementations
tests/
  AlgorithmsSortingBenchmark_TDD.cpp
external/
  catch.hpp
report/
  graph.py
data/
  data.csv
```

## Scope

This repository is an algorithm comparison and measurement exercise, not a general-purpose sorting library. Results are hardware/compiler/build dependent; compare runs only when their environments and settings are documented.
