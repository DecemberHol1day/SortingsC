#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "sortings.h"

// Перечисление для описания способа заполнения массива данными
enum TypeOderData
{
    ODERUP,   // по возрастанию
    ODERDOWN, // по убыванию
    RANDOM    // случайный
};

// Структура, которая описывает один элемент информационной таблицы
struct DataSort
{
    char nameSort[100]; // Название сортировки
    TypeOderData type;  // Тип исходного массива
    int size;           // Размер массива
    double time;        // Время работы сортировки
};

// Сортировка информационной таблицы по полям через массив индексов masIX
// field: 1 - nameSort, 2 - type, 3 - size, 4 - time
void SortInfoTab(DataSort *tab, int *masIX, int size, int field)
{
    for (int i = 0; i < size; i++) {
        masIX[i] = i;
    }

    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            int a = masIX[j];
            int b = masIX[j + 1];
            bool needSwap = false;

            switch (field)
            {
            case 1: // по имени сортировки
                if (strcmp(tab[a].nameSort, tab[b].nameSort) > 0)
                    needSwap = true;
                break;
            case 2: // по типу массива
                if (tab[a].type > tab[b].type)
                    needSwap = true;
                break;
            case 3: // по размеру
                if (tab[a].size > tab[b].size)
                    needSwap = true;
                break;
            case 4: // по времени
                if (tab[a].time > tab[b].time)
                    needSwap = true;
                break;
            default:
                break;
            }

            if (needSwap) {
                int tmp = masIX[j];
                masIX[j] = masIX[j + 1];
                masIX[j + 1] = tmp;
            }
        }
    }
}

typedef void (*SortFunc)(int*, int);

int main()
{
    srand((unsigned int)time(NULL));

    SortFunc sort_funcs[] = {
        simplest_sort,
        exchange_sort,
        insertion_sort,
        selection_sort,
        merge_sort
    };

    const char *sort_names[] = {
        "Simplest sort",
        "Exchange sort",
        "Insertion sort",
        "Selection sort",
        "Merge sort"
    };

    const int total_sorts = (int)(sizeof(sort_funcs) / sizeof(sort_funcs[0]));

    int count, min_val, max_val, typeInput;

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
    if (scanf("%d", &max_val) != 1 || min_val > max_val) {
        printf("Input error!\n");
        return 1;
    }

    printf("\nSelect array type:\n");
    printf("0. Ascending (ODERUP)\n");
    printf("1. Descending (ODERDOWN)\n");
    printf("2. Random\n");
    printf("Enter type (0-2): ");
    if (scanf("%d", &typeInput) != 1 || typeInput < 0 || typeInput > 2) {
        printf("Input error!\n");
        return 1;
    }

    // Создание динамического массива обязательной функцией
    int *source = CreateDArray(count, min_val, max_val, typeInput);
    if (source == NULL) {
        printf("CreateDArray error!\n");
        return 1;
    }

    // Сброс остатка строки после последнего scanf,
    // чтобы fgets прочитал именно строку с выбором сортировок
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }

    printf("\nSelect sortings (1-%d) separated by space (Enter to finish):\n", total_sorts);
    for (int i = 0; i < total_sorts; i++) {
        printf("%d. %s\n", i + 1, sort_names[i]);
    }

    int chosen[10];
    int chosen_count = 0;

    // Читаем строку целиком — пробел перед Enter больше не «зависает»
    char line[1024];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Input error!\n");
        free(source);
        return 1;
    }

    char *p = line;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (*p == '\0') break;

        char *end;
        long val = strtol(p, &end, 10);
        if (end == p) {
            // Не число — пропускаем символ и идём дальше
            p++;
            continue;
        }
        if (val >= 1 && val <= total_sorts) {
            if (chosen_count < 10) {
                chosen[chosen_count++] = (int)val - 1;
            } else {
                printf("Warning: too many sortings, %ld skipped\n", val);
            }
        } else {
            printf("Warning: %ld skipped\n", val);
        }
        p = end;
    }

    if (chosen_count == 0) {
        printf("No sortings selected\n");
        free(source);
        return 1;
    }

    // Информационная таблица
    DataSort InfoTab[100];
    int oderIX[100] = {0};
    int tabSize = 0;

    for (int i = 0; i < chosen_count; i++) {
        int idx = chosen[i];

        int *copy = (int*)malloc((size_t)count * sizeof(int));
        if (copy == NULL) {
            printf("Memory allocation error!\n");
            free(source);
            return 1;
        }
        memcpy(copy, source, (size_t)count * sizeof(int));

        clock_t start = clock();
        sort_funcs[idx](copy, count);
        clock_t end = clock();
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

        strncpy(InfoTab[tabSize].nameSort, sort_names[idx], 99);
        InfoTab[tabSize].nameSort[99] = '\0';
        InfoTab[tabSize].type = (TypeOderData)typeInput;
        InfoTab[tabSize].size = count;
        InfoTab[tabSize].time = time_spent;
        tabSize++;

        printf("%s: %s, Duration: %.6f sec.\n",
               sort_names[idx],
               is_sorted(copy, count) ? "OK" : "FAILED",
               time_spent);

        free(copy);
    }

    int sortField;
    printf("\nSort table by field (1-Name, 2-Type, 3-Size, 4-Time): ");
    if (scanf("%d", &sortField) != 1 || sortField < 1 || sortField > 4) {
        sortField = 4;
    }

    SortInfoTab(InfoTab, oderIX, tabSize, sortField);

    printf("\n================ INFORMATION TABLE ================\n");
    printf("%-20s %-10s %-8s %-12s\n", "Sort name", "Type", "Size", "Time (sec)");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < tabSize; i++) {
        int k = oderIX[i];
        printf("%-20s %-10d %-8d %-12.6f\n",
               InfoTab[k].nameSort,
               (int)InfoTab[k].type,
               InfoTab[k].size,
               InfoTab[k].time);
    }
    printf("===================================================\n");

    free(source);
    return 0;
}