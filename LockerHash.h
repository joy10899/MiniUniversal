#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <stdexcept>
using namespace std;

struct LockerItem
{
    string guestName;
    string item;

    // Constructor
    LockerItem(string n, string i) : guestName(n), item(i) {}
};

class LockerHashTable
{
public:
    // The Hash Fuction converts a guest's name into an index for the table
    int hashFunction(string key)
    {
        int sum = 0;
        for (char c : key)
        {
            sum += c;
        }
        return sum % TABLE_SIZE;
    }

    static const int TABLE_SIZE = 10;
    list<LockerItem> table[TABLE_SIZE];
    // Check-in Bag (insert)
    void checkIn(string name, string item)
    {
        int index = hashFunction(name);
        // Push the bag into the list of that index
        table[index].push_back(LockerItem{name, item});
    }

    // Find Bag
    string retrieveItem(string name)
    {
        int index = hashFunction(name);

        for (const auto &entry : table[index])
        {
            if (entry.guestName == name)
            {
                return "Found at Bucket " + to_string(index) + ": " + entry.item;
            }
        }
        return "Item not found.";
    }

    // Remove Bag
    void checkOut(string name)
    {
        int index = hashFunction(name);

        // List Removal with lamda
        table[index].remove_if([&name](const LockerItem &item)
                               { return item.guestName == name; });
    }

    // Helper for GUI: Returns the whole table structure
    // String format: "Bucket 0: [James] -> [Bob]"
    std::vector<std::string> getVisualization()
    {
        std::vector<std::string> display;
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            std::string line = "Locker Bank " + std::to_string(i) + ": ";
            if (table[i].empty())
            {
                line += "(Empty)";
            }
            else
            {
                for (const auto &item : table[i])
                {
                    line += "[" + item.guestName + "] -> ";
                }
                line += "END";
            }
            display.push_back(line);
        }
        return display;
    }
};
