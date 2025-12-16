#pragma once
#include <iostream>

#include "../DS/LinkedList.h" 

using namespace std;

class CityMap {
private:
    // Adjacency List: Index = Intersection ID, Value = List of connected Intersections
    // Assuming a max of 20 intersections for now.
    static const int MAX_INTERSECTIONS = 20;
    LinkedList<int> adjList[MAX_INTERSECTIONS];

public:
    CityMap() {
        // LinkedList constructor handles initialization to null/empty
    }

    // Connects two intersections (One-way road from 'u' to 'v')
    void AddRoad(int u, int v) {
        if (u >= 0 && u < MAX_INTERSECTIONS) {
            adjList[u].insert(v);
        }
        else {
            cout << "Error: Invalid Intersection ID " << u << endl;
        }
    }

    // Check if a direct road exists
    bool IsConnected(int u, int v) {
        if (u >= 0 && u < MAX_INTERSECTIONS) {
            return adjList[u].search(v);
        }
        return false;
    }

    // REROUTING LOGIC (Simple version)
    // If a car is at 'u' and needs to move, find ANY valid neighbor.
    // In a real pathfinding scenario (Phase 2 advanced), you might need Dijkstra/BFS here.
    // For now, we return the first connected intersection ID.
    int GetNextIntersection(int u) {
        if (u >= 0 && u < MAX_INTERSECTIONS) {
            // Peek returns the first item in the list
            // Note: LinkedList needs to return a valid int or a flag if empty.
            // Our Peek() returns T(), which is 0 for int. 
            // We assume 0 is not a valid destination if IDs start at 1.
            return adjList[u].Peek();
        }
        return -1; // Error code
    }

    // Print the whole map structure
    void PrintMap() {
        cout << "=== CITY MAP STRUCTURE ===" << endl;
        for (int i = 0; i < MAX_INTERSECTIONS; ++i) {
            if (!adjList[i].IsEmpty()) {
                cout << "Intersection " << i << " connects to: ";
                adjList[i].print();
            }
        }
        cout << "==========================" << endl;
    }
};