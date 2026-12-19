
#include <iostream>
#include <string>
using namespace std;

// Incident record
struct Incident
{
    int id;
    string type;
    string location;
    int severity;
    int affectedPeople;
    string status;
};

// Display incident information
void displayIncident(const Incident& incident)
{
    cout << "\n-----------------------------\n";
    cout << "Incident ID: " << incident.id << endl;
    cout << "Type: " << incident.type << endl;
    cout << "Location: " << incident.location << endl;
    cout << "Severity: " << incident.severity << endl;
    cout << "Affected People: " << incident.affectedPeople << endl;
    cout << "Status: " << incident.status << endl;
    cout << "-----------------------------\n";
}
class IncidentArray
{
private:
    Incident* arr;
    int capacity;
    int size;

    // Increase array capacity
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
    IncidentArray(int initialCapacity = 2)
    {
        capacity = initialCapacity;
        size = 0;

        arr = new Incident[capacity];
    }

    // Destructor
    ~IncidentArray()
    {
        delete[] arr;
    }

    // Insert incident at end
    void insert(Incident incident)
    {
        if (size == capacity)
        {
            resize();
        }

        arr[size] = incident;
        size++;

        cout << "Incident inserted successfully.\n";
    }

    // Insert at specific position
    void insertAt(int position, Incident incident)
    {
        if (position < 0 || position > size)
        {
            cout << "Invalid position.\n";
            return;
        }

        if (size == capacity)
        {
            resize();
        }

        for (int i = size; i > position; i--)
        {
            arr[i] = arr[i - 1];
        }

        arr[position] = incident;
        size++;

        cout << "Incident inserted at position "
             << position << ".\n";
    }

    // Search incident by ID
    int search(int id)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i].id == id)
            {
                return i;
            }
        }

        return -1;
    }

    // Update incident
    void update(int id, Incident updatedIncident)
    {
        int index = search(id);

        if (index == -1)
        {
            cout << "Incident not found.\n";
            return;
        }

        if (updatedIncident.id != id &&
            search(updatedIncident.id) != -1)
        {
            cout << "Duplicate incident ID.\n";
            return;
        }

        arr[index] = updatedIncident;

        cout << "Incident updated successfully.\n";
    }

    // Delete incident by ID
    void remove(int id)
    {
        int index = search(id);

        if (index == -1)
        {
            cout << "Incident not found.\n";
            return;
        }

        for (int i = index; i < size - 1; i++)
        {
            arr[i] = arr[i + 1];
        }

        size--;

        cout << "Incident deleted successfully.\n";
    }

    // Display all incidents
    void display()
    {
        if (size == 0)
        {
            cout << "No incidents available.\n";
            return;
        }

        for (int i = 0; i < size; i++)
        {
            displayIncident(arr[i]);
        }
    }

    // Get total incidents
    int getSize()
    {
        return size;
    }

    // Get current capacity
    int getCapacity()
    {
        return capacity;
    }

    // Check whether array is empty
    bool isEmpty()
    {
        return size == 0;
    }
};


int main()
{
    IncidentArray incidents;

    Incident a = {
        101, "Flood", "Islamabad", 5, 250, "Pending"
    };

    Incident b = {
        102, "Earthquake", "Rawalpindi", 4, 150, "Active"
    };

    Incident c = {
        103, "Fire", "Lahore", 3, 80, "Pending"
    };

    incidents.insert(a);
    incidents.insert(b);
    incidents.insert(c);

    cout << "\nAll Incidents:\n";
    incidents.display();

    cout << "\nSearching ID 102:\n";

    int index = incidents.search(102);

    if (index != -1)
        cout << "Incident found at index: " << index << endl;
    else
        cout << "Incident not found.\n";

    cout << "\nTotal incidents: "
         << incidents.getSize() << endl;

    cout << "Array capacity: "
         << incidents.getCapacity() << endl;

    cout << "\nDeleting ID 101:\n";
    incidents.remove(101);

    cout << "\nUpdated Records:\n";
    incidents.display();

    return 0;
}
