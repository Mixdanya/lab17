#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>

int* full_array(int* ptrarr, int n);
int put_array(int* ptrarr, int n);
void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);
void sort_comb(int* ptrarr, int n, double shrink);
int task1();
int task2();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));
    task1();
    task2();
    dz();
    return 0;
}

int* full_array(int* ptrarr, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        ptrarr[i] = rand() % 1000;
    }
    return ptrarr;
}

int put_array(int* ptrarr, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return n;
}

void sort_bubble(int* ptrarr, int n)
{
    int i, j, tmp;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
            }
        }
    }
}

void sort_kokteil(int* ptrarr, int n)
{
    int left = 0, right = n - 1, swapped = 1, i, tmp;
    while (left < right && swapped)
    {
        swapped = 0;
        for (i = left; i < right; i++)
        {
            if (ptrarr[i] > ptrarr[i + 1])
            {
                tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
                swapped = 1;
            }
        }
        right--;
        for (i = right; i > left; i--)
        {
            if (ptrarr[i - 1] > ptrarr[i])
            {
                tmp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = tmp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n)
{
    int i, j, min_idx, tmp;
    for (i = 0; i < n - 1; i++)
    {
        min_idx = i;
        for (j = i + 1; j < n; j++)
        {
            if (ptrarr[j] < ptrarr[min_idx])
                min_idx = j;
        }
        if (min_idx != i)
        {
            tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = tmp;
        }
    }
}

void sort_insert(int* ptrarr, int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
    {
        key = ptrarr[i];
        j = i - 1;
        while (j >= 0 && ptrarr[j] > key)
        {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;
    }
}

void sort_comb(int* ptrarr, int n, double shrink)
{
    int gap = n, swapped = 1, i, tmp;
    while (gap > 1 || swapped)
    {
        gap = (int)(gap / shrink);
        if (gap < 1) gap = 1;
        swapped = 0;
        for (i = 0; i + gap < n; i++)
        {
            if (ptrarr[i] > ptrarr[i + gap])
            {
                tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + gap];
                ptrarr[i + gap] = tmp;
                swapped = 1;
            }
        }
    }
}

int task1()
{
    int src[10], buf[10];
    printf("\nЗадание 1\n");
    full_array(src, 10);
    printf("Исходный массив: ");
    put_array(src, 10);

    memcpy(buf, src, sizeof(src));
    sort_bubble(buf, 10);
    printf("Пузырьковая:     ");
    put_array(buf, 10);

    memcpy(buf, src, sizeof(src));
    sort_kokteil(buf, 10);
    printf("Шейкерная:       ");
    put_array(buf, 10);

    memcpy(buf, src, sizeof(src));
    sort_select(buf, 10);
    printf("Выбором:         ");
    put_array(buf, 10);

    memcpy(buf, src, sizeof(src));
    sort_insert(buf, 10);
    printf("Вставками:       ");
    put_array(buf, 10);
    return 0;
}

int task2()
{
    int size;
    int* base;
    int* work;
    clock_t t;
    double elapsed;
    printf("\nЗадание 2\n");
    printf("Введите размер массива для замера времени > ");
    if (scanf("%d", &size) != 1 || size <= 0)
    {
        printf("Неверный размер.\n");
        return 0;
    }
    base = (int*)malloc((size_t)size * sizeof(int));
    work = (int*)malloc((size_t)size * sizeof(int));
    if (base == NULL || work == NULL)
    {
        free(base);
        free(work);
        return -1;
    }
    full_array(base, size);

    memcpy(work, base, (size_t)size * sizeof(int));
    t = clock();
    sort_bubble(work, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("sort_bubble:  %.6lf сек\n", elapsed);

    memcpy(work, base, (size_t)size * sizeof(int));
    t = clock();
    sort_kokteil(work, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("sort_kokteil: %.6lf сек\n", elapsed);

    memcpy(work, base, (size_t)size * sizeof(int));
    t = clock();
    sort_select(work, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("sort_select:  %.6lf сек\n", elapsed);

    memcpy(work, base, (size_t)size * sizeof(int));
    t = clock();
    sort_insert(work, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("sort_insert:  %.6lf сек\n", elapsed);

    free(base);
    free(work);
    return 0;
}

int dz()
{
    int size = 5000;
    double factors[4] = { 1.15, 1.247, 1.5, 2.0 };
    int* base;
    int* work;
    int i;
    clock_t t;
    double elapsed;
    printf("\nЗадание 3 / ДЗ (вариант 20 mod 5 = 5: сортировка расческой)\n");
    base = (int*)malloc((size_t)size * sizeof(int));
    work = (int*)malloc((size_t)size * sizeof(int));
    if (base == NULL || work == NULL)
    {
        free(base);
        free(work);
        return -1;
    }
    full_array(base, size);
    for (i = 0; i < 4; i++)
    {
        memcpy(work, base, (size_t)size * sizeof(int));
        t = clock();
        sort_comb(work, size, factors[i]);
        elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        printf("Размер %d, коэффициент шага %.3lf: %.6lf сек\n", size, factors[i], elapsed);
    }
    free(base);
    free(work);
    return 0;
}
