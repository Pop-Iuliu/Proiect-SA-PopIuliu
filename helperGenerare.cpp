//
// Created by tiwerlol on 23.03.2026.
//

#include "helperGenerare.h"
#include <vector>
#include <random>
#include <algorithm>

std::vector<int> genVectorAleatoriu(size_t size) {
    std::vector<int> v(size);
    static std::random_device rd;
    static std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(-10000, 10000); // generam din intervalul (-10000, 10000)
    for (size_t i = 0; i < size; ++i) {
        v[i] = dist(rng);
    }

    return v;
}

std::vector<int> genVectorAproapeSortat(size_t size) {
    std::vector<int> v(size);
    static std::random_device rd;
    static std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(-10000, 10000);

    for (size_t i = 0; i < size; i++) {
        v[i] = dist(rng);
    }

    sort(v.begin(), v.end());

    std::uniform_int_distribution<int> ind(0, size-2);
    const int k = static_cast<int>(std::max<double>(1.0, size * 0.05));
    for (int z = 0; z < k; z++) {
        int in = ind(rng);
        std::swap(v.at(in), v.at(in+1));
    }

    return v;
}

std::vector<int> genVectorInversSortat(size_t size) {
    std::vector<int> v = genVectorAleatoriu(size);

    std::sort(v.rbegin(), v.rend());

    return v;
}

std::vector<int> genVectorMulteDuplicate(size_t size) {
    std::vector<int> v(size);
    static std::random_device rd;
    static std::mt19937 rng(rd());

    std::uniform_int_distribution<int> dist(1, 5);

    for (size_t i = 0; i < size; ++i) {
        v[i] = dist(rng);
    }

    return v;
}

std::vector<int> genVectorSortat(size_t size) {
    std::vector<int> v = genVectorAleatoriu(size);
    std::sort(v.begin(), v.end());
    return v;
}

std::vector<int> genVectorIdentic(size_t size) {
    std::vector<int> v(size);

    static std::random_device rd;
    static std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(-10000, 10000);

    int val = dist(rng);
    std::fill(v.begin(), v.end(), val);

    return v;
}