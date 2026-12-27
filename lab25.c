#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define K 10
#define N 1000
#define R 50

int rand10(int mmax);
double rand_double(double dmin, double dmax);
int* rand10_mas(int n, int mmax);
double* rand_double_mas(int n, double dm);
int func_kosti();
int func_chastota(int* array, int n, int* counter);
int func_interval(double a, double b, int n, int* counter);
int max_index(int* counter, int n);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    int m, k, n, i, j, x, igrok, komp, nmax, mmax;
    int counter[K + 1] = { 0 }, counter2[K] = { 0 };
    int* mas1;
    int* mas2;
    double* mas3;
    double a, b, dm;

    printf("Задание 1\n");
    m = 1 + rand() % 10;
    printf("Угадайте число от 1 до 10: ");
    scanf("%d", &k);
    if (k == m) printf("Вы угадали!\n");
    else printf("Не угадали, было число %d\n", m);

    printf("\nИгра в кости\n");
    igrok = func_kosti();
    komp = func_kosti();
    printf("У вас %d, у компьютера %d\n", igrok, komp);
    if (igrok > komp) printf("Вы выиграли\n");
    else if (igrok < komp) printf("Выиграл компьютер\n");
    else printf("Ничья\n");

    printf("\nЗадание 2\n");
    printf("Введите n, mmax, dm: ");
    scanf("%d%d%lf", &n, &mmax, &dm);
    if (n < 1 || mmax < 1)
    {
        printf("Ошибка: n и mmax от 1\n");
        return 0;
    }
    printf("Целое число от 1 до %d: %d\n", mmax, rand10(mmax));
    printf("Вещественное от 0 до %.2lf: %.3lf\n", dm, rand_double(0, dm));
    mas1 = rand10_mas(n, mmax);
    mas2 = rand10_mas(n, mmax);
    mas3 = rand_double_mas(n, dm);
    if (mas1 != NULL && mas2 != NULL && mas3 != NULL)
    {
        printf("Первая последовательность:\n");
        for (i = 0; i < n; i++)
            printf("%d ", mas1[i]);
        printf("\nВторая последовательность:\n");
        for (i = 0; i < n; i++)
            printf("%d ", mas2[i]);
        printf("\nВещественные числа:\n");
        for (i = 0; i < n; i++)
            printf("%.3lf ", mas3[i]);
        printf("\n");
    }
    free(mas1);
    free(mas2);
    free(mas3);

    printf("\nЗадание 3\n");
    mas1 = rand10_mas(N, K);
    if (mas1 == NULL)
    {
        puts("error");
        return -1;
    }
    func_chastota(mas1, N, counter);
    free(mas1);
    nmax = max_index(counter, K + 1);
    for (i = 1; i <= K; i++)
    {
        x = counter[i] * R / counter[nmax];
        printf("%2d (%3d) ", i, counter[i]);
        for (j = 0; j < x; j++)
            printf("*");
        printf("\n");
    }

    printf("\nВведите интервал a и b: ");
    scanf("%lf%lf", &a, &b);
    if (a >= b) printf("Ошибка: a должно быть меньше b\n");
    else
    {
        func_interval(a, b, N, counter2);
        nmax = max_index(counter2, K);
        for (i = 0; i < K; i++)
        {
            x = counter2[i] * R / counter2[nmax];
            printf("от %8.2lf до %8.2lf (%3d) ", a + i * (b - a) / K, a + (i + 1) * (b - a) / K, counter2[i]);
            for (j = 0; j < x; j++)
                printf("*");
            printf("\n");
        }
    }

    return 0;
}

int rand10(int mmax)
{
    return 1 + rand() % mmax;
}

double rand_double(double dmin, double dmax)
{
    return dmin + (dmax - dmin) * rand() / RAND_MAX;
}

int* rand10_mas(int n, int mmax)
{
    int* mas;
    int i;
    mas = (int*)malloc(n * sizeof(int));
    if (mas != NULL)
        for (i = 0; i < n; i++)
            mas[i] = rand10(mmax);
    return mas;
}

double* rand_double_mas(int n, double dm)
{
    double* mas;
    int i;
    mas = (double*)malloc(n * sizeof(double));
    if (mas != NULL)
        for (i = 0; i < n; i++)
            mas[i] = rand_double(-dm, dm);
    return mas;
}

int func_kosti()
{
    int k1, k2;
    k1 = rand10(6);
    k2 = rand10(6);
    return k1 + k2;
}

int func_chastota(int* array, int n, int* counter)
{
    int i;
    for (i = 0; i < n; i++)
        counter[array[i]]++;
    return n;
}

int func_interval(double a, double b, int n, int* counter)
{
    int i, k;
    double x;
    for (i = 0; i < n; i++)
    {
        x = rand_double(a, b);
        k = (int)((x - a) / (b - a) * K);
        if (k == K) k = K - 1;
        counter[k]++;
    }
    return n;
}

int max_index(int* counter, int n)
{
    int i, nmax = 0;
    for (i = 1; i < n; i++)
        if (counter[i] > counter[nmax])
            nmax = i;
    return nmax;
}
