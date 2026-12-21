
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


class IncidentLinkedList
{
private:

    // Node structure
    struct Node
    {
        Incident data;
        Node* next;

        Node(Incident incident)
        {
            data = incident;
            next = nullptr;
        }
    };

    Node* head;
    int size;

public:

    // Constructor
    IncidentLinkedList()
    {
        head = nullptr;
        size = 0;
    }

    // Prevent accidental shallow copying
    IncidentLinkedList(const IncidentLinkedList&) = delete;
    IncidentLinkedList& operator=(const IncidentLinkedList&) = delete;

    // Destructor
    ~IncidentLinkedList()
    {
        clear();
    }

    // Check whether list is empty
    bool isEmpty()
    {
        return head == nullptr;
    }

    // Insert at beginning
    void insertAtBeginning(Incident incident)
    {
        Node* newNode = new Node(incident);

        newNode->next = head;
        head = newNode;

        size++;

        cout << "Incident inserted at beginning.\n";
    }

    // Insert at end
    void insertAtEnd(Incident incident)
    {
        Node* newNode = new Node(incident);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;

            while (temp->next != nullptr)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        size++;

        cout << "Incident inserted at end.\n";
    }

    // Insert at specific position (zero-based)
    void insertAtPosition(int position, Incident incident)
    {
        if (position < 0 || position > size)
        {
            cout << "Invalid position.\n";
            return;
        }

        if (position == 0)
        {
            insertAtBeginning(incident);
            return;
        }

        Node* temp = head;

        for (int i = 0; i < position - 1; i++)
        {
            temp = temp->next;
        }

        Node* newNode = new Node(incident);

        newNode->next = temp->next;
        temp->next = newNode;

        size++;

        cout << "Incident inserted at position "
             << position << ".\n";
    }

    // Search incident by ID
    Node* searchNode(int id)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.id == id)
            {
                return temp;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    // Public search function
    bool search(int id)
    {
        Node* result = searchNode(id);

        return result != nullptr;
    }

    // Update incident
    void update(int id, Incident updatedIncident)
    {
        Node* temp = searchNode(id);

        if (temp == nullptr)
        {
            cout << "Incident not found.\n";
            return;
        }

        if (updatedIncident.id != id &&
            search(updatedIncident.id))
        {
            cout << "Duplicate incident ID.\n";
            return;
        }

        temp->data = updatedIncident;

        cout << "Incident updated successfully.\n";
    }

    // Delete from beginning
    void deleteFromBeginning()
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;

        head = head->next;

        delete temp;

        size--;

        cout << "First incident deleted.\n";
    }

    // Delete from end
    void deleteFromEnd()
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        if (head->next == nullptr)
        {
            delete head;
            head = nullptr;
        }
        else
        {
            Node* temp = head;

            while (temp->next->next != nullptr)
            {
                temp = temp->next;
            }

            delete temp->next;
            temp->next = nullptr;
        }

        size--;

        cout << "Last incident deleted.\n";
    }

    // Delete incident by ID
    void remove(int id)
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        if (head->data.id == id)
        {
            deleteFromBeginning();
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr &&
               temp->next->data.id != id)
        {
            temp = temp->next;
        }

        if (temp->next == nullptr)
        {
            cout << "Incident not found.\n";
            return;
        }

        Node* nodeToDelete = temp->next;

        temp->next = nodeToDelete->next;

        delete nodeToDelete;

        size--;

        cout << "Incident deleted successfully.\n";
    }

    // Display all incidents
    void display()
    {
        if (head == nullptr)
        {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;

        while (temp != nullptr)
        {
            displayIncident(temp->data);

            temp = temp->next;
        }
    }

    // Get total nodes
    int getSize()
    {
        return size;
    }

    // Clear entire list
    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;

            head = head->next;

            delete temp;
        }

        size = 0;
    }

    // Estimate node storage (excluding string allocations)
    size_t getEstimatedMemory()
    {
        return sizeof(*this) + size * sizeof(Node);
    }
};


int main()
{
    IncidentLinkedList incidents;

    Incident a = {
        101, "Flood", "Islamabad", 5, 250, "Pending"
    };

    Incident b = {
        102, "Earthquake", "Rawalpindi", 4, 150, "Active"
    };

    Incident c = {
        103, "Fire", "Lahore", 3, 80, "Pending"
    };

    // Insert incidents
    incidents.insertAtEnd(a);
    incidents.insertAtEnd(b);
    incidents.insertAtBeginning(c);

    cout << "\nAll Incidents:\n";
    incidents.display();

    // Search
    cout << "\nSearching ID 102:\n";

    if (incidents.search(102))
        cout << "Incident found!\n";
    else
        cout << "Incident not found!\n";

    // Delete
    cout << "\nDeleting ID 101:\n";
    incidents.remove(101);

    // Display updated list
    cout << "\nUpdated Linked List:\n";
    incidents.display();

    // Information
    cout << "\nTotal Nodes: "
         << incidents.getSize() << endl;

    cout << "Estimated Memory: "
         << incidents.getEstimatedMemory()
         << " bytes\n";

    return 0;
}
