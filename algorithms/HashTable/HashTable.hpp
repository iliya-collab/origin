#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

#include <vector>
#include <list>

template<typename Key, typename Value, typename Hash = std::hash<Key>>
class HashTable
{
private:
    
    using Entry = std::pair<const Key, Value>;
    using Bucket = std::list<Entry>;
    using Table = std::vector<Bucket>;

    Table m_buckets{};
    std::size_t m_size{};
    double m_maxLoadFactor{};
    Hash m_hasher;

    std::size_t bucketIndex(const Key& key) const { return m_hasher(key) % m_buckets.size(); }

    bool shouldRehash() const { return static_cast<double>(m_size + 1) / static_cast<double>(m_buckets.size()) > m_maxLoadFactor; }

    void rehash(std::size_t newBucketSize)
    {
        Table newBuckets(newBucketSize);
        for (auto& bucket : m_buckets)
        {
            for (auto& [key, value] : bucket)
            {
                std::size_t idx = m_hasher(key) % newBuckets.size();
                newBuckets[idx].emplace_back(std::move(key), std::move(value));
            }    
        }
        m_buckets = std::move(newBuckets);
    }

public:

    std::size_t size() const noexcept { return m_size; }
    bool empty() const noexcept { return m_size == 0; }

    bool insert(const Key& key, const Value& value)
    {
        if (shouldRehash())
            rehash(m_buckets.size() * 2);
        
        auto& bucket = m_buckets[bucketIndex(key)];
        for (auto& [k, v] : bucket)
        {
            if (k == key)
            {
                v = value;
                return false; 
            }
        }
        bucket.emplace_back(key, value);
        ++m_size;
        return true; 
    }

    Value* find(const Key& key)
    {
        auto& bucket = m_buckets[bucketIndex(key)];
        for (auto& [k, v] : bucket)
        {
            if (k == key)
            {
                return &v; 
            }
        }
        return nullptr;
    }

    bool contains(const Key& key) const { return find(key) != nullptr; }

    bool erase(const Key& key)
    {
        auto& bucket = m_buckets[bucketIndex(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it)
        {
            if (it->first == key)
            {
                bucket.erase(it);
                --m_size;
                return true; 
            }
        }
        return false;
    }

    Value& operator[] (const Key& key)
    {
        if (auto v = find(key); v)
            return v;
        insert(key, Value{});
        return *find(key);
    }

    explicit HashTable(std::size_t initial_buckets = 8, double max_load_factor = 0.75)
        : m_buckets(initial_buckets == 0 ? 1 : initial_buckets), m_maxLoadFactor(max_load_factor) 
    {}
    
    ~HashTable() = default;

};

#endif