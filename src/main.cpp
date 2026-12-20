#include "Vec.h"
#include "sorts.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>
#include <utility>

using Clock = std::chrono::steady_clock;
using SortFunction = void (*)(Vec&);

struct Summary
{
    double median;
    double q1;
    double q3;
};

double percentile(const std::vector<double>& sorted, double p)
{
    if (sorted.empty()) return 0.0;
    const double position = p * static_cast<double>(sorted.size() - 1);
    const auto lower = static_cast<std::size_t>(position);
    const auto upper = std::min(lower + 1, sorted.size() - 1);
    const double fraction = position - static_cast<double>(lower);
    return sorted[lower] + (sorted[upper] - sorted[lower]) * fraction;
}

Summary summarize(std::vector<double> samples)
{
    std::sort(samples.begin(), samples.end());
    return {percentile(samples, 0.50), percentile(samples, 0.25), percentile(samples, 0.75)};
}

Vec makeVec(const std::vector<int>& values)
{
    Vec result(static_cast<int>(values.size()));
    for (int value : values) result.push(value);
    return result;
}

void StdSort(Vec& values)
{
    std::sort(values.begin(), values.end());
}

std::vector<int> makeInput(int n, const std::string& distribution, std::mt19937& rng)
{
    std::uniform_int_distribution<int> value(0, 1'000'000);
    std::vector<int> input(static_cast<std::size_t>(n));

    for (int& item : input)
    {
        item = distribution == "duplicate-heavy"
            ? static_cast<int>(rng() % 32)
            : value(rng);
    }

    if (distribution == "sorted" || distribution == "reversed" || distribution == "nearly-sorted")
    {
        std::sort(input.begin(), input.end());
        if (distribution == "reversed")
            std::reverse(input.begin(), input.end());
        else if (distribution == "nearly-sorted" && n > 1)
        {
            const int swaps = std::max(1, n / 100);
            std::uniform_int_distribution<int> index(0, n - 1);
            for (int i = 0; i < swaps; ++i)
                std::swap(input[index(rng)], input[index(rng)]);
        }
    }

    return input;
}

int main()
{
    std::ofstream output("data/data.csv");
    if (!output)
    {
        std::cerr << "Unable to open data/data.csv\n";
        return 1;
    }

    output << "InputSize,Distribution,Algorithm,MedianMs,Q1Ms,Q3Ms,IQRMs\n";

    const std::vector<int> sizes = {
        1'000, 5'000, 10'000, 20'000, 50'000,
        100'000, 250'000, 500'000, 1'000'000
    };
    const std::vector<std::string> distributions = {
        "random", "sorted", "reversed", "nearly-sorted", "duplicate-heavy"
    };

    struct Algorithm { const char* name; SortFunction sort; bool quadratic; };
    const std::vector<Algorithm> algorithms = {
        {"BubbleSort", BubbleSort, true},
        {"InsertionSort", InsertionSort, true},
        {"MergeSort", [](Vec& v) { MergeSort(v, 0, v.size() - 1); }, false},
        {"QuickSort", [](Vec& v) { QuickSort(v, 0, v.size() - 1); }, false},
        {"HeapSort", HeapSort, false},
        {"ShellSort", ShellSort, false},
        {"std::sort", StdSort, false}
    };

    constexpr int runs = 9;
    std::mt19937 rng(20261220);

    for (int n : sizes)
    {
        for (const auto& distribution : distributions)
        {
            const std::vector<int> input = makeInput(n, distribution, rng);
            for (const auto& algorithm : algorithms)
            {
                if (algorithm.quadratic && n > 10'000) continue;

                const int repetitions = algorithm.quadratic ? 3 : runs;
                std::vector<double> timings;
                timings.reserve(repetitions);

                for (int run = 0; run < repetitions; ++run)
                {
                    Vec values = makeVec(input);
                    const auto start = Clock::now();
                    algorithm.sort(values);
                    const auto finish = Clock::now();

                    if (!isSorted(values))
                    {
                        std::cerr << algorithm.name << " failed for " << distribution
                                  << " input of size " << n << '\n';
                        return 1;
                    }

                    timings.push_back(
                        std::chrono::duration<double, std::milli>(finish - start).count()
                    );
                }

                const Summary stats = summarize(std::move(timings));
                const double iqr = stats.q3 - stats.q1;
                output << n << ',' << distribution << ',' << algorithm.name << ','
                       << std::setprecision(10) << stats.median << ','
                       << stats.q1 << ',' << stats.q3 << ',' << iqr << '\n';

                std::cout << n << " | " << distribution << " | " << algorithm.name
                          << " | median " << stats.median << " ms | IQR " << iqr << " ms\n";
            }
        }
    }

    return 0;
}
