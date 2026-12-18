#ifndef PYRAMID_HPP
#define PYRAMID_HPP

#include <string>
#include <vector>

class Pyramid
{
private:

    std::vector<int> m_data;

    void tryUp(size_t idx);
    void shiftDown(size_t idx);
    
    public:
    
    explicit Pyramid(std::initializer_list<int> list);
    ~Pyramid();
    
    std::string toString(size_t idx) const;
    bool isValid(size_t idx) const;
    size_t leftIndex(size_t idx) const;
    size_t rightIndex(size_t idx) const;
    size_t parentIndex(size_t childIdx) const;
    size_t getHeight(size_t idx) const;

    size_t size() const;
    int root() const;
    std::vector<int> data() const;
    std::vector<int> getSorted();

    void print() const;
    void append(int value);
    int extract();
    void set(size_t idx, int value);

    int operator[] (size_t  idx) const;

};

#endif