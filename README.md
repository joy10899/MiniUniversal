# MiniUniversal

## Project Overview
MiniUniversal is a C++ application designed for simulation different rides of theme park. This project aims to demonstrate understanding of data structures.

## Core Data Structures
This project demonstrates several classic data structures implemented in C++ and used throughout the app:

- **Queue (Singly Linked List)** — `RideQueue` (`RideQueue.h`)
  - Node: `GuestNode { name, ticketNumber, next }`
  - Operations: `joinLine()` (enqueue), `admitGuest()` (dequeue)

- **Stack (Singly Linked List)** — `TrackStack` (`TrackStack.h`)
  - Node: `TrackPiece { type, next }`
  - Operations: `addPiece()` (push), `undoLastPiece()` (pop)

- **Max Heap (Vector-backed Binary Heap)** — `JurassicHeap` (`JurassicHeap.h`)
  - Element: `Alert { description, dangerLevel }`
  - Storage: `vector<Alert> heap`
  - Operations: `reportEmergency()` (push), `resolveEmergency()` (pop max), `getCurrentThreat()` (peek)

- **Hash Table (Separate Chaining)** — `LockerHashTable` (`LockerHash.h`)
  - Element: `LockerItem { guestName, item }`
  - Storage: `list<LockerItem> table[TABLE_SIZE]` with `TABLE_SIZE = 10`
  - Operations: `checkIn()` (insert), `retrieveItem()` (search), `checkOut()` (remove)

- **Graph (Adjacency List) + BFS Shortest Path** — `ParkGraph` (`ParkGraph.h`)
  - Storage: `map<string, vector<string>> adjList`
  - Operations: `addLocation()`, `addPath()` (undirected edge), `getShortestPath()` (BFS)

- **AVL Tree (Self-balancing BST)** — `ScoreAVL` (`ScoreAVL.h`)
  - Node: `ScoreNode { score, name, left, right, height }`
  - Operations: `addScore()` (insert w/ rotations), `getSortedList()` (leaderboard via reverse in-order)
