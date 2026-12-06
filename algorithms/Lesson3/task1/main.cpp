#include <iostream>
#include <vector>
#include <cmath>

void merge(int* arr, int left, int mid, int right)
{
    int it1 = 0;
    int it2 = 0;
    std::vector<int> result;
    result.resize(right - left);

    while (left + it1 < mid && mid + it2 < right)
    {
        if (arr[left + it1] < arr[mid + it2])
        {
            result[it1 + it2] = arr[left + it1];
            it1++;
        }
        else    
        {
            result[it1 + it2] = arr[mid + it2];
            it2++;
        }
    }

    while (left + it1 < mid)
    {
        result[it1 + it2] = arr[left + it1];
        it1++;
    }

    while (mid + it2 < right)
    {
        result[it1 + it2] = arr[mid + it2];
        it2++;
    }

    for (int i = 0; i < it1 + it2; i++)
    {
        arr[left + i] = result[i];
    }
}

void merge_sort(int* arr, int size)
{
    for (int i = 1; i < size; i *= 2)
    {
        for (int j = 0; j < size - i; j += 2*i)
        {
            merge(arr, j, j+i, std::min(j + 2*i, size));
        }
    }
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
    merge_sort(arr1.data(), arr1.size());
    std::cout << "\nAfter: ";
    print_array(arr1.data(), arr1.size());

    std::cout << "\n------------------------------\n";

    std::vector arr2 { 88, 91, 87, 59, 53, 49, 29, 16, 4, 27, 28, 89, 2, 25, 74 };
    std::cout << "Before: ";
    print_array(arr2.data(), arr2.size());
    merge_sort(arr2.data(), arr2.size());
    std::cout << "\nAfter: ";
    print_array(arr2.data(), arr2.size());

    std::cout << "\n------------------------------\n";

    std::vector arr3 { 24, 66, 20, 79, 30, 16, 19, 62, 94, 59, 0, 7, 59, 90, 84, 60, 95, 62 };
    std::cout << "Before: ";
    print_array(arr3.data(), arr3.size());
    merge_sort(arr3.data(), arr3.size());
    std::cout << "\nAfter: ";
    print_array(arr3.data(), arr3.size());

    std::cout << std::endl;

    return EXIT_SUCCESS;
}