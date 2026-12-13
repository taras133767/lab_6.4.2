// Lab_06_4_rec.cpp
// Лабораторна робота № 6.4
// Опрацювання та впорядкування одновимірних динамічних масивів
// (рекурсивний спосіб)
// Варіант 1

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void   Create(double* a, const int size, const double Low, const double High, const int i);
void   Print(const double* a, const int size, const int i);
double SumNegative(const double* a, const int size, const int i);
int    MaxIndex(const double* a, const int size, const int i);
int    MinIndex(const double* a, const int size, const int i);
double Product(const double* a, const int from, const int to);
void   Swap(double& x, double& y);
int    MinIndexEven(const double* a, const int size, const int i);
void   SortEven(double* a, const int size, const int i);

int main()
{
    srand((unsigned)time(NULL));

    int n;
    cout << "n = "; cin >> n;

    double* a = new double[n];          // динамічний масив

    Create(a, n, -10, 10, 0);
    cout << "a  = "; Print(a, n, 0);

    // 1.1. сума від'ємних елементів
    cout << "Sum of negatives = " << fixed << setprecision(2)
        << SumNegative(a, n, 0) << endl;

    // 1.2. добуток елементів між максимальним і мінімальним
    int imax = MaxIndex(a, n, 0);
    int imin = MinIndex(a, n, 0);
    int from = (imax < imin ? imax : imin) + 1;
    int to = (imax < imin ? imin : imax) - 1;
    cout << "max: a[" << imax << "] = " << a[imax]
        << ", min: a[" << imin << "] = " << a[imin] << endl;
    if (from <= to)
        cout << "Product between max and min = " << Product(a, from, to) << endl;
    else
        cout << "There are no elements between max and min" << endl;

    // 2. впорядкування елементів з парними індексами за зростанням
    SortEven(a, n, 0);
    cout << "a' = "; Print(a, n, 0);

    delete[] a;
    return 0;
}

// заповнення масиву випадковими дійсними числами з діапазону [Low; High]
void Create(double* a, const int size, const double Low, const double High, const int i)
{
    if (i < size)
    {
        a[i] = Low + (High - Low) * rand() / RAND_MAX;
        Create(a, size, Low, High, i + 1);
    }
}

// виведення масиву в один рядок
void Print(const double* a, const int size, const int i)
{
    if (i < size)
    {
        cout << fixed << setprecision(2) << setw(8) << a[i];
        Print(a, size, i + 1);
    }
    else
        cout << endl;
}

// сума від'ємних елементів a[i], ..., a[size-1]
double SumNegative(const double* a, const int size, const int i)
{
    if (i < size)
        return (a[i] < 0 ? a[i] : 0) + SumNegative(a, size, i + 1);
    else
        return 0;
}

// індекс першого максимального елемента серед a[i], ..., a[size-1]
int MaxIndex(const double* a, const int size, const int i)
{
    if (i == size - 1)
        return i;
    int j = MaxIndex(a, size, i + 1);
    return a[i] >= a[j] ? i : j;
}

// індекс першого мінімального елемента серед a[i], ..., a[size-1]
int MinIndex(const double* a, const int size, const int i)
{
    if (i == size - 1)
        return i;
    int j = MinIndex(a, size, i + 1);
    return a[i] <= a[j] ? i : j;
}

// добуток елементів a[from], ..., a[to] (для порожнього проміжку = 1)
double Product(const double* a, const int from, const int to)
{
    if (from > to)
        return 1;
    else
        return a[from] * Product(a, from + 1, to);
}

// обмін значень двох змінних
void Swap(double& x, double& y)
{
    double t = x;
    x = y;
    y = t;
}

// індекс найменшого елемента серед a[i], a[i+2], a[i+4], ...
int MinIndexEven(const double* a, const int size, const int i)
{
    if (i + 2 >= size)
        return i;
    int j = MinIndexEven(a, size, i + 2);
    return a[i] <= a[j] ? i : j;
}

// впорядкування за зростанням елементів з парними індексами
// (елементи з непарними індексами залишаються на своїх місцях)
void SortEven(double* a, const int size, const int i)
{
    if (i < size)
    {
        Swap(a[i], a[MinIndexEven(a, size, i)]);
        SortEven(a, size, i + 2);
    }
}
