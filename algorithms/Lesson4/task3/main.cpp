#include <iostream>
#include <algorithm>
#include <stdexcept>

class dynamic_array
{
private:

    size_t m_size{0};
    size_t m_capacity{0};
    int* m_data = nullptr;

public:

    dynamic_array(const dynamic_array&) = delete;
    dynamic_array(dynamic_array&&) = delete;

    dynamic_array& operator=(const dynamic_array&) = delete;
    dynamic_array& operator=(dynamic_array&&) = delete; 

    explicit dynamic_array(size_t capacity = 0, size_t size = 0) 
        : m_size(size), m_capacity(capacity) 
    {
        if (size > capacity)
            throw std::invalid_argument("The size cannot exceed the capacity");
            
        m_data = new int[capacity];
    }

    ~dynamic_array()
    {
        free();
    }

    int& operator[](size_t index)
    {
        return m_data[index];
    }

    const int& operator[](size_t index) const
    {
        return m_data[index];
    }

    int& at(size_t index)
    {
        if (index >= m_size) 
            throw std::out_of_range("Index out of range");

        return m_data[index];
    }

    void clear()
    {
        m_size = 0;
    }

    void free()
    {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0; 
        m_capacity = 0;
    }

    size_t size() const 
    {
        return m_size;
    }

    size_t capacity() const 
    {
        return m_capacity;
    }

    void resize(size_t newSize, int defaultValue = 0)
    {
        if (newSize > m_capacity)
        {
            size_t newCapacity = std::max(newSize, m_capacity*2);
            reserve(newCapacity);
        }

        if (newSize > m_size)
        {
            std::fill(m_data + m_size, m_data + newSize, defaultValue);
        }

        m_size = newSize;
    }

    void reserve(size_t newCapacity)
    {
        if (m_capacity >= newCapacity)
            return;

        int* newData = new int[newCapacity];
        
        if (m_data != nullptr)
        {
            std::copy(m_data, m_data + m_size, newData);
            delete[] m_data;
        }
        
        m_data = newData;
        m_capacity = newCapacity;
    }

    void print() const noexcept
    {
        if (!m_data)
            return;

        for (size_t i = 0; i < m_capacity; ++i)
        {
            if (i < m_size)
                std::cout << m_data[i] << ' ';
            else 
                std::cout << '_' << ' ';
        }
    }

    void append(int value)
    {
        if (m_size == m_capacity)
        {
            size_t newCapacity = (m_capacity == 0) ? 1 : 2 * m_capacity;
            int* newData = new int[newCapacity];
            
            if (m_data != nullptr)
            {
                std::copy(m_data, m_data + m_size, newData);
                delete[] m_data;
            }
            
            m_data = newData;
            m_capacity = newCapacity;
        }

        m_data[m_size] = value;
        ++m_size;
    }

    void remove(size_t index)
    {
        if (index >= m_size)
            throw std::out_of_range("Index out of range");

        if (m_size - 1 > m_capacity / 3)
        {
            std::copy(m_data + index + 1, m_data + m_size, m_data + index);
            m_size--;
        }
        else
        {
            size_t newCapacity = m_capacity / 3;

            if (newCapacity == 0)
            {
                free();
                return;
            }

            int* newData = new int[newCapacity];
            
            std::copy(m_data, m_data + index, newData);
            std::copy(m_data + index + 1, m_data + m_size, newData + index);
            
            delete[] m_data;
            m_data = newData;
            m_capacity = newCapacity;
            m_size--;
        }
    }

};

int main()
{
    int size = 0;
    int capacity = 0;

    std::cout << "Enter the capacity: ";
    std::cin >> capacity;

    std::cout << "Enter the size: ";
    std::cin >> size;

    dynamic_array arr(capacity, size);

    for (int i = 0; i < size; ++i)
    {
        std::cout << "Enter the arr[" << i << "]: ";
        std::cin >> arr[i];
    }

    std::cout << "Source array: ";
    arr.print();
    std::cout << std::endl;

    std::cout << "size: " << arr.size() << ", capacity: " << arr.capacity() << std::endl;

    std::string asw;
    bool isExit = false;
    do
    {
        std::cout << "Do you want remove first value from array? ";
        std::cin >> asw;

        isExit = (asw != "yes") || (arr.size() == 0);
        if (!isExit)
        {
            arr.remove(0);
            std::cout << "size: " << arr.size() << ", capacity: " << arr.capacity() << std::endl;
            std::cout << "Array: ";
            arr.print();
            std::cout << std::endl;
        }

    } while (!isExit);
    
    if (arr.size() > 0)
    {
        std::cout << "Your array: ";
        arr.print();
    }
    else
        std::cout << "Your array is empty!";

    std::cout << std::endl;
    
    return EXIT_SUCCESS;
}