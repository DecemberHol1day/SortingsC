#ifndef SORTINGS_H
#define SORTINGS_H

#include <stdlib.h>

// прототипы сортировок
void simplest_sort(int *mass, int size);
void exchange_sort(int *mass, int size);
void insertion_sort(int *mass, int size);
void selection_sort(int *mass, int size);
void merge_sort(int *mass, int size);

//  прототипы вспомогательных функций
int* create_random_array(int size, int min, int max);
int is_sorted(int *mass, int size);

int* create_random_array(int size, int min, int max) { // Создание массива случайных чисел
    if (min > max) return NULL;                     // проверка диапазона
    int *arr = (int*)malloc(size * sizeof(int));    // выделяем память
    if (arr == NULL) return NULL;                   // проверка выделения
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % (max - min + 1) + min;    // случайное число
    }
    return arr;
}

// отсортирован ли массив?
int is_sorted(int *mass, int size) {
    for (int i = 0; i + 1 < size; i++) {
        if (mass[i] > mass[i + 1]) return 0;        // нашли нарушение
    }
    return 1;                                       // всё в порядке
}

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
void merge(int *mass, int *temp, int left, int mid, int right) {
    int i = left;                                    // индекс левой части
    int j = mid + 1;                              // индекс правой части
    int k = left;                                    // индекс для записи
    while (i <= mid && j <= right) {                 // пока есть элементы
        if (mass[i] <= mass[j]) {
            temp[k++] = mass[i++];                   // берём из левой
        } else {
            temp[k++] = mass[j++];                  // берём из правой
        }
    }
    while (i <= mid) temp[k++] = mass[i++];          // остатки левой
    while (j <= right) temp[k++] = mass[j++];       // остатки правой
    for (int p = left; p <= right; p++) {            // копируем обратно
        mass[p] = temp[p];
    }
}

void merge_sort_recursive(int *mass, int *temp, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;                // находим середину
        merge_sort_recursive(mass, temp, left, mid);       // сортируем левую
        merge_sort_recursive(mass, temp, mid + 1, right);    // сортируем правую
        merge(mass, temp, left, mid, right);                  // сливаем части
    }
}

void merge_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    int *temp = (int*)malloc(size * sizeof(int));    // выделяем память
    if (temp == NULL) return;                        // проверка выделения
    merge_sort_recursive(mass, temp, 0, size - 1);   // запускаем сортировку
    free(temp);                                      // освобождаем память
}

#endif // SORTINGS_H