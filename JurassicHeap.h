#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// The "Emergency" Data Object
struct Alert
{
    string description;
    int dangerLevel; // 1-100. 100 = T-Rex, 1 = Spilled Ice Cream

    Alert(string desc, int level) : description(desc), dangerLevel(level) {}
};

class JurassicHeap
{
public:
    vector<Alert> heap;

    // Helper: Calculate parent index
    int parent(int i) { return (i - 1) / 2; }

    // Helper: Calculate left child index
    int leftChild(int i) { return (2 * i) + 1; }

    // Helper: Calculate right child index
    int rightChild(int i) { return (2 * i) + 2; }

    // "Bubble Up": Used when adding a new alert.
    // Move the alert UP the tree until it's below a higher priority parent.
    void heapifyUp(int index)
    {
        while (index > 0 && heap[parent(index)].dangerLevel < heap[index].dangerLevel)
        {
            swap(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }

    // "Sink Down": Used when removing the top alert.
    // Move the new root DOWN until it's above lower priority children.
    void heapifyDown(int index)
    {
        int maxIndex = index;
        int l = leftChild(index);
        int r = rightChild(index);

        // Is Left Child more dangerous than current max?
        if (l < heap.size() && heap[l].dangerLevel > heap[maxIndex].dangerLevel)
            maxIndex = l;

        // Is Right Child more dangerous than current max?
        if (r < heap.size() && heap[r].dangerLevel > heap[maxIndex].dangerLevel)
            maxIndex = r;

        // If one of the children is bigger, swap and continue sinking
        if (index != maxIndex)
        {
            swap(heap[index], heap[maxIndex]);
            heapifyDown(maxIndex);
        }
    }

    // Add a new emergency (Push)
    void reportEmergency(string desc, int level)
    {
        Alert newAlert(desc, level);
        // Add to end
        heap.push_back(newAlert);
        // Fix order
        heapifyUp(heap.size() - 1);
    }

    // Fix the worst problem (Pop Max)
    void resolveEmergency()
    {
        if (heap.empty())
            return;

        // Move the last item to the root (overwrite the max)
        heap[0] = heap.back();
        heap.pop_back();

        // Sink it down to its correct position
        heapifyDown(0);
    }

    // Peek at the current worst problem (for GUI display)
    Alert getCurrentThreat()
    {
        if (heap.empty())
            return Alert("All Clear", 0);
        return heap[0];
    }

    // Helper for GUI: Get all alerts to show in a list
    vector<Alert> getAllAlerts()
    {
        return heap;
    }
};