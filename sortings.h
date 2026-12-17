#ifndef SORTINGS_H
#define SORTINGS_H

#include <stdlib.h>
#include <string.h>

// Обязательная функция создания динамического массива
int* CreateDArray(int sizeArray, int rangeA, int rangeB, int typeArray);

// Прототипы сортировок (по возрастанию)
void simplest_sort(int *mass, int size);
void exchange_sort(int *mass, int size);
void insertion_sort(int *mass, int size);
void selection_sort(int *mass, int size);
void merge_sort(int *mass, int size);

// Прототип проверки сортировки
int is_sorted(int *mass, int size);

// Реализация CreateDArray
// typeArray: 0 - ODERUP, 1 - ODERDOWN, 2 - RANDOM
int* CreateDArray(int sizeArray, int rangeA, int rangeB, int typeArray) {
    if (sizeArray <= 0 || rangeA > rangeB) return NULL;

    int *arr = (int*)malloc(sizeArray * sizeof(int));
    if (arr == NULL) return NULL;

    int range = rangeB - rangeA + 1;

    if (typeArray == 0) {
        // По возрастанию (ODERUP)
        for (int i = 0; i < sizeArray; i++) {
            arr[i] = rangeA + (i % range);
        }
    } else if (typeArray == 1) {
        // По убыванию (ODERDOWN)
        for (int i = 0; i < sizeArray; i++) {
            arr[i] = rangeB - (i % range);
        }
    } else {
        // Случайный (RANDOM)
        for (int i = 0; i < sizeArray; i++) {
            arr[i] = rand() % range + rangeA;
        }
    }
    return arr;
}

// Проверка: отсортирован ли массив по возрастанию?
int is_sorted(int *mass, int size) {
    for (int i = 0; i + 1 < size; i++) {
        if (mass[i] > mass[i + 1]) return 0;
    }
    return 1;
}

// 1.2 Простейшая сортировка
void simplest_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    int pos = 0;
    while (pos < size - 1) {
        if (mass[pos] > mass[pos + 1]) {
            int tmp = mass[pos];
            mass[pos] = mass[pos + 1];
            mass[pos + 1] = tmp;
            pos = 0;
        } else {
            pos++;
        }
    }
}

// 1.3 Обменная сортировка
void exchange_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    for (int i = 1; i < size; i++) {
        for (int j = i; j > 0; j--) {
            if (mass[j] < mass[j - 1]) {
                int tmp = mass[j];
                mass[j] = mass[j - 1];
                mass[j - 1] = tmp;
            } else {
                break;
            }
        }
    }
}

// 1.4 Сортировка вставками
void insertion_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    for (int i = 1; i < size; i++) {
        int pos = mass[i];
        int j = i;
        while (j > 0 && mass[j - 1] > pos) {
            mass[j] = mass[j - 1];
            j--;
        }
        mass[j] = pos;
    }
}

// 1.5 Сортировка выбором
void selection_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    for (int k = size - 1; k > 0; k--) {
        int maxIdx = 0;
        for (int j = 1; j <= k; j++) {
            if (mass[j] > mass[maxIdx]) {
                maxIdx = j;
            }
        }
        if (maxIdx != k) {
            int tmp = mass[maxIdx];
            mass[maxIdx] = mass[k];
            mass[k] = tmp;
        }
    }
}

// 1.6 Сортировка слиянием
void merge_sort_recursive(int *a, int *b, int l, int r) {
    if (l < r) {
        int c = (l + r) / 2;
        merge_sort_recursive(b, a, l, c);
        merge_sort_recursive(b, a, c + 1, r);
        int i = l;
        int j = c + 1;
        int k = l;
        while (i <= c && j <= r) {
            if (b[i] <= b[j]) {
                a[k++] = b[i++];
            } else {
                a[k++] = b[j++];
            }
        }
        while (i <= c) { a[k++] = b[i++]; }
        while (j <= r) { a[k++] = b[j++]; }
    }
}

void merge_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    int *temp = (int*)malloc(size * sizeof(int));
    if (temp == NULL) return;
    memcpy(temp, mass, size * sizeof(int));
    merge_sort_recursive(mass, temp, 0, size - 1);
    free(temp);
}

#endif // SORTINGS_H