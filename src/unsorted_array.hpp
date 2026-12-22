#ifndef UNSORTED_ARRAY_HPP
#define UNSORTED_ARRAY_HPP

#include "incident_store.hpp"
#include <utility>

// Unsorted Dynamic Array: records stay in arrival order, search is linear
class UnsortedArray : public IncidentStore
{
private:
    EmergencyRecord* arr;
    std::size_t count;
    std::size_t capacity;

    void grow()
    {
        capacity *= 2;
        EmergencyRecord* bigger = new EmergencyRecord[capacity];
        for (std::size_t i = 0; i < count; i++)
        {
            bigger[i] = std::move(arr[i]);
            stats.moves++;
        }
        delete[] arr;
        arr = bigger;
    }

    // Linear search: returns index, or count if not found
    std::size_t indexOf(int id) const
    {
        for (std::size_t i = 0; i < count; i++)
        {
            stats.comparisons++;
            if (arr[i].recordID == id)
                return i;
        }
        return count;
    }

public:
    UnsortedArray() : arr(new EmergencyRecord[1024]), count(0), capacity(1024) {}
    ~UnsortedArray() override { delete[] arr; }
    UnsortedArray(const UnsortedArray&) = delete;
    UnsortedArray& operator=(const UnsortedArray&) = delete;

    const char* name() const override { return "Unsorted Dynamic Array"; }

    // Fast path used only while loading the dataset (IDs already unique)
    void append(const EmergencyRecord& record)
    {
        if (count == capacity)
            grow();
        arr[count++] = record;
    }

    bool insert(const EmergencyRecord& record) override
    {
        if (indexOf(record.recordID) != count)   // duplicate check
            return false;
        append(record);
        return true;
    }

    EmergencyRecord* find(int id) override
    {
        std::size_t i = indexOf(id);
        return i == count ? nullptr : &arr[i];
    }

    bool remove(int id) override
    {
        std::size_t i = indexOf(id);
        if (i == count)
            return false;

        // Order does not matter, so the last record fills the gap
        if (i != count - 1)
        {
            arr[i] = std::move(arr[count - 1]);
            stats.moves++;
        }
        count--;
        return true;
    }

    std::size_t size() const override { return count; }

std::size_t memoryUsageBytes() const override
{
    std::size_t total = capacity * sizeof(EmergencyRecord);

    for (std::size_t i = 0; i < count; i++)
    {
        total += arr[i].stringDataBytes();
    }

    return total;
}

const EmergencyRecord& at(std::size_t i) const { return arr[i]; }

    const char* insertComplexity() const override { return "O(n) duplicate check + O(1) amortized append"; }
    const char* searchComplexity() const override { return "O(n) linear search"; }
    const char* updateComplexity() const override { return "O(n) search + O(1) update"; }
    const char* deleteComplexity() const override { return "O(n) search + O(1) swap with last"; }
};

#endif
