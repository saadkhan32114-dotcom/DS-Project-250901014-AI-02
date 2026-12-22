#ifndef SORTED_ARRAY_HPP
#define SORTED_ARRAY_HPP

#include "incident_store.hpp"
#include <utility>

// Sorted Dynamic Array: always ordered by record ID, searched with binary search
class SortedArray : public IncidentStore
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

    // Binary search: index of the first record whose ID is >= id
    std::size_t lowerBound(int id) const
    {
        std::size_t low = 0, high = count;
        while (low < high)
        {
            std::size_t mid = low + (high - low) / 2;
            stats.comparisons++;
            if (arr[mid].recordID < id)
                low = mid + 1;
            else
                high = mid;
        }
        return low;
    }

public:
    SortedArray() : arr(new EmergencyRecord[1024]), count(0), capacity(1024) {}
    ~SortedArray() override { delete[] arr; }
    SortedArray(const SortedArray&) = delete;
    SortedArray& operator=(const SortedArray&) = delete;

    const char* name() const override { return "Sorted Array + Binary Search"; }

    bool insert(const EmergencyRecord& record) override
    {
        std::size_t pos = lowerBound(record.recordID);
        if (pos < count && arr[pos].recordID == record.recordID)
            return false;

        if (count == capacity)
            grow();

        for (std::size_t i = count; i > pos; i--)   // shift right
        {
            arr[i] = std::move(arr[i - 1]);
            stats.moves++;
        }
        arr[pos] = record;
        count++;
        return true;
    }

    EmergencyRecord* find(int id) override
    {
        std::size_t pos = lowerBound(id);
        return (pos < count && arr[pos].recordID == id) ? &arr[pos] : nullptr;
    }

    bool remove(int id) override
    {
        std::size_t pos = lowerBound(id);
        if (pos == count || arr[pos].recordID != id)
            return false;

        for (std::size_t i = pos; i + 1 < count; i++)   // shift left
        {
            arr[i] = std::move(arr[i + 1]);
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
    int maxID() const { return count == 0 ? 0 : arr[count - 1].recordID; }

    const char* insertComplexity() const override { return "O(log n) binary search + O(n) shifting"; }
    const char* searchComplexity() const override { return "O(log n) binary search"; }
    const char* updateComplexity() const override { return "O(log n) binary search + O(1) update"; }
    const char* deleteComplexity() const override { return "O(log n) binary search + O(n) shifting"; }
};

#endif
