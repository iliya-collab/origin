#include "Pyramid.hpp"
#include <iostream>
#include <format>
#include <bit>

Pyramid::Pyramid(std::initializer_list<int> list)
    : m_data(list)
{
    if (!m_data.empty())
    {
        for (size_t i = m_data.size() / 2; i-- > 0;)
            shiftDown(i);
    }
}

Pyramid::~Pyramid() = default;

size_t Pyramid::size() const
{
    return m_data.size();
}

bool Pyramid::isValid(size_t idx) const
{
    return idx < m_data.size();
}

size_t Pyramid::leftIndex(size_t idx) const
{
    return 2 * idx + 1;
}

size_t Pyramid::rightIndex(size_t idx) const
{
    return 2 * idx + 2;
}

size_t Pyramid::parentIndex(size_t childIdx) const
{
    return (childIdx - 1) / 2;
}

int Pyramid::root() const
{
    if (m_data.empty())
        throw std::out_of_range("Pyramid is empty");
        
    return m_data[0];
}

std::vector<int> Pyramid::data() const
{
    return m_data;
}

std::vector<int> Pyramid::getSorted()
{
    std::vector<int> sorted;
    sorted.reserve(m_data.size());

    while (!m_data.empty())
    {
        sorted.push_back(extract());
    }

    return sorted;
}

size_t Pyramid::getHeight(size_t idx) const
{
    return std::bit_width(idx + 1) - 1;
}

void Pyramid::tryUp(size_t idx)
{
    if (idx == 0)
        return;

    size_t parentIdx = parentIndex(idx);
    int parent = m_data[parentIdx];

    if (parent > m_data[idx])
    {
        std::swap(m_data[parentIdx], m_data[idx]);
        tryUp(parentIdx);
    }
}

void Pyramid::shiftDown(size_t idx)
{
    size_t leftIdx = leftIndex(idx);
    
    if (!isValid(leftIdx))
        return;
    
    size_t rightIdx = rightIndex(idx);
    size_t minChild = leftIdx;

    if (isValid(rightIdx) && m_data[leftIdx] > m_data[rightIdx])
        minChild = rightIdx;

    if (m_data[idx] > m_data[minChild])
    {
        std::swap(m_data[idx], m_data[minChild]);
        shiftDown(minChild);
    }
}

std::string Pyramid::toString(size_t idx) const
{
    if (idx == 0)
        return std::format("{} root {}", 0, m_data[0]);

    size_t parentIdx = parentIndex(idx);
    size_t childIdx;

    childIdx = leftIndex(parentIdx);
    if (isValid(childIdx) && childIdx == idx)
        return std::format("{} left({}) {}", getHeight(childIdx), m_data[parentIdx], m_data[childIdx]);

    childIdx = rightIndex(parentIdx);
    if (isValid(childIdx) && childIdx == idx)
        return std::format("{} right({}) {}", getHeight(childIdx), m_data[parentIdx], m_data[childIdx]);

    return "";
}

void Pyramid::print() const
{
    const auto sz = m_data.size();
    if (sz == 0)
        return;

    for (size_t i = 0; i < sz; ++i)
        std::cout << toString(i) << std::endl;    
}

void Pyramid::append(int value)
{
    m_data.push_back(value);
    tryUp(m_data.size() - 1);
}

int Pyramid::extract()
{
    if (m_data.empty())
        throw std::out_of_range("Pyramid is empty");

    int ans = m_data[0];
    m_data[0] = m_data[m_data.size()-1];
    m_data.pop_back();

    if (!m_data.empty())
        shiftDown(0);

    return ans;
}

void Pyramid::set(size_t idx, int value)
{
    if (!isValid(idx))
        throw std::out_of_range("Index out of range");

    int oldValue = m_data[idx];
    m_data[idx] = value;

    if (value < oldValue)
        tryUp(idx);
    else if (value > oldValue)
        shiftDown(idx);
}


int Pyramid::operator[] (size_t idx) const
{
    return m_data[idx];
}
