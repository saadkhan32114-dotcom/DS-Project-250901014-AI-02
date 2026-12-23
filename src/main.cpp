// Intelligent Disaster Relief Management System
// Incident handling through: Unsorted Dynamic Array, Sorted Array + Binary Search, AVL Tree

#include "unsorted_array.hpp"
#include "sorted_array.hpp"
#include "avl_tree.hpp"
#include "dataset.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <fstream>

using namespace std;

// The three structures always hold the same records
UnsortedArray unsortedStore;
SortedArray sortedStore;
AVLTree avlStore;
IncidentStore* stores[3] = { &unsortedStore, &sortedStore, &avlStore };
int active = 0;                 // structure selected by the user
bool unsaved = false;

// ---------- session change log ----------
string* changes = new string[16];
int changeCount = 0, changeCapacity = 16;

void logChange(const string& text)
{
    if (changeCount == changeCapacity)
    {
        changeCapacity *= 2;
        string* bigger = new string[changeCapacity];
        for (int i = 0; i < changeCount; i++)
            bigger[i] = changes[i];
        delete[] changes;
        changes = bigger;
    }
    changes[changeCount++] = text;
    unsaved = true;
}
// ---------- latest operation performance ----------
string lastOperation;
double lastOperationTimes[3] = {0.0, 0.0, 0.0};
bool hasOperationTiming = false;
std::size_t lastMemoryBefore[3] = {0, 0, 0};
std::size_t lastMemoryAfter[3] = {0, 0, 0};

// ---------- timing ----------
template <class Work>

double timeMicroseconds(Work work)
{
    auto start = chrono::steady_clock::now();
    work();
    auto stop = chrono::steady_clock::now();
    return chrono::duration<double, micro>(stop - start).count();
}

void report(const char* operation, const char* complexity, double us)
{
    const OpStats& s = stores[active]->lastStats();
    cout << "\n--- Performance (" << stores[active]->name() << ") ---\n"
         << "Operation       : " << operation << '\n'
         << "Time complexity : " << complexity << '\n'
         << "Measured time   : " << fixed << setprecision(3) << us << " microseconds\n"
         << "ID comparisons  : " << s.comparisons << '\n';
    if (active == 2)
        cout << "Rotations       : " << s.rotations
             << "   (tree height " << avlStore.height() << ")\n";
    else
        cout << "Records moved   : " << s.moves << '\n';
    cout.unsetf(ios::fixed);
    cout << setprecision(10);
}

// ---------- input ----------
string readLine(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))        // input closed: leave safely
    {
        cout << "\nInput closed. Exiting without saving.\n";
        exit(0);
    }
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    return line;
}

double readNumber(const string& prompt, double low, double high, bool wholeNumber)
{
    while (true)
    {
        stringstream ss(readLine(prompt));
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= low && value <= high &&
            (!wholeNumber || value == static_cast<long long>(value)))
            return value;
        cout << "Invalid input. Enter a value from " << low << " to " << high << ".\n";
    }
}

int readInt(const string& prompt, int low, int high)
{
    return static_cast<int>(readNumber(prompt, low, high, true));
}

string readText(const string& prompt)
{
    while (true)
    {
        string s = readLine(prompt);
        if (s.find_first_not_of(" \t") != string::npos)
            return s;
        cout << "This cannot be empty.\n";
    }
}

string readStatus()
{
    cout << "Status: 1. Pending  2. In Progress  3. Resolved\n";
    int c = readInt("Choice: ", 1, 3);
    return c == 1 ? "Pending" : c == 2 ? "In Progress" : "Resolved";
}

// ---------- display ----------
string getPriority(int severity)
{
    switch (severity)
    {
        case 5: return "Critical";
        case 4: return "High";
        case 3: return "Medium";
        case 2: return "Low";
        case 1: return "Minor";
        default: return "Not Assessed";
    }
}
void showFull(const EmergencyRecord& r)
{
    cout << "\n----------------------------------------\n"
         << "Record ID   : " << r.recordID << '\n'
         << "Emergency   : " << r.title << '\n'
         << "Time        : " << r.timeStamp << '\n'
         << "Township    : " << r.township << '\n'
         << "Address     : " << r.address << '\n'
         << "ZIP         : " << r.zip << '\n'
         << "Location    : " << r.latitude << ", " << r.longitude << '\n'
         << "Description : " << r.description << '\n'
         << "Status      : " << r.status << '\n'
         << "Severity    : " << (r.severity ? to_string(r.severity) : "Not assessed") << '\n'
         << "Priority    : " << getPriority(r.severity) << '\n'
         << "Affected    : " << r.affectedPeople << '\n'
         << "----------------------------------------\n";
}

void showRow(const EmergencyRecord& r)
{
    cout << r.recordID << " | " << r.title << " | " << r.township
         << " | " << r.timeStamp << " | " << r.status << '\n';
}

// ---------- dataset ----------
string dataFolder;

bool loadDataset()
{
    const char* folders[] = { "data/", "../data/", "" };
    ifstream file;
    string path;

    // A saved copy (with your changes) is preferred over the original
    for (const char* folder : folders)
    {
        for (const char* name : { "911_working.csv", "911_2019_clean.csv" })
        {
            file.clear();
            file.open(string(folder) + name);
            if (file.is_open())
            {
                dataFolder = folder;
                path = string(folder) + name;
                break;
            }
        }
        if (file.is_open())
            break;
    }

    if (!file.is_open())
    {
        cout << "ERROR: Dataset not found. Run the program from the project folder\n"
             << "       (the one that contains the 'data' folder).\n";
        return false;
    }

    cout << "Loading dataset: " << path << " ...\n";

    string line;
    getline(file, line);                       // header
    long long loaded = 0, rejected = 0;
    double us[3] = { 0, 0, 0 };
    EmergencyRecord r;

    while (getline(file, line))
    {
        if (line.empty())
            continue;
        if (!parseRecord(line, r))
        {
            rejected++;
            continue;
        }

        // The sorted array detects duplicate IDs in O(log n)
        bool fresh = false;
        us[1] += timeMicroseconds([&] { fresh = sortedStore.insert(r); });
        if (!fresh)
        {
            rejected++;
            continue;
        }
        us[0] += timeMicroseconds([&] { unsortedStore.append(r); });
        us[2] += timeMicroseconds([&] { avlStore.insert(r); });
        loaded++;
    }

    cout << "Records loaded : " << loaded << "\nRejected rows  : " << rejected << '\n';
    cout << "Build time     : Unsorted " << us[0] / 1000 << " ms, Sorted "
         << us[1] / 1000 << " ms, AVL " << us[2] / 1000 << " ms\n";
    return loaded > 0;
}

void saveDataset()
{
    const string target = dataFolder + "911_working.csv";
    const string temp = target + ".tmp";

    ofstream out(temp);
    if (!out)
    {
        cout << "ERROR: Cannot write file.\n";
        return;
    }
    out << setprecision(10);
    writeHeader(out);
    for (size_t i = 0; i < sortedStore.size(); i++)
        writeRecord(out, sortedStore.at(i));
    out.close();

    if (!out)
    {
        cout << "ERROR: Saving failed. Previous file is unchanged.\n";
        return;
    }
    remove(target.c_str());                    // Windows needs this before rename
    if (rename(temp.c_str(), target.c_str()) != 0)
    {
        cout << "ERROR: Could not rename " << temp << '\n';
        return;
    }
    unsaved = false;
    cout << "Saved " << sortedStore.size() << " records to " << target << '\n'
         << "The original dataset was not changed.\n";
}

// ---------- operations ----------
void chooseStructure()
{
    cout << "\nWhich data structure do you want to use?\n"
         << "1. Unsorted Dynamic Array\n"
         << "2. Sorted Array + Binary Search\n"
         << "3. AVL Tree\n";
    active = readInt("Choice: ", 1, 3) - 1;
    cout << "Now using: " << stores[active]->name() << '\n';
}

void insertIncident()
{
    cout << "\n--- Insert Incident ---\n";
    int suggested = sortedStore.maxID() + 1;
    cout << "Next free ID: " << suggested << '\n';

    EmergencyRecord r;
    r.recordID = readInt("Record ID: ", 1, 2000000000);

    if (sortedStore.find(r.recordID))
    {
        cout << "This ID already exists. Nothing inserted.\n";
        return;
    }
    r.title = readText("Emergency: ");
    r.township = readText("Township / area: ");
    r.address = readText("Address: ");
    r.latitude = readNumber("Latitude (-90 to 90): ", -90, 90, false);
    r.longitude = readNumber("Longitude (-180 to 180): ", -180, 180, false);
    r.severity = readInt("Severity (1-5): ", 1, 5);
    r.affectedPeople = readInt("Affected people: ", 0, 10000000);
    r.status = readStatus();
    r.emergencyType = "1";
    r.description = r.address + "; " + r.township;

    time_t now = time(nullptr);
    char stamp[20];
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", localtime(&now));
    r.timeStamp = stamp;

    double us = 0;

for (int i = 0; i < 3; i++)
{
    stores[i]->resetStats();

    // Capture memory before insertion
    lastMemoryBefore[i] = stores[i]->memoryUsageBytes();

    double t = timeMicroseconds([&] {
        stores[i]->insert(r);
    });

    // Capture memory after insertion
    lastMemoryAfter[i] = stores[i]->memoryUsageBytes();

    lastOperationTimes[i] = t;

    if (i == active)
        us = t;
}

lastOperation = "Insert";
hasOperationTiming = true;
    cout << "Incident inserted.\n";
    logChange("INSERTED  ID " + to_string(r.recordID) + " | " + r.title + " | " + r.township);
    report("Insert", stores[active]->insertComplexity(), us);
}

void searchIncident()
{
    int id = readInt("\nRecord ID to search: ", 1, 2000000000);

    EmergencyRecord* found = nullptr;
    double us = 0;

    for (int i = 0; i < 3; i++)
{
    stores[i]->resetStats();

    // Memory before search
    lastMemoryBefore[i] = stores[i]->memoryUsageBytes();

    EmergencyRecord* result = nullptr;

    double t = timeMicroseconds([&] {
        result = stores[i]->find(id);
    });

    // Memory after search
    lastMemoryAfter[i] = stores[i]->memoryUsageBytes();

    lastOperationTimes[i] = t;

    if (i == active)
    {
        found = result;
        us = t;
    }
}
    lastOperation = "Search";
    hasOperationTiming = true;

    if (found)
        showFull(*found);
    else
        cout << "No incident with ID " << id << ".\n";

    report("Search", stores[active]->searchComplexity(), us);
}

void updateIncident()
{
    int id = readInt("\nRecord ID to update: ", 1, 2000000000);
    EmergencyRecord* current = sortedStore.find(id);
    if (!current)
    {
        cout << "No incident with ID " << id << ".\n";
        return;
    }

    EmergencyRecord changed = *current;
    showFull(changed);
    cout << "What to update?\n1. Status\n2. Severity\n3. Affected people\n"
         << "4. Emergency title\n5. Address\n0. Cancel\n";

    switch (readInt("Choice: ", 0, 5))
    {
        case 1: changed.status = readStatus(); break;
        case 2: changed.severity = readInt("Severity (1-5): ", 1, 5); break;
        case 3: changed.affectedPeople = readInt("Affected people: ", 0, 10000000); break;
        case 4: changed.title = readText("New title: "); break;
        case 5: changed.address = readText("New address: "); break;
        default: return;
    }

    double us = 0;

for (int i = 0; i < 3; i++)
{
    stores[i]->resetStats();

    // Memory before update
    lastMemoryBefore[i] = stores[i]->memoryUsageBytes();

    double t = timeMicroseconds([&] {
        EmergencyRecord* r = stores[i]->find(id);
        if (r)
            *r = changed;
    });

    // Memory after update
    lastMemoryAfter[i] = stores[i]->memoryUsageBytes();

    lastOperationTimes[i] = t;

    if (i == active)
        us = t;
}

    lastOperation = "Update";
    hasOperationTiming = true;
    cout << "Incident updated.\n";
    logChange("UPDATED   ID " + to_string(id) + " | " + changed.title + " | " + changed.status);
    report("Update", stores[active]->updateComplexity(), us);
}

void deleteIncident()
{
    int id = readInt("\nRecord ID to delete: ", 1, 2000000000);
    EmergencyRecord* found = sortedStore.find(id);
    if (!found)
    {
        cout << "No incident with ID " << id << ".\n";
        return;
    }
    showFull(*found);
    if (readInt("Delete this incident? 1 = Yes, 0 = No: ", 0, 1) == 0)
        return;

    string title = found->title;
    double us = 0;

for (int i = 0; i < 3; i++)
{
    stores[i]->resetStats();

    // Memory before deletion
    lastMemoryBefore[i] = stores[i]->memoryUsageBytes();

    double t = timeMicroseconds([&] {
        stores[i]->remove(id);
    });

    // Memory after deletion
    lastMemoryAfter[i] = stores[i]->memoryUsageBytes();

    lastOperationTimes[i] = t;

    if (i == active)
        us = t;
}
    lastOperation = "Delete";
    hasOperationTiming = true;
    cout << "Incident deleted.\n";
    logChange("DELETED   ID " + to_string(id) + " | " + title);
    report("Delete", stores[active]->deleteComplexity(), us);
}

void showDataset()
{
    size_t n = sortedStore.size();
    cout << "\nTotal records: " << n << '\n'
         << "1. First 10\n2. Last 10\n3. 10 records from a given ID\n";
    int choice = readInt("Choice: ", 1, 3);

    size_t start = 0;
    if (choice == 2)
        start = n > 10 ? n - 10 : 0;
    else if (choice == 3)
    {
        int id = readInt("Starting ID: ", 1, 2000000000);
        while (start < n && sortedStore.at(start).recordID < id)
            start++;
    }

    cout << "\nID | Emergency | Township | Time | Status\n";
    for (size_t i = start; i < n && i < start + 10; i++)
        showRow(sortedStore.at(i));
}

void showChanges()
{
    cout << "\n--- Changes made in this session ---\n";
    if (changeCount == 0)
        cout << "No changes yet.\n";
    for (int i = 0; i < changeCount; i++)
        cout << i + 1 << ". " << changes[i] << '\n';
}

// Same workload on all three structures; the data is restored afterwards

void compareAll()
{
    const int SEARCHES = 1000, CHANGES = 100;
    size_t n = sortedStore.size();

    if (n < CHANGES * 2)
    {
        cout << "Not enough records to compare.\n";
        return;
    }

    srand(42);

    int searchIDs[SEARCHES], changeIDs[CHANGES];

    for (int i = 0; i < SEARCHES; i++)
        searchIDs[i] =
            sortedStore.at((rand() * 32768u + rand()) % n).recordID;

    for (int i = 0; i < CHANGES; i++)
        changeIDs[i] =
            sortedStore.at(i * (n / CHANGES) + n / CHANGES / 2).recordID;

    static EmergencyRecord saved[CHANGES];

    for (int i = 0; i < CHANGES; i++)
        saved[i] = *sortedStore.find(changeIDs[i]);

    // Create CSV file (works from project root or src folder)
    ofstream csv("benchmarks/benchmark_results.csv");

    if (!csv)
        csv.open("../benchmarks/benchmark_results.csv");

    if (csv)
    {
        csv << "Structure,Records,Search_us,Update_us,"
               "Delete_us,Insert_us\n";
        csv << fixed << setprecision(6);
    }

    cout << "\nRunning " << SEARCHES << " searches, "
         << CHANGES << " updates, "
         << CHANGES << " deletions and "
         << CHANGES << " insertions on " << n
         << " records...\n\n";

    cout << "Average microseconds per operation\n";

    cout << left << setw(32) << "Structure"
         << right << setw(12) << "Search"
         << setw(12) << "Update"
         << setw(12) << "Delete"
         << setw(12) << "Insert" << '\n';

    for (IncidentStore* store : stores)
    {
        volatile long long sink = 0;

        double search = timeMicroseconds([&] {
            for (int id : searchIDs)
                sink = sink + store->find(id)->recordID;
        });

        double update = timeMicroseconds([&] {
            for (int id : changeIDs)
                store->find(id)->affectedPeople += 0;
        });

        double erase = timeMicroseconds([&] {
            for (int id : changeIDs)
                store->remove(id);
        });

        double insert = timeMicroseconds([&] {
            for (const EmergencyRecord& r : saved)
                store->insert(r);
        });

        double searchAvg = search / SEARCHES;
        double updateAvg = update / CHANGES;
        double deleteAvg = erase / CHANGES;
        double insertAvg = insert / CHANGES;

        cout << left << setw(32) << store->name()
             << right << fixed << setprecision(3)
             << setw(12) << searchAvg
             << setw(12) << updateAvg
             << setw(12) << deleteAvg
             << setw(12) << insertAvg << '\n';

        if (csv)
        {
            csv << '"' << store->name() << "\","
                << n << ","
                << searchAvg << ","
                << updateAvg << ","
                << deleteAvg << ","
                << insertAvg << '\n';
        }

        cout.unsetf(ios::fixed);
        cout << setprecision(10);
    }

    if (csv)
    {
        csv.close();
        cout << "\nBenchmark results saved to "
             << "benchmarks/benchmark_results.csv\n";
    }
    else
    {
        cout << "\nCould not create benchmark CSV file.\n";
    }

    cout << "(Records were re-inserted, so your data is unchanged.)\n";
}

void showPerformanceReport()
{
    if (!hasOperationTiming)
    {
        cout << "\nNo operation performed yet.\n";
        return;
    }

    const double BYTES_TO_MB = 1024.0 * 1024.0;
    const double BYTES_TO_KB = 1024.0;

    cout << "\n==============================================\n";
    cout << "       OPERATION PERFORMANCE REPORT\n";
    cout << "==============================================\n";

    cout << "\nOperation: " << lastOperation << "\n\n";

    cout << left
         << setw(28) << "Data Structure"
         << right
         << setw(14) << "Time (sec)"
         << setw(14) << "Before (MB)"
         << setw(14) << "After (MB)"
         << setw(14) << "Change (KB)"
         << '\n';

    cout << string(84, '-') << '\n';

    for (int i = 0; i < 3; i++)
    {
        double timeSeconds = lastOperationTimes[i] / 1000000.0;

        double beforeMB = lastMemoryBefore[i] / BYTES_TO_MB;
        double afterMB = lastMemoryAfter[i] / BYTES_TO_MB;

        double memoryChangeKB =
            (static_cast<double>(lastMemoryAfter[i]) -
             static_cast<double>(lastMemoryBefore[i])) / BYTES_TO_KB;

        cout << left << setw(28) << stores[i]->name()
             << right << fixed << setprecision(6)
             << setw(14) << timeSeconds
             << setw(14) << beforeMB
             << setw(14) << afterMB
             << setw(14) << memoryChangeKB
             << '\n';
    }


    cout << left << setw(28);

    cout << left << setw(28);

    cout << left << setw(28);

    cout.unsetf(ios::fixed);
    cout << setprecision(10);
}
int main()
{
    cout << setprecision(10)
         << "\n==============================================\n"
         << "  INTELLIGENT DISASTER RELIEF MANAGEMENT SYSTEM\n"
         << "==============================================\n";

    if (!loadDataset())
        return 1;
    chooseStructure();

    while (true)
    {
        cout << "\n========== [MENU" << stores[active]->name() << "] ==========\n"
             << "1. Insert incident\n"
             << "2. Search incident\n"
             << "3. Update incident (handle response)\n"
             << "4. Delete incident\n"
             << "5. Show dataset records\n"
             << "6. Show my changes (this session)\n"
             << "7. Change data structure\n"
             << "8. Compare all three structures\n"
             << "9. Operation performance report\n"
             << "10. Save changes\n"
             << "0. Exit\n";

        switch (readInt("Enter your choice: ", 0, 10))
        {
            case 1: insertIncident(); break;
            case 2: searchIncident(); break;
            case 3: updateIncident(); break;
            case 4: deleteIncident(); break;
            case 5: showDataset(); break;
            case 6: showChanges(); break;
            case 7: chooseStructure(); break;
            case 8: compareAll(); break;
            case 9: showPerformanceReport(); break;
            case 10: saveDataset(); break;
            case 0:
                if (unsaved && readInt("Save changes before exit? 1 = Yes, 0 = No: ", 0, 1) == 1)
                    saveDataset();
                delete[] changes;
                return 0;
        }
    }
}
