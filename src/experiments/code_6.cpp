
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


class IncidentStack
{
private:
    Incident* arr;
    int capacity;
    int topIndex;

    // Resize stack when full
    void resize()
    {
        int newCapacity = capacity * 2;

        Incident* newArr = new Incident[newCapacity];

        for (int i = 0; i <= topIndex; i++)
        {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
    }

public:

    // Constructor
    IncidentStack(int initialCapacity = 5)
    {
        capacity = initialCapacity;
        topIndex = -1;

        arr = new Incident[capacity];
    }

    // Prevent shallow copying
    IncidentStack(const IncidentStack&) = delete;
    IncidentStack& operator=(const IncidentStack&) = delete;

    // Destructor
    ~IncidentStack()
    {
        delete[] arr;
    }

    // Check empty
    bool isEmpty()
    {
        return topIndex == -1;
    }

    // Check full
    bool isFull()
    {
        return topIndex == capacity - 1;
    }

    // Push incident
    void push(Incident incident)
    {
        if (isFull())
        {
            resize();
        }

        topIndex++;

        arr[topIndex] = incident;

        cout << "Incident pushed successfully.\n";
    }

    // Pop incident
    void pop()
    {
        if (isEmpty())
        {
            cout << "Stack is empty.\n";
            return;
        }

        cout << "Removed Incident ID: "
             << arr[topIndex].id << endl;

        topIndex--;
    }

    // Peek top incident
    void peek()
    {
        if (isEmpty())
        {
            cout << "Stack is empty.\n";
            return;
        }

        cout << "\nTop Incident:\n";

        displayIncident(arr[topIndex]);
    }

    // Display stack
    void display()
    {
        if (isEmpty())
        {
            cout << "Stack is empty.\n";
            return;
        }

        cout << "\nStack (Top to Bottom):\n";

        for (int i = topIndex; i >= 0; i--)
        {
            displayIncident(arr[i]);
        }
    }

    // Get size
    int getSize()
    {
        return topIndex + 1;
    }

    // Clear stack
    void clear()
    {
        topIndex = -1;
        cout << "Stack cleared.\n";
    }

    // Estimated allocated array memory
    size_t getEstimatedMemory()
    {
        return sizeof(*this) + capacity * sizeof(Incident);
    }
};



class IncidentQueue
{
private:
    Incident* arr;
    int capacity;
    int frontIndex;
    int count;

    // Resize circular queue
    void resize()
    {
        int newCapacity = capacity * 2;

        Incident* newArr = new Incident[newCapacity];

        // Copy elements in correct FIFO order
        for (int i = 0; i < count; i++)
        {
            int oldIndex = (frontIndex + i) % capacity;
            newArr[i] = arr[oldIndex];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
        frontIndex = 0;
    }

public:

    // Constructor
    IncidentQueue(int initialCapacity = 5)
    {
        if (initialCapacity < 1)
            initialCapacity = 5;

        capacity = initialCapacity;
        frontIndex = 0;
        count = 0;

        arr = new Incident[capacity];
    }

    // Prevent shallow copying
    IncidentQueue(const IncidentQueue&) = delete;
    IncidentQueue& operator=(const IncidentQueue&) = delete;

    // Destructor
    ~IncidentQueue()
    {
        delete[] arr;
    }

    // Check empty
    bool isEmpty()
    {
        return count == 0;
    }

    // Check full
    bool isFull()
    {
        return count == capacity;
    }

    // Add request
    void enqueue(Incident incident)
    {
        if (isFull())
        {
            resize();
        }

        int rearIndex = (frontIndex + count) % capacity;

        arr[rearIndex] = incident;

        count++;

        cout << "Request added successfully.\n";
    }

    // Remove front request
    void dequeue()
    {
        if (isEmpty())
        {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Processed Incident ID: "
             << arr[frontIndex].id << endl;

        frontIndex = (frontIndex + 1) % capacity;

        count--;
    }

    // View front request
    bool getFront(Incident& result)
    {
        if (isEmpty())
        {
            cout << "Queue is empty.\n";
            return false;
        }

        result = arr[frontIndex];

        return true;
    }

    // View rear request
    bool getRear(Incident& result)
    {
        if (isEmpty())
        {
            cout << "Queue is empty.\n";
            return false;
        }

        int rearIndex = (frontIndex + count - 1) % capacity;

        result = arr[rearIndex];

        return true;
    }

    // Display all requests
    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "\nPending Emergency Requests:\n";

        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % capacity;

            displayIncident(arr[index]);
        }
    }

    // Get total requests
    int getSize()
    {
        return count;
    }

    // Get capacity
    int getCapacity()
    {
        return capacity;
    }

    // Clear queue
    void clear()
    {
        frontIndex = 0;
        count = 0;

        cout << "Queue cleared.\n";
    }

    // Estimate allocated array memory
    size_t getEstimatedMemory()
    {
        return sizeof(*this) + capacity * sizeof(Incident);
    }
};



int main()
{
    IncidentQueue emergencyQueue;

    Incident a = {
        101, "Flood", "Islamabad", 5, 250, "Pending"
    };

    Incident b = {
        102, "Earthquake", "Rawalpindi", 4, 150, "Pending"
    };

    Incident c = {
        103, "Fire", "Lahore", 3, 80, "Pending"
    };

    // Add requests
    emergencyQueue.enqueue(a);
    emergencyQueue.enqueue(b);
    emergencyQueue.enqueue(c);

    // Display queue
    emergencyQueue.display();

    // View front
    Incident temp;

    cout << "\nFront Request:\n";

    if (emergencyQueue.getFront(temp))
        displayIncident(temp);

    // View rear
    cout << "\nRear Request:\n";

    if (emergencyQueue.getRear(temp))
        displayIncident(temp);

    // Remove first request
    cout << "\nProcessing Request:\n";
    emergencyQueue.dequeue();

    // Display updated queue
    cout << "\nUpdated Queue:\n";
    emergencyQueue.display();

    cout << "\nTotal Requests: "
         << emergencyQueue.getSize() << endl;

    return 0;
}
