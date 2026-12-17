#pragma once

#include <string>

// Hash table with separate chaining. It does not own what V points to.
template <typename V>
class HashTable
{
private:
    struct Entry
    {
        std::string key;
        V value;
        Entry* next;
    };

    Entry** buckets_;
    int capacity_;
    int count_;

    int hash(const std::string& key) const
    {
        unsigned int h = 0;

        for (char ch : key)
            h = h * 31 + static_cast<unsigned char>(ch);

        return static_cast<int>(h % capacity_);
    }

    Entry* find(const std::string& key) const
    {
        for (Entry* e = buckets_[hash(key)]; e != nullptr; e = e->next)
        {
            if (e->key == key)
                return e;
        }

        return nullptr;
    }

    // Double the capacity and move every entry to its new bucket, O(n)
    void resize()
    {
        Entry** oldBuckets = buckets_;
        int oldCapacity = capacity_;

        capacity_ *= 2;
        buckets_ = new Entry*[capacity_]();

        for (int i = 0; i < oldCapacity; i++)
        {
            Entry* e = oldBuckets[i];

            while (e != nullptr)
            {
                Entry* nextEntry = e->next;
                int index = hash(e->key);
                e->next = buckets_[index];
                buckets_[index] = e;
                e = nextEntry;
            }
        }

        delete[] oldBuckets;
    }

public:
    HashTable(int initialCapacity = 64)
        : capacity_(initialCapacity > 0 ? initialCapacity : 64), count_(0)
    {
        buckets_ = new Entry*[capacity_]();
    }

    ~HashTable()
    {
        clear();
        delete[] buckets_;
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Returns true for a new key, false if an existing key was updated
    bool put(const std::string& key, const V& v)
    {
        Entry* existing = find(key);

        if (existing != nullptr)
        {
            existing->value = v;
            return false;
        }

        if (count_ + 1 > capacity_ * 0.75)
            resize();

        int index = hash(key);
        buckets_[index] = new Entry{ key, v, buckets_[index] };
        count_++;
        return true;
    }

    bool get(const std::string& key, V& out) const
    {
        Entry* e = find(key);

        if (e == nullptr)
            return false;

        out = e->value;
        return true;
    }

    bool remove(const std::string& key)
    {
        int index = hash(key);
        Entry* previous = nullptr;

        for (Entry* e = buckets_[index]; e != nullptr; previous = e, e = e->next)
        {
            if (e->key == key)
            {
                if (previous == nullptr)
                    buckets_[index] = e->next;
                else
                    previous->next = e->next;

                delete e;
                count_--;
                return true;
            }
        }

        return false;
    }

    bool contains(const std::string& key) const { return find(key) != nullptr; }

    int size() const { return count_; }

    int capacity() const { return capacity_; }

    double loadFactor() const { return static_cast<double>(count_) / capacity_; }

    void clear()
    {
        for (int i = 0; i < capacity_; i++)
        {
            while (buckets_[i] != nullptr)
            {
                Entry* temp = buckets_[i];
                buckets_[i] = temp->next;
                delete temp;
            }
        }

        count_ = 0;
    }
};
