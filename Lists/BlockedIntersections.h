#pragma once
#include "../DS/LinkedList.h" 

class BlockedIntersections {
private:
    LinkedList<int> blockedIDs;

public:
    void addBlockedIntersection(int id) {
        if (!blockedIDs.search(id)) {
            blockedIDs.insert(id);
        }
    }

    void removeBlockedIntersection(int id) {
        blockedIDs.remove(id);
    }

    bool isBlocked(int id) {
        return blockedIDs.search(id);
    }

    // --- ENHANCED PRINT (Step 2) ---
    void print() {
        if (!blockedIDs.IsEmpty()) {
            cout << "!!! BLOCKED INTERSECTIONS: ";
            blockedIDs.print();
            cout << endl;
        }
    }
};