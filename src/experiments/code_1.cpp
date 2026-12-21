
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

int main()
{
    // Create a sample incident
    Incident incident1;

    incident1.id = 101;
    incident1.type = "Flood";
    incident1.location = "Islamabad";
    incident1.severity = 5;
    incident1.affectedPeople = 250;
    incident1.status = "Pending";

    // Display incident
    displayIncident(incident1);

    return 0;
}
