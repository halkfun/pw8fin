#include <stdio.h>
#include "myarrfunc.h"

#define SIZE 100

void clear_buf(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int main(void)
{
    int arr[SIZE] = {0};
    size_t idx[SIZE] = {0};
    size_t n = 0, i;
    int filled = 0, k, m, res;
    char choice;

    while (1)
    {
        printf("\na. Задать размер массива\n"
               "b. Заполнить массив\n"
               "c. Представление массива (значения, адреса)\n"
               "d. Разница между min и max в диапазоне индексов k-m\n"
               "e. Минимальное значение в диапазоне индексов k-m\n"
               "f. Индексы элементов со значением ниже введенного k\n"
               "g. Выход\n"
               "Выберите пункт: ");

        if (scanf(" %c", &choice) == EOF)
            break;
        clear_buf();

        if (choice == 'g')
            break;

        switch (choice)
        {
            case 'a':
                printf("Размер (1..%d): ", SIZE);
                res = scanf("%d", &k);
                if (res == EOF) return 0;
                clear_buf();
                if (res == 1 && k > 0 && k <= SIZE)
                {
                    n = (size_t)k;
                    filled = 0;
                }
                else
                {
                    printf("Ошибка ввода.\n");
                }
                break;

            case 'b':
                if (n == 0) { printf("Сначала задайте размер.\n"); break; }
                for (i = 0; i < n; i++)
                {
                    printf("arr[%zu] = ", i);
                    res = scanf("%d", arr + i);
                    if (res == EOF) return 0;
                    if (res != 1) { printf("Ошибка.\n"); clear_buf(); i--; }
                }
                clear_buf();
                filled = 1;
                break;

            case 'c':
                if (!filled) { printf("Массив не заполнен.\n"); break; }
                for (i = 0; i < n; i++)
                    printf("[%zu] = %d (адрес: %p)\n", i, *(arr + i), (void *)(arr + i));
                break;

            case 'e':
                if (!filled) { printf("Массив не заполнен.\n"); break; }
                printf("Введите k и m: ");
                res = scanf("%d %d", &k, &m);
                if (res == EOF) return 0;
                clear_buf();
                if (res == 2 && k >= 0 && m >= 0 &&
                    range_min_val(arr, n, (size_t)k, (size_t)m, &res) == 0)
                    printf("Минимум: %d\n", res);
                else
                    printf("Ошибка диапазона.\n");
                break;

            case 'd':
                if (!filled) { printf("Массив не заполнен.\n"); break; }
                printf("Введите k и m: ");
                res = scanf("%d %d", &k, &m);
                if (res == EOF) return 0;
                clear_buf();
                if (res == 2 && k >= 0 && m >= 0 &&
                    range_min_max_diff(arr, n, (size_t)k, (size_t)m, &res) == 0)
                    printf("Разница: %d\n", res);
                else
                    printf("Ошибка диапазона.\n");
                break;

            case 'f':
                if (!filled) { printf("Массив не заполнен.\n"); break; }
                printf("Введите k: ");
                res = scanf("%d", &k);
                if (res == EOF) return 0;
                clear_buf();
                if (res != 1) { printf("Ошибка ввода.\n"); break; }
                res = opr_indx(arr, n, k, idx);
                if (res == -1)
                    printf("Элементы не найдены.\n");
                else
                {
                    printf("Индексы: ");
                    for (i = 0; i < (size_t)res; i++)
                        printf("%zu ", *(idx + i));
                    printf("\n");
                }
                break;

            default:
                printf("Неверный пункт меню.\n");
        }
    }
    return 0;
}
