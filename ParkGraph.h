#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

class ParkGraph
{
public:
    // Map location name to list of neighbors
    map<string, vector<string>> adjList;

    // Add Location
    void addLocation(string name)
    {

        // Location does not exist yet
        if (adjList.find(name) == adjList.end())
        {
            adjList[name] = vector<string>();
        }
    }

    // Add Path (edge) - Undirected (Walk both ways)
    void addPath(string from, string to)
    {
        // Ensure locations exist
        addLocation(from);
        addLocation(to);

        adjList[from].push_back(to);
        adjList[to].push_back(from);
    }

    // Find the shortest path using BFS
    // Returns a list of locations: "Entrance" -> "Lower Lot" -> "Mario Kart"
    vector<string> getShortestPath(string start, string end)
    {
        queue<string> q;
        map<string, string> parent;
        map<string, bool> visited;

        q.push(start);
        visited[start] = true;
        parent[start] = "";

        bool found = false;

        while (!q.empty())
        {
            string current = q.front();
            q.pop();

            if (current == end)
            {
                found = true;
                break;
            }

            // Check all neighbors
            for (const string neighbor : adjList[current])
            {
                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    parent[neighbor] = current;
                    q.push(neighbor);
                }
            }
        }

        // Reconstruct the path backwards (End to Start)
        vector<string> path;

        if (found)
        {
            string crawl = end;
            while (crawl != "")
            {
                path.push_back(crawl);
                crawl = parent[crawl];
            }
            // Flip the path to be from Start to End
            reverse(path.begin(), path.end());
        }
        return path;
    }

    // Helper for GUI: Get all connections to draw lines
    map<string, vector<string>> getGraphData()
    {
        return adjList;
    }
};