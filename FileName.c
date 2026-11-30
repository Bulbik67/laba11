#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define N 10
#define M 100


double modify_element(double val);
double average(double* arr, int size);
double function_value(double x);
double sum_by_sign(double* arr, int size, int is_positive, int* count);
void print_table(double* original, double* modified, int size);

int main()
{
    setlocale(LC_ALL, "Rus");

    double arrA[N], arrB[N], temp, avg;
    double y[M], x_start = 0.1, x_end = 2.1, step, sum_pos, sum_neg;
    int i, count_pos, count_neg;

  
    printf("=== Задание 1 ===\n");
    printf("Введите %d вещественных чисел:\n", N);

    for (i = 0; i < N; i++)
    {
        printf("Элемент [%d]: ", i + 1);
        scanf("%lf", &temp);
        arrA[i] = temp;
    }

    
    for (i = 0; i < N; i++)
        arrB[i] = modify_element(arrA[i]);

    
    print_table(arrA, arrB, N);

    
    avg = average(arrA, N);
    printf("Среднее арифметическое элементов массива: %.3f\n", avg);

    printf("\n Задание 2 \n");
    step = (x_end - x_start) / (M - 1);

    for (i = 0; i < M; i++)
    {
        double x = x_start + i * step;
        y[i] = function_value(x);
    }

 
    sum_pos = sum_by_sign(y, M, 1, &count_pos);
    sum_neg = sum_by_sign(y, M, 0, &count_neg);

    printf("Имя массива: y\n");
    printf("Накопленная сумма положительных: %.4lf\n", sum_pos);
    printf("Накопленная сумма отрицательных: %.4lf\n", sum_neg);
    printf("Количество положительных элементов: %d\n", count_pos);
    printf("Количество отрицательных элементов: %d\n", count_neg);

    if (count_pos > 0)
        printf("Среднее значение положительных элементов: %.4lf\n", sum_pos / count_pos);
    else
        printf("Положительных элементов нет.\n");

    return 0;
}


double modify_element(double val)
{
    return 2.0 * val;
}


double average(double* arr, int size)
{
    double sum = 0.0;
    for (int i = 0; i < size; i++)
        sum += arr[i];
    return sum / size;
}


double function_value(double x)
{
    return x * x + sin(5.0 * x);
}


double sum_by_sign(double* arr, int size, int is_positive, int* count)
{
    double sum = 0.0;
    *count = 0;
    for (int i = 0; i < size; i++)
    {
        if (is_positive && arr[i] > 0)
        {
            sum += arr[i];
            (*count)++;
        }
        else if (!is_positive && arr[i] < 0)
        {
            sum += arr[i];
            (*count)++;
        }
    }
    return sum;
}


void print_table(double* original, double* modified, int size)
{
    printf("\n| %-7s | %-18s | %-14s |\n", "индекс", "исходное значение", "новое значение");
    printf("|---------|--------------------|----------------|\n");
    for (int i = 0; i < size; i++)
    {
        printf("| %7d | %18.2f | %14.2f |\n", i, original[i], modified[i]);
    }
}