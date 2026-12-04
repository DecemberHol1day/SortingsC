#ifndef SORTINGS_H
#define SORTINGS_H

#include <stdlib.h>
#include <string.h>

<<<<<<< HEAD
// Прототипы сортировок (по возрастанию)
=======
// прототипы сортировок(по возврастанию)
>>>>>>> 74e65f9 (Добавление сортировки по убыванию, изменение Readme)
void simplest_sort(int *mass, int size);
void exchange_sort(int *mass, int size);
void insertion_sort(int *mass, int size);
void selection_sort(int *mass, int size);
void merge_sort(int *mass, int size);

<<<<<<< HEAD
// Прототип проверки сортировки
int is_sorted(int *mass, int size);
=======
// прототипы сортировок(по убыванию)
void simplest_sort_decreasing(int *mass, int size);
void exchange_sort_decreasing(int *mass, int size);
void insertion_sort_decreasing(int *mass, int size);
void selection_sort_decreasing(int *mass, int size);
void merge_sort_decreasing(int *mass, int size);

//  прототипы вспомогательных функций
int* create_random_array(int size, int min, int max);
int is_sorted(int *mass, int size);  //для возврастания
int is_sorted_decreasing(int *mass, int size); //для убываения
>>>>>>> 74e65f9 (Добавление сортировки по убыванию, изменение Readme)

// Проверка: отсортирован ли массив по возрастанию?
int is_sorted(int *mass, int size) {
    for (int i = 0; i + 1 < size; i++) {          // Проходим по парам
        if (mass[i] > mass[i + 1]) return 0;      // Нарушение порядка
    }
    return 1;                                     // Всё в порядке
}
<<<<<<< HEAD

//==============ПО ВОЗРАСТАНИЮ====================================================

// 1.2 Простейшая сортировка (пузырьковая с возвратом)
=======
//==============ПО ВОЗВРАСТАНИЮ====================================================
// 1.2 Простейшая сортировка
>>>>>>> 74e65f9 (Добавление сортировки по убыванию, изменение Readme)
void simplest_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;         // Проверка/защита
    int pos = 0;                                  // Текущая позиция
    while (pos < size - 1) {                      // Пока не дошли до конца
        if (mass[pos] > mass[pos + 1]) {          // Если порядок нарушен
            int tmp = mass[pos];                  // Меняем местами
            mass[pos] = mass[pos + 1];
            mass[pos + 1] = tmp;
            pos = 0;                              // Начинаем сначала
        } else {
            pos++;                                // Идём дальше
        }
    }
}

// 1.3 Обменная сортировка (вставками с обменом)
void exchange_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;         // Проверка/защита
    for (int i = 1; i < size; i++) {              // Берём mass[i]
        for (int j = i; j > 0; j--) {             // Толкаем влево
            if (mass[j] < mass[j - 1]) {          // Если меньше предыдущего
                int tmp = mass[j];                // Обмен с соседом
                mass[j] = mass[j - 1];
                mass[j - 1] = tmp;
            } else {
            }
        }
    }
}

// 1.4 Сортировка вставками
void insertion_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;         // Проверка/защита
    for (int i = 1; i < size; i++) {              // Берём mass[i]
        int pos = mass[i];                        // Вставляемое значение
        int j = i;
        while (j > 0 && mass[j - 1] > pos) {      // Сдвигаем вправо
            mass[j] = mass[j - 1];
            j--;
        }
        mass[j] = pos;                            // Ставим на место
    }
}

// 1.5 Сортировка выбором
void selection_sort(int *mass, int size) {
    if (mass == NULL || size < 2) return;         // Проверка/защита
    for (int k = size - 1; k > 0; k--) {          // Граница неотсорт. части
        int maxIdx = 0;                           // Индекс максимума
        for (int j = 1; j <= k; j++) {            // Ищем максимум в [0..k]
            if (mass[j] > mass[maxIdx]) {
                maxIdx = j;
            }
        }
        if (maxIdx != k) {                        // Ставим максимум в конец
            int tmp = mass[maxIdx];
            mass[maxIdx] = mass[k];
            mass[k] = tmp;
        }
    }
}

// 1.6 Сортировка слиянием
<<<<<<< HEAD
void merge_sort_recursive(int *a, int *b, int l, int r) { // Рекурсивная часть
    if (l < r) {
        int c = (l + r) / 2;                      // Середина
        merge_sort_recursive(b, a, l, c);         // Сортируем левую часть
        merge_sort_recursive(b, a, c + 1, r);     // Сортируем правую часть
        int i = l;
        int j = c + 1;
        int k = l;
        while (i <= c && j <= r) {                // Слияние
            if (b[i] <= b[j]) {
                a[k++] = b[i++];                  // Берём из левой
            } else {
                a[k++] = b[j++];                  // Берём из правой
            }
        }
        while (i <= c) { a[k++] = b[i++]; }       // Остатки левой
        while (j <= r) { a[k++] = b[j++]; }       // Остатки правой
    }
}

void merge_sort(int *mass, int size) {            // Основная функция
    if (mass == NULL || size < 2) return;         // Проверка/защита
    int *temp = (int*)malloc(size * sizeof(int)); // Вспомогательный массив
    if (temp == NULL) return;
    memcpy(temp, mass, size * sizeof(int));       // Копируем исходный массив
    merge_sort_recursive(mass, temp, 0, size - 1); // Запускаем сортировку
    free(temp);                                   // Освобождаем память
=======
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
>>>>>>> 74e65f9 (Добавление сортировки по убыванию, изменение Readme)
}

//==============ПО УБЫВАНИЮ==================================================
// 1.2 Простейшая сортировка
void simplest_sort_decreasing(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    int pos = 0;
    while (pos < size - 1) {
        if (mass[pos] < mass[pos + 1]) {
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
void exchange_sort_decreasing(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int i = 1; i < size; i++) {                 // берём mass[i]
        for (int j = i; j > 0; j--) {                // толкаем влево
            if (mass[j] > mass[j - 1]) {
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
void insertion_sort_decreasing(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int i = 1; i < size; i++) {                 // берём mass[i]
        int pos = mass[i];                           // вставляемое значение
        int j = i;
        while (j > 0 && mass[j - 1] < pos) {         // сдвигаем вправо
            mass[j] = mass[j - 1];
            j--;
        }
        mass[j] = pos;                               // ставим на место
    }
}

// 1.5 Сортировка выбором
void selection_sort_decreasing(int *mass, int size) {
    if (mass == NULL || size < 2) return;            // проверка/защита
    for (int k = size - 1; k > 0; k--) {             // граница неотсорт. части
        int minIdx = 0;                              // индекс min
        for (int j = 1; j <= k; j++) {               // ищем min в [0..k]
            if (mass[j] < mass[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != k) {                           // ставим min в конец
            int tmp = mass[minIdx];
            mass[minIdx] = mass[k];
            mass[k] = tmp;
        }
    }
}

// 1.6 Сортировка слиянием
void merge_sort_recursive_decreasing(int *a, int *b, int l, int r) {
    if (l < r) {
        int c = (l + r) / 2;
        merge_sort_recursive_decreasing(b, a, l, c);
        merge_sort_recursive_decreasing(b, a, c + 1, r);
        int i = l;
        int j = c + 1;
        int k = l;
        while (i <= c && j <= r) {
            if (b[i] >= b[j]) {
                a[k++] = b[i++];
            } else {
                a[k++] = b[j++];
            }
        }
        while (i <= c) { a[k++] = b[i++]; }
        while (j <= r) { a[k++] = b[j++]; }
    }
}

void merge_sort_decreasing(int *mass, int size) {
    if (mass == NULL || size < 2) return;
    int *temp = (int*)malloc(size * sizeof(int));
    if (temp == NULL) return;
    memcpy(temp, mass, size * sizeof(int));
    merge_sort_recursive_decreasing(mass, temp, 0, size - 1);
    free(temp);
}

// отсортирован ли массив по убыванию?
int is_sorted_decreasing(int *mass, int size) {
    for (int i = 0; i + 1 < size; i++) {
        if (mass[i] < mass[i + 1]) return 0;        // нашли нарушение
    }
    return 1;                                       // всё в порядке
}

#endif // SORTINGS_H
