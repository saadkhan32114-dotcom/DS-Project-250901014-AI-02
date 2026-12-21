
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ==========================================
// 1. EMERGENCY INCIDENT STRUCTURE
// ==========================================

struct Incident
{
    int recordID;
    double latitude;
    double longitude;

    string description;
    string zip;
    string title;
    string timeStamp;
    string township;
    string address;
    string emergencyType;
};


// ==========================================
// 2. CUSTOM DYNAMIC ARRAY
// ==========================================

class EmergencyRecordArray
{
private:
    Incident* arr;
    int size;
    int capacity;

    // Double capacity when array becomes full
    void resize()
    {
        int newCapacity = capacity * 2;

        Incident* newArr = new Incident[newCapacity];

        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
    }

public:

    // Constructor
    EmergencyRecordArray(int initialCapacity = 1024)
    {
        if (initialCapacity <= 0)
            initialCapacity = 1024;

        capacity = initialCapacity;
        size = 0;

        arr = new Incident[capacity];
    }

    // Destructor
    ~EmergencyRecordArray()
    {
        delete[] arr;
    }

    // Prevent shallow copying
    EmergencyRecordArray(const EmergencyRecordArray&) = delete;

    EmergencyRecordArray& operator=(const EmergencyRecordArray&) = delete;


    // Insert incident
    void insert(const Incident& incident)
    {
        if (size == capacity)
        {
            resize();
        }

        arr[size] = incident;
        size++;
    }


    // Linear search using Record ID
    int search(int recordID) const
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i].recordID == recordID)
                return i;
        }

        return -1;
    }


    // Delete incident by Record ID
    bool remove(int recordID)
    {
        int index = search(recordID);

        if (index == -1)
            return false;

        for (int i = index; i < size - 1; i++)
        {
            arr[i] = arr[i + 1];
        }

        size--;

        return true;
    }


    // Get total records
    int getSize() const
    {
        return size;
    }


    // Get current capacity
    int getCapacity() const
    {
        return capacity;
    }


    // Estimate memory used by array elements
    // Does not include dynamically allocated string contents
    long long getMemoryUsage() const
    {
        return static_cast<long long>(capacity) * sizeof(Incident);
    }

};


// ==========================================
// 3. CSV PARSER
// ==========================================

// Handles commas inside quoted CSV fields
bool parseCSVLine(
    const string& line,
    string fields[],
    int maxFields,
    int& count)
{
    count = 0;

    string field;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.length(); i++)
    {
        char ch = line[i];

        if (ch == '"')
        {
            if (insideQuotes &&
                i + 1 < line.length() &&
                line[i + 1] == '"')
            {
                field += '"';
                i++;
            }
            else
            {
                insideQuotes = !insideQuotes;
            }
        }

        else if (ch == ',' && !insideQuotes)
        {
            if (count >= maxFields)
                return false;

            fields[count++] = field;
            field.clear();
        }

        else
        {
            field += ch;
        }
    }

    if (insideQuotes || count >= maxFields)
        return false;

    fields[count++] = field;

    return true;
}


// ==========================================
// 4. CONVERT CSV DATA INTO INCIDENT OBJECT
// ==========================================

bool createIncident(
    string fields[],
    Incident& incident)
{
    try
    {
        // CSV column mapping
        incident.recordID = stoi(fields[0]);

        incident.latitude = stod(fields[1]);
        incident.longitude = stod(fields[2]);

        // Validate latitude and longitude
        if (incident.latitude < -90 ||
            incident.latitude > 90 ||
            incident.longitude < -180 ||
            incident.longitude > 180)
        {
            return false;
        }

        incident.description = fields[3];
        incident.zip = fields[4];
        incident.title = fields[5];
        incident.timeStamp = fields[6];
        incident.township = fields[7];
        incident.address = fields[8];
        incident.emergencyType = fields[9];

        return true;
    }

    catch (...)
    {
        return false;
    }
}


// ==========================================
// 5. MAIN FUNCTION
// ==========================================

int main()
{
    const string filename = "data/911_2019_clean.csv";

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "ERROR: Cannot open dataset: "
             << filename << endl;

        cout << "Check the project folder and file location."
             << endl;

        return 1;
    }


    // Create our custom Dynamic Array
    EmergencyRecordArray records;


    string line;

    // Skip CSV header
    if (!getline(file, line))
    {
        cout << "ERROR: Dataset is empty." << endl;
        return 1;
    }


    const int MAX_FIELDS = 10;

    string fields[MAX_FIELDS];

    int loadedRecords = 0;
    int rejectedRecords = 0;


    cout << "\n========================================\n";
    cout << "     911 EMERGENCY DATASET LOADER\n";
    cout << "========================================\n";

    cout << "Loading emergency records...\n";


    // Read CSV records
    while (getline(file, line))
    {
        if (line.empty())
            continue;

        int fieldCount = 0;


        // Parse CSV row
        if (!parseCSVLine(
                line,
                fields,
                MAX_FIELDS,
                fieldCount))
        {
            rejectedRecords++;
            continue;
        }


        // Validate number of fields
        if (fieldCount != MAX_FIELDS)
        {
            rejectedRecords++;
            continue;
        }


        Incident incident;


        // Convert and store the record
        if (createIncident(fields, incident))
        {
            records.insert(incident);

            loadedRecords++;
        }

        else
        {
            rejectedRecords++;
        }
    }


    file.close();


    // ======================================
    // 6. DISPLAY DATASET LOADING REPORT
    // ======================================

    cout << "\n========================================\n";
    cout << "          DATASET LOADING REPORT\n";
    cout << "========================================\n";

    cout << "Dataset: "
         << filename << endl;

    cout << "Successfully loaded: "
         << loadedRecords << endl;

    cout << "Rejected records: "
         << rejectedRecords << endl;

    cout << "Total processed: "
         << loadedRecords + rejectedRecords << endl;


    cout << "\n========== DYNAMIC ARRAY REPORT ==========\n";

    cout << "Records stored: "
         << records.getSize() << endl;

    cout << "Array capacity: "
         << records.getCapacity() << endl;

    cout << "Estimated array memory: "
         << records.getMemoryUsage() / 1024.0 / 1024.0
         << " MB" << endl;


    cout << "\n========================================\n";


    if (loadedRecords == 148978 &&
        rejectedRecords == 0 &&
        records.getSize() == 148978)
    {
        cout << "DATASET LOADED AND STORED SUCCESSFULLY!\n";
    }

    else
    {
        cout << "WARNING: Check dataset loading results.\n";
    }


    cout << "========================================\n";


    return 0;
}
