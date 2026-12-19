#include <string>
#include <iostream>
#include <cstdint>
#include <optional>
#include <cmath>

constexpr std::size_t p = 53;

std::size_t hash(std::string_view key)
{
    std::size_t hash = 0;
    std::size_t mult = 1;
    for (unsigned char c : key)
    {
        hash += mult * c;
        mult *= p;
    }
    return hash;
}

std::optional<std::size_t> find_substring_light_rabin_karp(std::string_view source, std::string_view substring)
{
    const auto k = substring.size();
    const auto len = source.size();

    if (k == 0 || k > len)
        return std::nullopt;
    
    std::size_t subHash = hash(substring);
    std::size_t currentHash = hash(source.substr(0, k));
    
    std::size_t pow = std::pow(p, k - 1);

    for (int i = 0; i + k <= len; ++i)
    {
        
        if (i > 0)
        {
            currentHash -= static_cast<uint8_t>(source[i-1]);
            currentHash /= p;
            currentHash += static_cast<uint8_t>(source[i+k-1]) * pow;
        }
        
        if (currentHash == subHash)
        {
            bool isSame = true;

            for (int j = 0; j < k; ++j)
            {
                if (source[i+j] != substring[j])
                {
                    isSame = false;
                    break;
                }
            }

            if (isSame)
            {
                return i;
            }
        }

    }

    return std::nullopt;
}

int main() 
{
    std::string source;
    std::cout << "Input source string: ";
    std::getline(std::cin, source);
    

    std::string cmd;
    bool exit = false;
    while (!exit)
    {
        std::cout << "Your string: ";
        if (!std::getline(std::cin, cmd) || cmd == "exit")
        {
            exit = true;
        }

        auto idx = find_substring_light_rabin_karp(source, cmd);
        if (idx.has_value())
            std::cout << "Found by index: " << *idx << std::endl;
        else
            std::cout << "Not found" << std::endl;

    }
    

    return 0;
}
