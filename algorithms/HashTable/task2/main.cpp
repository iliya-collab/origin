#include <string>
#include <iostream>
#include <cstdint>

std::size_t n = 0;
std::size_t p = 0;

std::size_t real_string_hash(const std::string& key)
{
    std::size_t hash = 0;
    std::size_t mult = 1;
    for (unsigned char c : key)
    {
        hash = (hash + mult * c) % n;
        mult = (mult * p) % n;
    }
    return hash;
}


int main() 
{
    std::cout << "Input n: ";
    std::cin >> n;

    std::cout << "Input p: ";
    std::cin >> p;

    std::string cmd;
    bool exit = false;
    do
    {
        std::cout << "Your string: ";
        std::cin >> cmd;

        exit = cmd == "exit";
        auto hash = real_string_hash(cmd);
        std::cout << "Hash: " << hash << std::endl;

    } while (!exit);
    

    return 0;
}