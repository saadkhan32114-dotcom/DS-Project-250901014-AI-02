
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

// Structure representing one emergency incident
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

// Count CSV fields, including fields containing commas inside quotes
bool parseCSVLine(const string& line, string fields[], int maxFields, int& count)
{
    count = 0;
    string field;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.length(); i++)
    {
        char ch = line[i];

        if (ch == '"')
        {
            if (insideQuotes && i + 1 < line.length() && line[i + 1] == '"')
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

// Convert CSV fields into an Incident object

bool createIncident(string fields[], Incident& incident)
{
    try
    {
        // Correct CSV column mapping
        incident.recordID = stoi(fields[0]);

        incident.latitude = stod(fields[1]);
        incident.longitude = stod(fields[2]);

        // Validate coordinates
        if (incident.latitude < -90 || incident.latitude > 90 ||
            incident.longitude < -180 || incident.longitude > 180)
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


// Load CSV and display basic statistics
int main()
{
    const string filename = "data/911_2019_clean.csv";

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "ERROR: Cannot open dataset: " << filename << endl;
        cout << "Check the project folder and file location." << endl;
        return 1;
    }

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

    cout << "Loading 911 Emergency Dataset..." << endl;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        int fieldCount = 0;

        if (!parseCSVLine(line, fields, MAX_FIELDS, fieldCount))
        {
            rejectedRecords++;
            continue;
        }

        if (fieldCount != MAX_FIELDS)
        {
            rejectedRecords++;
            continue;
        }

        Incident incident;

        if (createIncident(fields, incident))
        {
            loadedRecords++;
        }
        else
        {
            rejectedRecords++;
        }
    }

    file.close();

    cout << "\n========== DATASET LOADING REPORT ==========" << endl;

    cout << "Dataset: " << filename << endl;
    cout << "Successfully loaded: " << loadedRecords << endl;
    cout << "Rejected records: " << rejectedRecords << endl;
    cout << "Total processed: "
         << loadedRecords + rejectedRecords << endl;

    cout << "============================================" << endl;

    if (loadedRecords == 148978 && rejectedRecords == 0)
    {
        cout << "DATASET LOADED SUCCESSFULLY!" << endl;
    }
    else
    {
        cout << "WARNING: Check the loading results." << endl;
    }

    return 0;
}
