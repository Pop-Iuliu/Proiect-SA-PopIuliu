#include <gtest/gtest.h>
#include <vector>
#include <random>
#include <chrono>
#include <iostream>
#include <fstream>
#include <functional>
#include <algorithm>
#include "helperGenerare.h"
#include "helperAlgoritmi.h"

// ===== HELPER: benchmark unui algoritm pe toate tipurile de vectori =====

struct GeneratorInfo {
    std::string nume;
    std::function<std::vector<int>(size_t)> functie;
};

static const std::vector<GeneratorInfo> generatori = {
    {"Aleatoriu",       genVectorAleatoriu},
    {"AproapeSortat",   genVectorAproapeSortat},
    {"InversSortat",    genVectorInversSortat},
    {"MulteDuplicate",  genVectorMulteDuplicate},
    {"Sortat",          genVectorSortat},
    {"Identic",         genVectorIdentic},
};

void benchmarkAlgoritm(const std::string& numeAlgoritm,
                       std::function<void(std::vector<int>&)> sortFunc) {

    std::ofstream fout("../bench.txt", std::ios::app);

    std::cout << "\n=== " << numeAlgoritm << " ===" << std::endl;
    fout << "\n=== " << numeAlgoritm << " ===" << std::endl;

    std::vector<int> array_sizes = {10, 100, 1000, 10000, 100000, 1000000};
    int iteratii = 100;

    for (int array_size : array_sizes) {
        for (const auto& gen : generatori) {
            long long us_total = 0;
            bool timeout = false;

            for (int i = 0; i < iteratii; ++i) {
                std::vector<int> data = gen.functie(array_size);
                auto start = std::chrono::high_resolution_clock::now();
                sortFunc(data);
                auto end = std::chrono::high_resolution_clock::now();
                
                us_total += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
                
                // Verificam daca am depasit 200 de secunde (200,000,000 microsecunde)
                if (us_total > 200000000LL) {
                    timeout = true;
                    break;
                }
            }

            std::string rezultat;
            if (timeout) {
                rezultat = "> 200s";
            } else {
                double avg_ms = (us_total / 1000.0) / iteratii;
                rezultat = std::to_string(avg_ms) + " ms";
            }

            std::string linie = "[ PERFORMANTA ] " + numeAlgoritm + " | " + gen.nume
                              + " | " + std::to_string(iteratii) + " iteratii x "
                              + std::to_string(array_size) + " elemente: "
                              + rezultat;

            std::cout << linie << std::endl;
            fout << linie << std::endl;
        }
    }

    fout.close();
}

// ===== BENCHMARK TESTS =====

TEST(Benchmark, BubbleSort) { benchmarkAlgoritm("BubbleSort", bubbleSort); }
TEST(Benchmark, InsertionSort) { benchmarkAlgoritm("InsertionSort", insertionSort); }
TEST(Benchmark, SelectionSort) { benchmarkAlgoritm("SelectionSort", selectionSort); }
TEST(Benchmark, ShellSort) { benchmarkAlgoritm("ShellSort", shellSort); }
TEST(Benchmark, MergeSort) { benchmarkAlgoritm("MergeSort", mergeSort); }
TEST(Benchmark, QuickSort) { benchmarkAlgoritm("QuickSort", quickSort); }
TEST(Benchmark, QuickSortLasVegas) { benchmarkAlgoritm("QuickSortLasVegas", quickSortLasVegas); }
TEST(Benchmark, HeapSort) { benchmarkAlgoritm("HeapSort", heapSort); }
TEST(Benchmark, IntroSort) { benchmarkAlgoritm("IntroSort", introSort); }
TEST(Benchmark, CountingSort) { benchmarkAlgoritm("CountingSort", countingSort); }
TEST(Benchmark, RadixSort) { benchmarkAlgoritm("RadixSort", radixSort); }

// ===== CORRECTNESS TESTS =====

void testCorectitudine(const std::string& numeAlgoritm,
                       std::function<void(std::vector<int>&)> sortFunc) {
    for (const auto& gen : generatori) {
        std::vector<int> data = gen.functie(1000);
        sortFunc(data);
        EXPECT_TRUE(std::is_sorted(data.begin(), data.end()))
            << numeAlgoritm << " a esuat pe vectorul " << gen.nume;
    }

    // Caz limita: vector gol
    std::vector<int> gol;
    sortFunc(gol);
    EXPECT_TRUE(gol.empty());

    // Caz limita: un singur element
    std::vector<int> unu = {42};
    sortFunc(unu);
    EXPECT_EQ(unu[0], 42);
}

TEST(Corectitudine, BubbleSort)        { testCorectitudine("BubbleSort", bubbleSort); }
TEST(Corectitudine, InsertionSort)     { testCorectitudine("InsertionSort", insertionSort); }
TEST(Corectitudine, SelectionSort)     { testCorectitudine("SelectionSort", selectionSort); }
TEST(Corectitudine, ShellSort)         { testCorectitudine("ShellSort", shellSort); }
TEST(Corectitudine, MergeSort)         { testCorectitudine("MergeSort", mergeSort); }
TEST(Corectitudine, QuickSort)         { testCorectitudine("QuickSort", quickSort); }
TEST(Corectitudine, QuickSortLasVegas) { testCorectitudine("QuickSortLasVegas", quickSortLasVegas); }
TEST(Corectitudine, HeapSort)          { testCorectitudine("HeapSort", heapSort); }
TEST(Corectitudine, IntroSort)         { testCorectitudine("IntroSort", introSort); }
TEST(Corectitudine, CountingSort)      { testCorectitudine("CountingSort", countingSort); }
TEST(Corectitudine, RadixSort)         { testCorectitudine("RadixSort", radixSort); }