#pragma once
#include <iostream>
#include "../DS/LinkedList.h" 
#include "../DS/Queue.h" 

using namespace std;

class CityMap {
private:
    static const int MAX_INTERSECTIONS = 20;
    LinkedList<int> adjList[MAX_INTERSECTIONS];

public:
    CityMap() {}

    void AddRoad(int u, int v) {
        if (u >= 0 && u < MAX_INTERSECTIONS) {
            adjList[u].insert(v);
        }
    }

    LinkedList<int>* GetNeighbors(int u) {
        if (u >= 0 && u < MAX_INTERSECTIONS) {
            return &adjList[u];
        }
        return nullptr;
    }

    // BFS: Find shortest path distance from Start to End
    // Returns -1 if not reachable
    int GetShortestDistance(int start, int end) {
        if (start == end) return 0;

        bool visited[MAX_INTERSECTIONS] = { false };
        int distance[MAX_INTERSECTIONS];
        // Initialize distances
        for (int i = 0; i < MAX_INTERSECTIONS; ++i) distance[i] = -1;

        Queue<int> q;
        q.enqueue(start);
        visited[start] = true;
        distance[start] = 0;

        while (!q.IsEmpty()) {
            int u;
            q.dequeue(u);

            if (u == end) return distance[u];

            // Iterate Neighbors using the new get() method
            LinkedList<int>* neighbors = &adjList[u];
            int count = neighbors->GetSize();

            for (int i = 0; i < count; ++i) {
                int v;
                if (neighbors->get(i, v)) {
                    if (!visited[v]) {
                        visited[v] = true;
                        distance[v] = distance[u] + 1;
                        q.enqueue(v);
                    }
                }
            }
        }
        return -1;
    }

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