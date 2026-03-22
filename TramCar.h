#include <iostream>
#include <string>
#include <vector>

struct TramCar
{
    int carID;
    // Type can be "Regular", "VIP", "Maintenance"
    std::string type;
    TramCar *next;
    TramCar(int id, std::string t) : carID(id), type(t), next(nullptr) {}
};

class StudioTourTram
{
private:
    TramCar *head;
    TramCar *tail;

public:
    StudioTourTram() : head(nullptr), tail(nullptr) {}

    // Add a car to the end of the tram
    void addCar(int id, std::string type)
    {
        TramCar *newCar = new TramCar(id, type);
        if (!head)
        {
            head = tail = newCar;
        }
        else
        {
            tail->next = newCar;
            tail = newCar;
        }
    }

    // Remove the last car from the tram
    void removeLastCar()
    {
        if (!head)
            return;
        if (head == tail)
        {
            delete head;
            head = tail = nullptr;
            return;
        }

        TramCar *temp = head;
        while (temp->next != tail)
        {
            temp = temp->next;
        }
        delete tail;
        tail = temp;
        tail->next = nullptr;
    }

    // Helper to get data for GUI to draw
    std::vector<std::string> getTramVisualization()
    {
        std::vector<std::string> displayList;
        TramCar *current = head;
        while (current)
        {
            displayList.push_back("[ Car ID: #" + std::to_string(current->carID) + ", Type: " + current->type + " ]");
            current = current->next;
        }
        return displayList;
    }
};
