#ifndef INCIDENT_STORE_HPP
#define INCIDENT_STORE_HPP

#include "emergency_record.hpp"
#include <cstddef>

// Work done by the most recent operation
struct OpStats
{
    long long comparisons = 0;  // record ID comparisons
    long long moves = 0;        // records shifted or moved inside an array
    long long rotations = 0;    // AVL rotations
};

// Common interface, so the program can use any of the three structures
class IncidentStore
{
protected:
    mutable OpStats stats;

public:
    virtual ~IncidentStore() = default;

    virtual const char* name() const = 0;
    virtual bool insert(const EmergencyRecord& record) = 0;  // false if ID exists
    virtual EmergencyRecord* find(int id) = 0;               // nullptr if absent
    virtual bool remove(int id) = 0;                         // false if absent
    virtual std::size_t size() const = 0;
    virtual std::size_t memoryUsageBytes() const = 0;

    virtual const char* insertComplexity() const = 0;
    virtual const char* searchComplexity() const = 0;
    virtual const char* updateComplexity() const = 0;
    virtual const char* deleteComplexity() const = 0;

    void resetStats() { stats = OpStats(); }
    const OpStats& lastStats() const { return stats; }
};

#endif
