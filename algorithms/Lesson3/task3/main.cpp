#include <iostream>
#include <vector>
#include <array>

void count_sort(int* arr, int size)
{
    std::array<int, 15> nums{};
    const int offset = 10;

    for (int i = 0; i < size; ++i)
    {
        nums[arr[i] - offset]++;
    }

    int c = 0;
    for (int i = 0; i < size; ++i)
    {
       while (nums[c] == 0)
       {
            c++;
       }
       arr[i] = c + offset;
       nums[c]--;
    }
}

void print_array(const int* arr, int size)
{
    for (int i = 0; i < size; ++i)
        std::cout << arr[i] << ' ';
}

int main()
{
    std::vector arr1 { 19, 14, 22, 22, 17, 22, 13, 21, 20, 24, 18, 10, 17, 16, 17, 
                    20, 22, 11, 20, 16, 14, 13, 10, 22, 18, 14, 16, 24, 19, 17 };
    std::cout << "Before: ";
    print_array(arr1.data(), arr1.size());
    count_sort(arr1.data(), arr1.size());
    std::cout << "\nAfter: ";
    print_array(arr1.data(), arr1.size());

    std::cout << "\n------------------------------\n";

    std::vector arr2 { 16, 17, 14, 20, 22, 20, 17, 22, 16, 19, 23, 24, 20, 22, 21, 18, 14, 16, 17, 21, 
                    10, 11, 19, 23, 11, 11, 17, 17, 11, 21, 17, 11, 17, 16, 12, 11, 16, 22, 23, 16 };
    std::cout << "Before: ";
    print_array(arr2.data(), arr2.size());
    count_sort(arr2.data(), arr2.size());
    std::cout << "\nAfter: ";
    print_array(arr2.data(), arr2.size());

    std::cout << "\n------------------------------\n";

    std::vector arr3 { 21, 15, 19, 18, 23, 12, 18, 18, 19, 23, 12, 20, 15, 22, 21, 18, 19, 20, 12, 16, 20, 
                    14, 17, 13, 10, 23, 19, 14, 10, 22, 19, 12, 24, 23, 22, 15, 13, 22, 18, 18, 11, 23, 24, 17, 10 };
    std::cout << "Before: ";
    print_array(arr3.data(), arr3.size());
    count_sort(arr3.data(), arr3.size());
    std::cout << "\nAfter: ";
    print_array(arr3.data(), arr3.size());

    std::cout << std::endl;

    return EXIT_SUCCESS;
}