#include <iostream>
#include <vector>

int fib(int n)
{
    static std::vector<int> idxToFib = {0, 1};

    if (n < idxToFib.size() && idxToFib[n] != -1)
    {
        return idxToFib[n];
    }

    if (idxToFib.size() <= n)
    {
        idxToFib.resize(n + 1, -1);
    }

    idxToFib[n] = fib(n - 2) + fib(n - 1);
    return idxToFib[n];
}



int main()
{
    std::cout << fib(10) << std::endl;
    std::cout << "fib(0) = " << fib(0) << std::endl;
    std::cout << "fib(1) = " << fib(1) << std::endl;
    std::cout << "fib(2) = " << fib(2) << std::endl;
    std::cout << "fib(3) = " << fib(3) << std::endl;
    std::cout << "fib(4) = " << fib(4) << std::endl;
    std::cout << "fib(5) = " << fib(5) << std::endl;
    return EXIT_SUCCESS;
}