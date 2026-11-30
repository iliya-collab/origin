#include <iostream>

int binary_search(int* arr, int sz, int target)
{
    int left = 0;
    int right = sz - 1;
    int mid = 0;

    while (left <= right)
    {
        mid = left + (right - left) / 2;
        if (arr[mid] == target)
        {
            left = mid + 1;
        }
        else if (arr[mid] < target)
        {
            left = mid + 1;
        }
        else if (arr[mid] > target)
        {
            right = mid - 1;
        }
    }
    
    return mid;
}

int main()
{
    const int kSize = 9;
    int arr[kSize] = { 14, 16, 19, 32, 32, 32, 56, 69, 72 };

    int trg = 0;
    std::cout << "Enter a starting point: ";
    std::cin >> trg;
    int idx = binary_search(arr, kSize, trg);
    std::cout << "The number of elements in the array is greater than " << trg << ": " << kSize - idx - 1 << std::endl;

    return EXIT_SUCCESS;
}