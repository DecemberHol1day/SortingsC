#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "sortings.h"

typedef void (*SortFunc)(int*, int); // Тип для указателя на функцию сортировки

int main() {
    srand(time(NULL));

    // Массив указателей на функции сортировок
    SortFunc sort_funcs[] = {
        simplest_sort,
        exchange_sort,
        insertion_sort,
        selection_sort,
        merge_sort
    };

    // Названия сортировок для вывода
    const char *sort_names[] = {
        "Simplest sort",
        "Exchange sort",
        "Insertion sort",
        "Selection sort",
        "Merge sort"
    };

    const int total_sorts = sizeof(sort_funcs) / sizeof(sort_funcs[0]);

    int count, min_val, max_val;
    
    // Ввод параметров массива
    printf("Enter count of elements: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Input error!\n");
        return 1;
    }

    printf("Enter minimum value: ");
    if (scanf("%d", &min_val) != 1) {
        printf("Input error!\n");
        return 1;
    }

    printf("Enter maximum value: ");
    if (scanf("%d", &max_val) != 1) {
        printf("Input error!\n");
        return 1;
    }

    if (min_val > max_val) {
        printf("Error: minimum > maximum\n");
        return 1;
    }

    // Выбор сортировок
    printf("\nSelect sortings (1-%d) separated by space (Enter to finish):\n", total_sorts);
    for (int i = 0; i < total_sorts; i++) {
        printf("%d. %s\n", i + 1, sort_names[i]);
    }

    int chosen[10];
    int chosen_count = 0;
    int input_num;

    while (scanf("%d", &input_num) == 1) {
        if (input_num >= 1 && input_num <= total_sorts) {
            chosen[chosen_count++] = input_num - 1;
        } else {
            printf("Warning: %d skipped\n", input_num);
        }
        int c = getchar();
        if (c == '\n' || c == EOF) break;
    }

    if (chosen_count == 0) {
        printf("No sortings selected\n");
        return 1;
    }

    // Создание исходного массива
    int *source = create_random_array(count, min_val, max_val);
    if (source == NULL) {
        printf("Memory allocation error!\n");
        return 1;
    }

    printf("\nCount of elements: %d\nRange: from %d to %d\n\n", count, min_val, max_val);

    // Вывод исходного массива, если он небольшой (до 120 элементов)
    if (count < 120) {
        printf("Original array: ");
        for (int i = 0; i < count; i++) {
            printf("%d ", source[i]);
        }
        printf("\n\n");
    }

    // Запуск выбранных сортировок
    for (int i = 0; i < chosen_count; i++) {
        int idx = chosen[i];
        
        // Копия исходного массива для честного сравнения
        int *copy = (int*)malloc(count * sizeof(int));
        if (copy == NULL) {
            printf("Memory allocation error!\n");
            free(source);
            return 1;
        }
        memcpy(copy, source, count * sizeof(int));

        // Замер времени
        clock_t start = clock();
        sort_funcs[idx](copy, count);
        clock_t end = clock();
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

        // Вывод результатов
        printf("%s\n", sort_names[idx]);
        
        // Вывод отсортированного массива, если он небольшой (до 120 элементов)
        if (count < 120) {
            printf("Sorted array: ");
            for (int j = 0; j < count; j++) {
                printf("%d ", copy[j]);
            }
            printf("\n");
        }
        
        printf("Status: %s\n", is_sorted(copy, count) ? "OK (sorted)" : "FAILED");
        printf("Duration: %.6f sec.\n\n", time_spent);

        free(copy);
    }

    free(source);
    return 0;
}