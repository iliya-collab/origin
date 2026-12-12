#include <iostream>

void print_dynamic_array(int* arr, int size, int capacity)
{
    if (!arr)
        return;

    for (int i = 0; i < capacity; ++i)
    {
        if (i < size)
            std::cout << arr[i] << ' ';
        else 
            std::cout << '_' << ' ';
    }
}

int main()
{
    int size = 0;
    int capacity = 0;

    std::cout << "Enter the capacity: ";
    std::cin >> capacity;

    std::cout << "Enter the size: ";
    std::cin >> size;

    if (size > capacity)
    {
        std::cerr << "Error! The size cannot exceed the capacity";
        return EXIT_FAILURE;
    }

    int* arr = new int[size];

    for (int i = 0; i < size; ++i)
    {
        std::cout << "Enter the arr[" << i << "]: ";
        std::cin >> arr[i];
    }

    std::cout << "Dynamic array: ";
    print_dynamic_array(arr, size, capacity);

    std::cout << std::endl;

    delete[] arr;

    return EXIT_SUCCESS;
}