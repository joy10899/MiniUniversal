// ---------------------------------------------------------
// 2. THE STACK (Mummy Track Builder)
// ---------------------------------------------------------

#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct TrackPiece
{
    string type;      // "Left Turn", "Loop", "Straight"
    TrackPiece *next; // In a stack, 'next' points down to the item below it

    TrackPiece(string t) : type(t), next(nullptr) {}
};

class TrackStack
{
public:
    TrackPiece *top;

    TrackStack() : top(nullptr) {}

    // Push: Add to the TOP
    void addPiece(string type)
    {
        TrackPiece *newPiece = new TrackPiece(type);
        newPiece->next = top;
        top = newPiece;
    }

    // Pop: Remove from the TOP
    void undoLastPiece()
    {
        if (top == nullptr)
            return;

        TrackPiece *temp = top;
        top = top->next;
        delete temp;
    }

    // Helper for GUI: Get list from Top to Bottom
    vector<string> getTrackCurrentState()
    {
        vector<string> tracks;
        TrackPiece *curr = top;
        while (curr != nullptr)
        {
            tracks.push_back(curr->type);
            curr = curr->next;
        }
        return tracks;
    }
};