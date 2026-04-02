#include <gtest/gtest.h>
#include <vector>
#include <random>
#include "helperGenerare.h"
#include "helperAlgoritmi.h"
#include <chrono>
#include <iostream>

TEST(Benchmark, MPI) {
    const int iteratii = 500;
    const int array_size = 1e3;
    long long ms_total = 0;

    for (int i = 0; i < iteratii; ++i) {
        std::vector<int> data = genVectorAleatoriu(array_size);

        auto start = std::chrono::high_resolution_clock::now();

        bubbleSort(data);

        auto end = std::chrono::high_resolution_clock::now();

        ms_total += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }

    double average_time_ms;
    average_time_ms = (ms_total / 1000.0) / iteratii;

    std::cout << "[ PERFORMANTA ] Timp mediu pe " << iteratii
              << " vectori de " << array_size << " elemente: "
              << average_time_ms << " ms\n";
}