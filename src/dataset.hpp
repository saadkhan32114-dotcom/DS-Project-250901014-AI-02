#ifndef DATASET_HPP
#define DATASET_HPP

#include "emergency_record.hpp"
#include <fstream>
#include <string>

// Splits one CSV line; handles commas and quotes inside quoted fields
inline int parseCSVLine(const std::string& line, std::string fields[], int maxFields)
{
    int count = 0;
    bool quoted = false;
    std::string field;

    for (std::size_t i = 0; i < line.size(); i++)
    {
        char ch = line[i];
        if (ch == '"')
        {
            if (quoted && i + 1 < line.size() && line[i + 1] == '"')
            {
                field += '"';
                i++;
            }
            else
                quoted = !quoted;
        }
        else if (ch == ',' && !quoted)
        {
            if (count >= maxFields)
                return -1;
            fields[count++] = field;
            field.clear();
        }
        else if (ch != '\r')
            field += ch;
    }

    if (quoted || count >= maxFields)
        return -1;
    fields[count++] = field;
    return count;
}

// Accepts the original file (10 columns) and the saved file (13 columns)
inline bool parseRecord(const std::string& line, EmergencyRecord& r)
{
    std::string f[13];
    int n = parseCSVLine(line, f, 13);
    if (n != 10 && n != 13)
        return false;

    try
    {
        r = EmergencyRecord();
        r.recordID = std::stoi(f[0]);
        r.latitude = std::stod(f[1]);
        r.longitude = std::stod(f[2]);
        r.description = f[3];
        r.zip = f[4];
        r.title = f[5];
        r.timeStamp = f[6];
        r.township = f[7];
        r.address = f[8];
        r.emergencyType = f[9];
        if (n == 13)
        {
            r.status = f[10];
            r.severity = std::stoi(f[11]);
            r.affectedPeople = std::stoi(f[12]);
        }
    }
    catch (...)
    {
        return false;
    }
    return r.recordID > 0;
}

inline std::string csvField(const std::string& s)
{
    if (s.find_first_of(",\"") == std::string::npos)
        return s;
    std::string out = "\"";
    for (char ch : s)
    {
        if (ch == '"')
            out += '"';
        out += ch;
    }
    return out + "\"";
}

inline void writeHeader(std::ofstream& out)
{
    out << "RecordID,lat,lng,desc,zip,title,timeStamp,twp,addr,e,status,severity,affected\n";
}

inline void writeRecord(std::ofstream& out, const EmergencyRecord& r)
{
    out << r.recordID << ',' << r.latitude << ',' << r.longitude << ','
        << csvField(r.description) << ',' << csvField(r.zip) << ','
        << csvField(r.title) << ',' << csvField(r.timeStamp) << ','
        << csvField(r.township) << ',' << csvField(r.address) << ','
        << csvField(r.emergencyType) << ',' << csvField(r.status) << ','
        << r.severity << ',' << r.affectedPeople << '\n';
}

#endif
