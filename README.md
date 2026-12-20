# Sorting Benchmark Suite

[![C++ CI](https://github.com/roslindesiredziele-hash/sorting-benchmark-suite/actions/workflows/ci.yml/badge.svg)](https://github.com/roslindesiredziele-hash/sorting-benchmark-suite/actions/workflows/ci.yml)

A C++17 benchmark suite comparing classical sorting algorithms using a custom dynamic array (`Vec`). Developed for the Algorithms I course at the University of Łódź.

## Algorithms

- Bubble Sort
- Insertion Sort
- Merge Sort
- Quick Sort (three-way partitioning)
- Heap Sort
- Shell Sort
- `std::sort` as a standard-library baseline

The benchmark tests five input distributions: random, sorted, reversed, nearly sorted, and duplicate-heavy.

## Benchmark methodology

- Input sizes: 1,000; 5,000; 10,000; 20,000; 50,000; 100,000; 250,000; 500,000; and 1,000,000 elements.
- A fixed `std::mt19937` seed (20261220) makes generated inputs reproducible; the seed is recorded in every CSV row.
- All algorithms receive identical input values for a given size and distribution. Each timed repetition sorts a fresh copy.
- One untimed warm-up is performed for each algorithm/configuration before measurement.
- Algorithm order is deterministically rotated between configurations to reduce a systematic first/last execution-order advantage.
- Nine timing repetitions are used for non-quadratic algorithms; Bubble Sort and Insertion Sort use three repetitions and are skipped above 10,000 elements.
- After each timed sort, the output is compared element-by-element with a separately sorted copy of the original input. This verifies both sorted order and exact element preservation; verification is outside the timed interval.
- The CSV records the median, first quartile, third quartile, and interquartile range (IQR), not an arithmetic mean.

The benchmark writes long-format data to `data/data.csv`:

```csv
Seed,InputSize,Distribution,Algorithm,MedianMs,Q1Ms,Q3Ms,IQRMs
```

Benchmark execution is intentionally separate from CI: the largest test cases can take considerably longer than a normal build-and-test job.

## Build and test

Requirements: CMake 3.10+, a C++17 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run the benchmark

Run from the repository root so the relative output path resolves:

```bash
./build/benchmark
```

On Windows, run the generated `benchmark.exe` from the repository root.

## Latest recorded benchmark run

The full optimized benchmark was executed on 2026-12-20. The committed `data/data.csv` contains 255 result rows covering all configured input sizes and five distributions. The run used the fixed seed `20261220`; the five per-distribution PNG graphs were regenerated from this CSV. Execution times are specific to the runner hardware and should not be treated as universal performance figures.

## Generate graphs

Install Python dependencies:

```bash
python -m pip install pandas matplotlib
```

Then run:

```bash
python report/graph.py
```

The graph generator reads the long-format CSV, groups results by input distribution, and plots each algorithm's median execution time with the Q1–Q3 range as error bars. It writes one PNG per distribution under `report/`. Algorithms omitted for larger inputs (the quadratic algorithms) are simply absent from those plots.

To validate the graph generator against another CSV:

```bash
python report/graph.py --input path/to/data.csv --output-dir path/to/graphs
```

## Tests and CI

Catch2 tests compare the custom sorting algorithms with expected sorted output and cover empty, singleton, ordered, reversed, duplicate-heavy, and mixed-value inputs.

GitHub Actions configures and builds the Release targets, runs CTest, installs the graph dependencies, and validates graph generation against a small CSV fixture. CI does not run the full performance benchmark, because timing experiments are not appropriate as a routine correctness gate.

## Project structure

```text
.
├── .github/workflows/ci.yml
├── data/
├── external/
├── report/graph.py
├── src/
│   ├── main.cpp
│   ├── Vec.cpp
│   ├── Vec.h
│   ├── sorts.cpp
│   └── sorts.h
├── tests/
│   ├── fixtures/benchmark_sample.csv
│   └── AlgorithmsSortingBenchmark_TDD.cpp
└── CMakeLists.txt
```

## License

MIT. See [LICENSE](LICENSE).
