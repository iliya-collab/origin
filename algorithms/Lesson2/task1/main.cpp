#include <iostream>

int fib(int n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;

    return fib(n-2) + fib(n-1);
}

int main()
{
    std::cout << "fib(0) = " << fib(0) << std::endl;
    std::cout << "fib(1) = " << fib(1) << std::endl;
    std::cout << "fib(2) = " << fib(2) << std::endl;
    std::cout << "fib(3) = " << fib(3) << std::endl;
    std::cout << "fib(4) = " << fib(4) << std::endl;
    std::cout << "fib(5) = " << fib(5) << std::endl;
    return EXIT_SUCCESS;
}