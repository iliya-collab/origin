#include <iostream>
#include <string>
#include "Pyramid.hpp"

int main()
{
    std::vector<int> arr { 16, 11, 9, 10, 5, 6, 8, 1, 2, 4 };
    
    std::cout << "Source array: ";
    for (auto i : arr)
        std::cout << i << ' ';
    std::cout << std::endl;

    Pyramid p({ 16, 11, 9, 10, 5, 6, 8, 1, 2, 4 });
    std::cout << "Pyramid:" << std::endl;
    p.print(); 

    int pos = 0;
    std::string cmd;
    bool isExit = false;

    while (!isExit)
    {
        std::cout << "You are here: " << p.toString(pos) << std::endl;
        
        std::cout << "Enter command: ";
        std::cin >> cmd;

        if (cmd == "exit")
        {
            isExit = true;
        }
        else if (cmd == "right")
        {
            auto idx = p.rightIndex(pos);
            if (p.isValid(idx))
            {
                pos = idx;
                std::cout << "OK\n";
            }
            else
            {
                std::cout << "Error! Right child is missing\n";
            }
        }
        else if (cmd == "left")
        {
            auto idx = p.leftIndex(pos);
            if (p.isValid(idx))
            {
                pos = idx;
                std::cout << "OK\n";
            }
            else
            {
                std::cout << "Error! Left child is missing\n";
            }
        }
        else if (cmd == "up")
        {
            auto idx = p.parentIndex(pos);
            if (idx != pos)
            {
                pos = idx;
                std::cout << "OK\n";
            }
            else
            {
                std::cout << "Error! Parent is missing\n";
            }
        }
    }

    return EXIT_SUCCESS;
}