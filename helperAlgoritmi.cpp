//
// Created by tiwerlol on 23.03.2026.
//

#include "helperAlgoritmi.h"
#include <vector>
#include <random>
#include <algorithm>
#include <map>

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

// --- QUICKSORT CLASIC ---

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

// --- QUICKSORT OPTIMIZAT (LAS VEGAS) ---

int partitionareLasVegas(std::vector<int>& arr, int stanga, int dreapta) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(stanga, dreapta);

    // Alegem indexul pivotului random si il aruncam la final (dreapta)
    int indexRandom = dist(gen);
    std::swap(arr[indexRandom], arr[dreapta]);

    // De aici e fix logica ta de la partitionare normala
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

void quickSortHelperLasVegas(std::vector<int>& arr, int stanga, int dreapta) {
    if (stanga < dreapta) {
        int pi = partitionareLasVegas(arr, stanga, dreapta);
        quickSortHelperLasVegas(arr, stanga, pi - 1);
        quickSortHelperLasVegas(arr, pi + 1, dreapta);
    }
}

void quickSortLasVegas(std::vector<int>& arr) {
    if (arr.empty()) return; // mica protectie
    quickSortHelperLasVegas(arr, 0, arr.size() - 1);
}

// --- MERGE SORT ---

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
    if (arr.empty()) return;
    mergeSortHelper(arr, 0, arr.size() - 1);
}

// --- HEAP SORT ---

void heapify(std::vector<int>& arr, int n, int i) {
    int largest = i;
    int stanga = 2 * i + 1;
    int dreapta = 2 * i + 2;

    if (stanga < n && arr[stanga] > arr[largest])
        largest = stanga;
    if (dreapta < n && arr[dreapta] > arr[largest])
        largest = dreapta;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(std::vector<int>& arr) {
    int n = arr.size();

    // Construim max-heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Extragem elementele din heap
    for (int i = n - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// --- RADIX SORT (LSD, suporta negative) ---

void radixSort(std::vector<int>& arr) {
    if (arr.empty()) return;

    // Offset pentru a gestiona numerele negative
    int minVal = *std::min_element(arr.begin(), arr.end());
    if (minVal < 0) {
        for (auto& x : arr) x -= minVal;
    }

    int maxVal = *std::max_element(arr.begin(), arr.end());

    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        std::vector<int> output(arr.size());
        int count[10] = {0};

        for (size_t i = 0; i < arr.size(); i++)
            count[(arr[i] / exp) % 10]++;

        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        for (int i = arr.size() - 1; i >= 0; i--) {
            output[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }

        arr = output;
    }

    // Restauram valorile originale
    if (minVal < 0) {
        for (auto& x : arr) x += minVal;
    }
}

// --- SHELL SORT (secventa Knuth) ---

void shellSort(std::vector<int>& arr) {
    int n = arr.size();

    // Calculam gap-ul initial (secventa Knuth: 1, 4, 13, 40, ...)
    int gap = 1;
    while (gap < n / 3) gap = gap * 3 + 1;

    while (gap >= 1) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
        gap /= 3;
    }
}

// --- INSERTION SORT ---

void insertionSort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int cheie = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > cheie) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cheie;
    }
}

// --- SELECTION SORT ---

void selectionSort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        std::swap(arr[i], arr[minIdx]);
    }
}