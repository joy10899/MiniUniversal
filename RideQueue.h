// ---------------------------------------------------------
// 1. THE QUEUE (Harry Potter Ride Line)
// ---------------------------------------------------------
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct GuestNode
{
    string name;
    int ticketNumber;
    GuestNode *next;

    GuestNode(string n, int t) : name(n), ticketNumber(t), next(nullptr) {}
};

class RideQueue
{
public:
    GuestNode *front;
    GuestNode *rear;
    int count;

    RideQueue() : front(nullptr), rear(nullptr), count(0) {}

    // Enqueue: Add to the BACK
    void joinLine(string name, int ticket)
    {
        GuestNode *newGuest = new GuestNode(name, ticket);
        if (rear == nullptr)
        {
            front = rear = newGuest;
        }
        else
        {
            rear->next = newGuest;
            rear = newGuest;
        }
        count++;
    }

    // Dequeue: Remove from the FRONT
    string admitGuest()
    {
        if (front == nullptr)
            return "Line is Empty";

        GuestNode *temp = front;
        string guestName = temp->name;

        front = front->next;
        if (front == nullptr)
        {
            rear = nullptr;
        }

        delete temp;
        count--;
        return guestName + " is now on the ride!";
    }

    // Helper for GUI: Get all names to draw the line
    vector<string> getLineVisualization()
    {
        vector<string> line;
        GuestNode *curr = front;
        while (curr != nullptr)
        {
            line.push_back(curr->name + " (#" + to_string(curr->ticketNumber) + ")");
            curr = curr->next;
        }
        return line;
    }

    int getLength() { return count; }
};