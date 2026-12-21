#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <limits>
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

string readText(string prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (value.empty())
        {
            cout << "Input cannot be empty. Try again.\n";
            continue;
        }

        bool hasLetter = false;

        for (char ch : value)
        {
            if (isalpha(static_cast<unsigned char>(ch)))
            {
                hasLetter = true;
                break;
            }
        }

        if (!hasLetter)
        {
            cout << "Please enter alphabetic text.\n";
            continue;
        }

        return value;
    }
}

int readInt(string prompt, int minValue, int maxValue)
{
    string input;
    int value;

    while (true)
    {
        cout << prompt;
        getline(cin, input);

        stringstream ss(input);
        char extra;

        if (ss >> value && !(ss >> extra))
        {
            if (value >= minValue && value <= maxValue)
            {
                return value;
            }
        }

        cout << "Invalid input! Enter a number between "
             << minValue << " and " << maxValue << ".\n";
    }
}
string readStatus()
{
    string status;

    while (true)
    {
        cout << "\nSelect Incident Status:\n";
        cout << "1. Pending\n";
        cout << "2. In Progress\n";
        cout << "3. Resolved\n";

        int choice = readInt("Enter your choice: ", 1, 3);

        switch (choice)
        {
            case 1:
                return "Pending";

            case 2:
                return "In Progress";

            case 3:
                return "Resolved";
        }
    }
}

Incident readIncident()
{
    Incident incident;

    incident.id = readInt("Enter Incident ID: ", 1, 1000000);

    incident.type = readText("Enter Incident Type: ");

    incident.location = readText("Enter Location: ");

    incident.severity = readInt("Enter Severity (1-5): ", 1, 5);

    incident.affectedPeople = readInt("Enter Affected People: ", 0, 1000000);

    incident.status = readStatus();

    return incident;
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
   IncidentArray(int initialCapacity = 2)
{
    if (initialCapacity <= 0)
        initialCapacity = 2;

    capacity = initialCapacity;
    size = 0;

    arr = new Incident[capacity];
}


    // Prevent accidental shallow copying
IncidentArray(const IncidentArray&) = delete;
IncidentArray& operator=(const IncidentArray&) = delete;


    // Destructor
    ~IncidentArray()
    {
        delete[] arr;
    }

    Incident getIncident(int index)
{
    if (index < 0 || index >= size)
    {
        return Incident{};
    }

    return arr[index];
}
    // Insert incident at end

void insert(Incident incident)
{
    // Check for duplicate ID
    if (search(incident.id) != -1)
    {
        cout << "Duplicate incident ID! Cannot insert.\n";
        return;
    }

    if (size == capacity)
    {
        resize();
    }

    arr[size] = incident;
    size++;

    cout << "Incident inserted successfully.\n";
}


    // Insert at specific position
    // Insert at specific position
void insertAt(int position, Incident incident)
{
    if (position < 0 || position > size)
    {
        cout << "Invalid position.\n";
        return;
    }

    // Check for duplicate ID
    for (int i = 0; i < size; i++)
    {
        if (arr[i].id == incident.id)
        {
            cout << "Incident ID already exists.\n";
            return;
        }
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
    // Check for duplicate ID
   if (search(incident.id))
    {
        cout << "Duplicate Incident ID! Cannot insert.\n";
        return;
    }

    Node* newNode = new Node(incident);

    newNode->next = head;
    head = newNode;

    size++;

    cout << "Incident inserted at beginning.\n";
}
  // Insert at end
void insertAtEnd(Incident incident)
{
    // Check for duplicate ID
   if (search(incident.id))
    {
        cout << "Duplicate Incident ID! Cannot insert.\n";
        return;
    }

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
 // Insert at specific position
void insertAtPosition(int position, Incident incident)
{
    if (position < 0 || position > size)
    {
        cout << "Invalid position.\n";
        return;
    }

    // Check for duplicate ID
    if (search(incident.id))
    {
        cout << "Duplicate Incident ID! Cannot insert.\n";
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

enum ActionType
{
    ADD,
    DELETE,
    UPDATE
};

struct HistoryRecord
{
    ActionType action;

    Incident oldIncident;
    Incident newIncident;
};


class IncidentStack
{
private:
    HistoryRecord* arr;
    int capacity;
    int topIndex;

    // Resize stack when full
    void resize()
    {
        int newCapacity = capacity * 2;

        HistoryRecord* newArr =
            new HistoryRecord[newCapacity];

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
        if (initialCapacity <= 0)
            initialCapacity = 5;

        capacity = initialCapacity;
        topIndex = -1;

        arr = new HistoryRecord[capacity];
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

    // Push history record
    void push(HistoryRecord record)
    {
        if (topIndex == capacity - 1)
        {
            resize();
        }

        arr[++topIndex] = record;

        cout << "Operation saved in history.\n";
    }

    // Pop history record
    bool pop(HistoryRecord& record)
    {
        if (isEmpty())
        {
            cout << "Stack is empty.\n";
            return false;
        }

        record = arr[topIndex];
        topIndex--;

        return true;
    }

    // Peek top history record
    bool peek(HistoryRecord& record)
    {
        if (isEmpty())
        {
            cout << "Stack is empty.\n";
            return false;
        }

        record = arr[topIndex];

        return true;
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
            cout << "\nOperation: ";

            switch (arr[i].action)
            {
                case ADD:
                    cout << "ADD";
                    break;

                case DELETE:
                    cout << "DELETE";
                    break;

                case UPDATE:
                    cout << "UPDATE";
                    break;
            }

            cout << "\n";

            cout << "Previous Incident:\n";
            displayIncident(arr[i].oldIncident);

            cout << "New Incident:\n";
            displayIncident(arr[i].newIncident);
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
        return sizeof(*this) +
               capacity * sizeof(HistoryRecord);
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


class IncidentBST
{
private:

    // Tree Node
    struct Node
    {
        Incident data;
        Node* left;
        Node* right;

        Node(Incident incident)
        {
            data = incident;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int nodeCount;

    // Recursive insertion
    Node* insertNode(Node* node, Incident incident, bool& inserted)
    {
        if (node == nullptr)
        {
            inserted = true;
            return new Node(incident);
        }

        if (incident.id < node->data.id)
        {
            node->left = insertNode(
                node->left, incident, inserted
            );
        }
        else if (incident.id > node->data.id)
        {
            node->right = insertNode(
                node->right, incident, inserted
            );
        }
        else
        {
            inserted = false;
        }

        return node;
    }

    // Recursive searching
    Node* searchNode(Node* node, int id)
    {
        if (node == nullptr || node->data.id == id)
        {
            return node;
        }

        if (id < node->data.id)
        {
            return searchNode(node->left, id);
        }

        return searchNode(node->right, id);
    }

    // Find minimum node
    Node* findMin(Node* node)
    {
        if (node == nullptr)
            return nullptr;

        while (node->left != nullptr)
        {
            node = node->left;
        }

        return node;
    }

    // Find maximum node
    Node* findMax(Node* node)
    {
        if (node == nullptr)
            return nullptr;

        while (node->right != nullptr)
        {
            node = node->right;
        }

        return node;
    }

    // Recursive deletion
    Node* deleteNode(Node* node, int id, bool& deleted)
    {
        if (node == nullptr)
            return nullptr;

        if (id < node->data.id)
        {
            node->left = deleteNode(
                node->left, id, deleted
            );
        }
        else if (id > node->data.id)
        {
            node->right = deleteNode(
                node->right, id, deleted
            );
        }
        else
        {
            deleted = true;

            // Case 1: No child
            if (node->left == nullptr &&
                node->right == nullptr)
            {
                delete node;
                return nullptr;
            }

            // Case 2: Only right child
            if (node->left == nullptr)
            {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Case 2: Only left child
            if (node->right == nullptr)
            {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children
            Node* successor = findMin(node->right);

            node->data = successor->data;

            bool successorDeleted = false;

            node->right = deleteNode(
                node->right,
                successor->data.id,
                successorDeleted
            );
        }

        return node;
    }

    // Inorder: Left, Root, Right
    void inorder(Node* node)
    {
        if (node == nullptr)
            return;

        inorder(node->left);
        displayIncident(node->data);
        inorder(node->right);
    }

    // Preorder: Root, Left, Right
    void preorder(Node* node)
    {
        if (node == nullptr)
            return;

        displayIncident(node->data);
        preorder(node->left);
        preorder(node->right);
    }

    // Postorder: Left, Right, Root
    void postorder(Node* node)
    {
        if (node == nullptr)
            return;

        postorder(node->left);
        postorder(node->right);
        displayIncident(node->data);
    }

    // Calculate height
    int calculateHeight(Node* node)
    {
        if (node == nullptr)
            return 0;

        int leftHeight = calculateHeight(node->left);
        int rightHeight = calculateHeight(node->right);

        return 1 + max(leftHeight, rightHeight);
    }

    // Count nodes recursively
    int countNodes(Node* node)
    {
        if (node == nullptr)
            return 0;

        return 1 + countNodes(node->left)
                 + countNodes(node->right);
    }

    // Delete entire tree
    void clearTree(Node* node)
    {
        if (node == nullptr)
            return;

        clearTree(node->left);
        clearTree(node->right);

        delete node;
    }

public:

    // Constructor
    IncidentBST()
    {
        root = nullptr;
        nodeCount = 0;
    }

    // Prevent shallow copying
    IncidentBST(const IncidentBST&) = delete;
    IncidentBST& operator=(const IncidentBST&) = delete;

    // Destructor
    ~IncidentBST()
    {
        clear();
    }

    // Insert incident
    void insert(Incident incident)
    {
        bool inserted = false;

        root = insertNode(root, incident, inserted);

        if (inserted)
        {
            nodeCount++;
            cout << "Incident inserted successfully.\n";
        }
        else
        {
            cout << "Duplicate Incident ID.\n";
        }
    }

    // Search incident
    bool search(int id)
    {
        Node* result = searchNode(root, id);

        if (result != nullptr)
        {
            cout << "Incident found:\n";
            displayIncident(result->data);
            return true;
        }

        cout << "Incident not found.\n";
        return false;
    }

    // Update incident
    void update(int id, Incident updatedIncident)
    {
        Node* result = searchNode(root, id);

        if (result == nullptr)
        {
            cout << "Incident not found.\n";
            return;
        }

        if (updatedIncident.id != id &&
            searchNode(root, updatedIncident.id) != nullptr)
        {
            cout << "Duplicate Incident ID.\n";
            return;
        }

        // Remove old key and insert updated record
        Incident oldRecord = result->data;

        bool deleted = false;
        root = deleteNode(root, id, deleted);

        nodeCount--;

        bool inserted = false;
        root = insertNode(root, updatedIncident, inserted);

        if (inserted)
        {
            nodeCount++;
            cout << "Incident updated successfully.\n";
        }
        else
        {
            // Restore old record if insertion fails
            root = insertNode(root, oldRecord, inserted);
            nodeCount++;
            cout << "Update failed. Original record restored.\n";
        }
    }

    // Delete incident
    void remove(int id)
    {
        bool deleted = false;

        root = deleteNode(root, id, deleted);

        if (deleted)
        {
            nodeCount--;
            cout << "Incident deleted successfully.\n";
        }
        else
        {
            cout << "Incident not found.\n";
        }
    }

    // Inorder traversal
    void displayInorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nInorder Traversal:\n";
        inorder(root);
    }

    // Preorder traversal
    void displayPreorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nPreorder Traversal:\n";
        preorder(root);
    }

    // Postorder traversal
    void displayPostorder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nPostorder Traversal:\n";
        postorder(root);
    }

    // Find minimum incident
    void displayMinimum()
    {
        Node* result = findMin(root);

        if (result == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nMinimum Incident ID:\n";
        displayIncident(result->data);
    }

    // Find maximum incident
    void displayMaximum()
    {
        Node* result = findMax(root);

        if (result == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nMaximum Incident ID:\n";
        displayIncident(result->data);
    }

    // Get tree height
    int getHeight()
    {
        return calculateHeight(root);
    }

    // Get total nodes
    int getSize()
    {
        return nodeCount;
    }

    // Check empty
    bool isEmpty()
    {
        return root == nullptr;
    }

    // Clear tree
    void clear()
    {
        clearTree(root);

        root = nullptr;
        nodeCount = 0;
    }

    // Estimate node storage
    size_t getEstimatedMemory()
    {
        return sizeof(*this) +
               nodeCount * sizeof(Node);
    }
};

void testStack()
{
    IncidentStack history;

    Incident a = {
        101, "Flood", "Swat", 4, 100, "Pending"
    };

    Incident b = {
        102, "Fire", "Lahore", 3, 50, "Active"
    };

    HistoryRecord record1 = {
        ADD, {}, a
    };

    HistoryRecord record2 = {
        DELETE, b, {}
    };

    cout << "\n--- PUSH OPERATIONS ---\n";

    history.push(record1);
    history.push(record2);

    cout << "\n--- DISPLAY STACK ---\n";
    history.display();

    cout << "\nStack Size: "
         << history.getSize() << endl;

    cout << "\n--- PEEK OPERATION ---\n";

    HistoryRecord topRecord;

    if (history.peek(topRecord))
    {
        cout << "Top operation: ";

        if (topRecord.action == ADD)
            cout << "ADD\n";
        else if (topRecord.action == DELETE)
            cout << "DELETE\n";
        else
            cout << "UPDATE\n";
    }

    cout << "\n--- POP OPERATION ---\n";

    HistoryRecord removedRecord;

    if (history.pop(removedRecord))
    {
        cout << "Removed operation successfully.\n";
    }

    cout << "\nRemaining Stack Size: "
         << history.getSize() << endl;
}

int main()
{
    IncidentArray incidents;
    IncidentStack history;

    int choice;
    int id;

    do
    {
        cout << "\n========== Intelligent Disaster- ARRAY MODULE ==========\n";
        cout << "1. Add Incident\n";
        cout << "2. Display All Incidents\n";
        cout << "3. Search Incident\n";
        cout << "4. Update Incident\n";
        cout << "5. Delete Incident\n";
        cout << "6. Display Array Information\n";
        cout << "7. Undo Last Operation\n";
        cout << "8. Display Operation History\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice)
        {
            case 1:
        {
    cout << "\n--- Add New Incident ---\n";

    Incident newIncident = readIncident();

    if (incidents.search(newIncident.id) != -1)
    {
        cout << "Duplicate incident ID!\n";
        break;
    }

    incidents.insert(newIncident);

    HistoryRecord record = {
        ADD, {}, newIncident
    };

    history.push(record);

    break;
}

            case 2:
            {
                cout << "\n--- All Incidents ---\n";
                incidents.display();

                break;
            }

            case 3:
            {
                cout << "\nEnter Incident ID to search: ";
                cin >> id;

                int index = incidents.search(id);

                if (index != -1)
                {
                    cout << "\nIncident Found:\n";
                    displayIncident(incidents.getIncident(index)); // Remove this line
                }
                else
                {
                    cout << "Incident not found.\n";
                }

                break;
            }

        case 4:
{
    cout << "\nEnter ID of incident to update: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Check whether incident exists
    int index = incidents.search(id);

    if (index == -1)
    {
        cout << "Incident not found.\n";
        break;
    }

    // Save old information before updating
    Incident oldIncident = incidents.getIncident(index);

    cout << "\nEnter updated information:\n";

    Incident updatedIncident;

    updatedIncident.id = id;
    updatedIncident.type = readText("Enter Incident Type: ");
    updatedIncident.location = readText("Enter Location: ");
    updatedIncident.severity = readInt("Enter Severity (1-5): ", 1, 5);
    updatedIncident.affectedPeople = readInt("Enter Affected People: ", 0, 1000000);
    updatedIncident.status = readStatus();

    incidents.update(id, updatedIncident);

    // Save update operation in history
    HistoryRecord record = {
        UPDATE, oldIncident, updatedIncident
    };

    history.push(record);

    cout << "Update operation saved in history.\n";

    break;
}
            case 5:
{
    cout << "\nEnter Incident ID to delete: ";
    cin >> id;

    int index = incidents.search(id);

    if (index == -1)
    {
        cout << "Incident not found.\n";
        break;
    }

    Incident deletedIncident = incidents.getIncident(index);

    incidents.remove(id);

    HistoryRecord record = {
        DELETE, deletedIncident, {}
    };

    history.push(record);

    break;
}

            case 6:
            {
                cout << "\nTotal Incidents: "
                     << incidents.getSize() << endl;

                cout << "Array Capacity: "
                     << incidents.getCapacity() << endl;

                cout << "Array Empty: "
                     << (incidents.isEmpty() ? "Yes" : "No")
                     << endl;

                break;
            }
        
            case 7:
{
    HistoryRecord record;

    if (!history.pop(record))
        break;

    switch (record.action)
    {
        case ADD:
            incidents.remove(record.newIncident.id);
            cout << "Undo successful: Added incident removed.\n";
            break;

        case DELETE:
            incidents.insert(record.oldIncident);
            cout << "Undo successful: Deleted incident restored.\n";
            break;

        case UPDATE:
            incidents.remove(record.newIncident.id);
            incidents.insert(record.oldIncident);
            cout << "Undo successful: Previous information restored.\n";
            break;
            }

         break;
        }  
        case 8:
        {
            history.display();
            break;
        }    
            case 0:
                cout << "\nExiting RAABTA Array Module.\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
