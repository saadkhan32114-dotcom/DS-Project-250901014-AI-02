#ifndef EMERGENCY_RECORD_HPP
#define EMERGENCY_RECORD_HPP

#include <string>

// One 911 emergency incident (one row of the dataset)
struct EmergencyRecord
{
    int recordID = 0;
    double latitude = 0;
    double longitude = 0;

    std::string description;
    std::string zip;
    std::string title;          // e.g. "Fire: FIRE ALARM"
    std::string timeStamp;
    std::string township;
    std::string address;
    std::string emergencyType;  // column "e" of the dataset

    // Response handling fields (not present in the original dataset)
    std::string status = "Pending";
    int severity = 0;           // 0 = not assessed, 1-5
    int affectedPeople = 0;

        std::size_t stringDataBytes() const
    {
        return description.size() +
               zip.size() +
               title.size() +
               timeStamp.size() +
               township.size() +
               address.size() +
               emergencyType.size() +
               status.size();
    }
};

#endif
