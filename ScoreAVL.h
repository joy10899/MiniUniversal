#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

// The Node
struct ScoreNode
{
    int score;   // The Key
    string name; // The Value
    ScoreNode *left;
    ScoreNode *right;
    int height; // Needed to check balance

    ScoreNode(int s, string n) : score(s), name(n), left(nullptr), right(nullptr), height(1) {}
};

class ScoreAVL
{
public:
    ScoreNode *root;

    // Helper: Get height safely (handles nullptr)
    int height(ScoreNode *N)
    {
        if (N == nullptr)
            return 0;
        return N->height;
    }

    // Helper: Get Balance factor (Left height - Right height)
    int getBalance(ScoreNode *N)
    {
        if (N == nullptr)
            return 0;
        return height(N->left) - height(N->right);
    }

    // --- The Magic: Rotations ---
    // Perform when Right side is too heavy
    ScoreNode *leftRotate(ScoreNode *x)
    {
        ScoreNode *y = x->right;
        ScoreNode *T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y; // New root
    }

    // Perform when Left side is too heavy
    ScoreNode *rightRotate(ScoreNode *y)
    {
        ScoreNode *x = y->left;
        ScoreNode *T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x; // New root
    }

    // Recursive Insert
    ScoreNode *insert(ScoreNode *node, int score, string name)
    {
        // 1. Normal BST Insertion
        if (node == nullptr)
            return new ScoreNode(score, name);

        if (score < node->score)
            node->left = insert(node->left, score, name);
        else if (score > node->score)
            node->right = insert(node->right, score, name);
        else
            return node; // No duplicate scores allowed in this simple version

        // 2. Update Height of this ancestor node
        node->height = 1 + max(height(node->left), height(node->right));

        // 3. Get Balance Factor to check if it became unbalanced
        int balance = getBalance(node);

        // 4. If unbalanced, there are 4 cases:

        // Case 1: Left Left
        if (balance > 1 && score < node->left->score)
            return rightRotate(node);

        // Case 2: Right Right
        if (balance < -1 && score > node->right->score)
            return leftRotate(node);

        // Case 3: Left Right
        if (balance > 1 && score > node->left->score)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Case 4: Right Left
        if (balance < -1 && score < node->right->score)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Helper: Reverse In-Order Traversal (Highest to Lowest)
    void getLeaderboard(ScoreNode *node, vector<string> &list)
    {
        if (node != nullptr)
        {
            getLeaderboard(node->right, list); // Visit Right (High scores) first
            list.push_back(to_string(node->score) + " - " + node->name);
            getLeaderboard(node->left, list); // Visit Left (Low scores) last
        }
    }

    ScoreAVL() : root(nullptr) {}

    void addScore(int score, string name)
    {
        root = insert(root, score, name);
    }

    // Get the sorted string list for your GUI
    vector<string> getSortedList()
    {
        vector<string> list;
        getLeaderboard(root, list);
        return list;
    }
};