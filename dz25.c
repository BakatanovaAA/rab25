// Вариант 2. Циклический сдвиг элементов массива влево на k позиций.
// Функция принимает адрес начала и конца массива, число k
// и возвращает преобразованный массив.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define N 100

double rand_double(double dmin, double dmax);
double* func_sdvig(double* begin, double* end, int k);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    double array[N];
    int size, k, i;

    printf("Введите размер массива и k: ");
    scanf("%d%d", &size, &k);
    if (size < 1 || size > N || k < 0)
    {
        printf("Ошибка: размер от 1 до %d, k от 0\n", N);
        return 0;
    }

    printf("Исходный массив:\n");
    for (i = 0; i < size; i++)
    {
        array[i] = rand_double(-10, 10);
        printf("%.2lf ", array[i]);
    }

    func_sdvig(array, array + size - 1, k % size);
    printf("\nМассив после сдвига влево на %d:\n", k);
    for (i = 0; i < size; i++)
        printf("%.2lf ", array[i]);
    printf("\n");

    return 0;
}

double rand_double(double dmin, double dmax)
{
    return dmin + (dmax - dmin) * rand() / RAND_MAX;
}

double* func_sdvig(double* begin, double* end, int k)
{
    double* p;
    double first;
    int i;
    for (i = 0; i < k; i++)
    {
        first = *begin;
        for (p = begin; p < end; p++)
            *p = *(p + 1);
        *end = first;
    }
    return begin;
}
