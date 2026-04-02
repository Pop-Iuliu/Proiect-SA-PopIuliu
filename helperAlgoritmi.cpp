//
// Created by tiwerlol on 23.03.2026.
//

#include "helperAlgoritmi.h"
#include <vector>
#include <random>
#include <algorithm>

void bubbleSort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void introSort(std::vector<int>& arr) {
    std::sort(arr.begin(), arr.end());
}

#include <map>

void countingSort(std::vector<int>& arr) {
    std::map<int, int> frecventa;

    for (auto num : arr) {
        frecventa[num]++;
    }

    int index = 0;
    for (const auto& pereche : frecventa) {
        int valoare = pereche.first;
        int numarAparitii = pereche.second;

        for (int i = 0; i < numarAparitii; ++i) {
            arr[index++] = valoare;
        }
    }
}

int partitionare(std::vector<int>& arr, int stanga, int dreapta) {
    int pivot = arr[dreapta];
    int i = (stanga - 1);

    for (int j = stanga; j <= dreapta - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[dreapta]);
    return 1 + i;
}

void quickSortHelper(std::vector<int>& arr, int stanga, int dreapta) {
    if (stanga < dreapta) {
        int pi = partitionare(arr, stanga, dreapta);
        quickSortHelper(arr, stanga, pi - 1);
        quickSortHelper(arr, pi + 1, dreapta);
    }
}

void quickSort(std::vector<int>& arr) {
    quickSortHelper(arr, 0, arr.size() - 1);
}

void merge(std::vector<int>& arr, int stanga, int mijloc, int dreapta) {
    int n1 = mijloc - stanga + 1;
    int n2 = dreapta - mijloc;

    std::vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[stanga + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mijloc + 1 + j];

    int i = 0, j = 0, k = stanga;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortHelper(std::vector<int>& arr, int stanga, int dreapta) {
    if (stanga >= dreapta) return;
    int mijloc = stanga + (dreapta - stanga) / 2;

    mergeSortHelper(arr, stanga, mijloc);
    mergeSortHelper(arr, mijloc + 1, dreapta);
    merge(arr, stanga, mijloc, dreapta);
}

void mergeSort(std::vector<int>& arr) {
    mergeSortHelper(arr, 0, arr.size() - 1);
}