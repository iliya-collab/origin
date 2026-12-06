#include <iostream>
#include <vector>
#include <cmath>

int partition(int* arr, int l, int r)
{
    int v = arr[(l+r)/2];
    int i = l;
    int j = r;
    while (i <= j)
    {
        while (arr[i] < v)
            i++;
        while (arr[j] > v)
            j--;
        if (i >= j)
            break;
        std::swap(arr[i++], arr[j--]);
    }
    return j;
}

void quick_sort_r(int* arr, int l, int r)
{
    if (l < r)
    {
        int q = partition(arr, l, r);
        quick_sort_r(arr, l, q);
        quick_sort_r(arr, q+1, r);
    }
}

void quick_sort(int* arr, int size)
{
    quick_sort_r(arr, 0, size-1);
}

void print_array(const int* arr, int size)
{
    for (int i = 0; i < size; ++i)
        std::cout << arr[i] << ' ';
}

int main()
{

    std::vector arr1 { 3, 43, 38, 29, 18, 72, 57, 61, 2, 33 };
    std::cout << "Before: ";
    print_array(arr1.data(), arr1.size());
    quick_sort(arr1.data(), arr1.size());
    std::cout << "\nAfter: ";
    print_array(arr1.data(), arr1.size());

    std::cout << "\n------------------------------\n";

    std::vector arr2 { 88, 91, 87, 59, 53, 49, 29, 16, 4, 27, 28, 89, 2, 25, 74 };
    std::cout << "Before: ";
    print_array(arr2.data(), arr2.size());
    quick_sort(arr2.data(), arr2.size());
    std::cout << "\nAfter: ";
    print_array(arr2.data(), arr2.size());

    std::cout << "\n------------------------------\n";

    std::vector arr3 { 24, 66, 20, 79, 30, 16, 19, 62, 94, 59, 0, 7, 59, 90, 84, 60, 95, 62 };
    std::cout << "Before: ";
    print_array(arr3.data(), arr3.size());
    quick_sort(arr3.data(), arr3.size());
    std::cout << "\nAfter: ";
    print_array(arr3.data(), arr3.size());

    std::cout << std::endl;


    return EXIT_SUCCESS;
}