#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "sortings.h"

// Тип для указателя на функцию сортировки
typedef void (*SortFunc)(int*, int);

int main() {
    srand(time(NULL)); // Инициализируем генератор случайных чисел

    // Массив указателей на функции сортировок
    SortFunc sort_funcs[] = {
        simplest_sort,
        exchange_sort,
        insertion_sort,
        selection_sort,
        merge_sort
    };

    // Названия сортировок для вывода на экран
    const char *sort_names[] = {
        "Simplest sort",
        "Exchange sort",
        "Insertion sort",
        "Selection sort",
        "Merge sort"
    };

    const int total_sorts = sizeof(sort_funcs) / sizeof(sort_funcs[0]); // Всего сортировок (5)

    int count;   // Размер массива
    int min_val; // Минимальное значение
    int max_val; // Максимальное значение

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

    // Выбор типа массива
    printf("\nSelect array type:\n");
    printf("1. Random\n");
    printf("2. Reverse order\n");
    printf("3. Almost sorted\n");
    printf("Enter type (1-3): ");
    int array_type;
    if (scanf("%d", &array_type) != 1 || array_type < 1 || array_type > 3) {
        printf("Input error!\n");
        return 1;
    }

    // Выбор сортировок
    printf("\nSelect sortings (1-%d) separated by space (Enter to finish):\n", total_sorts);
    for (int i = 0; i < total_sorts; i++) {
        printf("%d. %s\n", i + 1, sort_names[i]);
    }

    int chosen[10];        // Массив для выбранных сортировок
    int chosen_count = 0;  // Сколько сортировок выбрано
    int input_num;         // Текущее введённое число
    int c;                 // Для чтения символов

    while ((c = getchar()) != '\n' && c != EOF); 

    while (1) {
        int result = scanf("%d", &input_num); // Пытаемся прочитать число
        
        if (result == 1) {
            // Число прочитано успешно — обрабатываем
            if (input_num >= 1 && input_num <= total_sorts) {
                // Защита от переполнения
                if (chosen_count < 10) {
                    chosen[chosen_count++] = input_num - 1;
                } else {
                    printf("Warning: too many sortings, %d skipped\n", input_num);
                }
            } else {
                printf("Warning: %d skipped\n", input_num);
            }
            
            c = getchar();
            if (c == '\n' || c == EOF) {
                break; 
            }
        } else {
            c = getchar();
            if (c == '\n' || c == EOF) {
                break; 
            }
            printf("Warning: invalid input, skipped\n");
        }
    }

    if (chosen_count == 0) {
        printf("No sortings selected\n");
        return 1;
    }

    // Создание массива
    int *source = (int*)malloc(count * sizeof(int));
    if (source == NULL) {
        printf("Memory allocation error!\n");
        return 1;
    }

    if (array_type == 1) {
        // Случайный порядок
        for (int i = 0; i < count; i++) {
            source[i] = rand() % (max_val - min_val + 1) + min_val;
        }
    } else if (array_type == 2) {
        // Обратный порядок (от большего к меньшему)
        for (int i = 0; i < count; i++) {
            source[i] = max_val - (i % (max_val - min_val + 1));
        }
    } else {
        // Почти отсортированный
        for (int i = 0; i < count; i++) {
            source[i] = min_val + (i % (max_val - min_val + 1));
        }
        // Делаем несколько перестановок
        for (int k = 0; k < count / 10 + 1; k++) {
            int i = rand() % count;
            int j = rand() % count;
            int tmp = source[i];
            source[i] = source[j];
            source[j] = tmp;
        }
    }

    // Вывод типа массива (теперь после создания)
    const char *type_names[] = {"", "Random", "Reverse order", "Almost sorted"};
    printf("\nArray type: %s\n", type_names[array_type]);

    printf("\nCount of elements: %d\nRange: from %d to %d\n\n", count, min_val, max_val);

    if (count < 120) {
        printf("Original array: ");
        for (int i = 0; i < count; i++) {
            printf("%d ", source[i]);
        }
        printf("\n\n");
    }
    
    for (int i = 0; i < chosen_count; i++) {
        int idx = chosen[i]; // Индекс текущей сортировки

        // Копия исходного массива для сравнения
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

        if (count < 120) {
            printf("Sorted array: ");
            for (int j = 0; j < count; j++) {
                printf("%d ", copy[j]);
            }
            printf("\n");
        }

        printf("Status: %s\n", is_sorted(copy, count) ? "OK (sorted)" : "FAILED");
        printf("Duration: %.6f sec.\n\n", time_spent);

        free(copy); // освобождении память 
    }

    free(source); // освобождение исходног массива
    return 0;
}