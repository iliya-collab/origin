#include <string>
#include <iostream>
#include <cstdint>

std::size_t simple_string_hash(const std::string& key) 
{
    std::size_t sm = 0;
    for (const auto& ch : key)
        sm += static_cast<uint8_t>(ch);
    return sm;
}

int main() 
{
    std::string cmd;
    bool exit = false;
    do
    {
        std::cout << "Your string: ";
        std::cin >> cmd;

        exit = cmd == "exit";
        auto hash = simple_string_hash(cmd);
        std::cout << "Hash: " << hash << std::endl;

    } while (!exit);
    

    return 0;
}