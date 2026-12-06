#ifndef SORTINGS_H
#define SORTINGS_H

#include <stdlib.h>
#include <string.h>

// прототипы сортировок(по возврастанию)
void simplest_sort(int *mass, int size);
void exchange_sort(int *mass, int size);
void insertion_sort(int *mass, int size);
void selection_sort(int *mass, int size);
void merge_sort(int *mass, int size);

//  прототипы вспомогательных функций
int is_sorted(int *mass, int size);

// отсортирован ли массив?
int is_sorted(int *mass, int size) {
    for (int i = 0; i + 1 < size; i++) {
        if (mass[i] > mass[i + 1]) return 0;        // нашли нарушение
    }
    return 1;                                       // всё в порядке
}
//==============ПО ВОЗВРАСТАНИЮ====================================================
// 1.2 Простейшая сортировка
void simplest_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    int pos = 0;
    while (pos < size - 1) {
        if (mass[pos] > mass[pos + 1]) {
            int tmp = mass[pos];                     // меняем местами
            mass[pos] = mass[pos + 1];
            mass[pos + 1] = tmp;
            pos = 0;                                 // начинаем сначала
        } else {
            pos++;
        }
    }
}

// 1.3 Обменная сортировка
void exchange_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int i = 1; i < size; i++) {                 // берём mass[i]
        for (int j = i; j > 0; j--) {                // толкаем влево
            if (mass[j] < mass[j - 1]) {
                int tmp = mass[j];                   // обмен с соседом
                mass[j] = mass[j - 1];
                mass[j - 1] = tmp;
            } else {
                break;                               // встал на место
            }
        }
    }
}

// 1.4 Сортировка вставками
void insertion_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int i = 1; i < size; i++) {                 // берём mass[i]
        int pos = mass[i];                           // вставляемое значение
        int j = i;
        while (j > 0 && mass[j - 1] > pos) {         // сдвигаем вправо
            mass[j] = mass[j - 1];
            j--;
        }
        mass[j] = pos;                               // ставим на место
    }
}

// 1.5 Сортировка выбором
void selection_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int k = size - 1; k > 0; k--) {             // граница неотсорт. части
        int maxIdx = 0;                              // индекс максимума
        for (int j = 1; j <= k; j++) {               // ищем максимум в [0..k]
            if (mass[j] > mass[maxIdx]) {
                maxIdx = j;
            }
        }
        if (maxIdx != k) {                           // ставим максимум в конец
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
