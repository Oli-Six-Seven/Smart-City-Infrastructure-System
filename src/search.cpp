#include <string>
#include "algorithms.h"

using namespace std;

// Scans the roads array from start to end to find a matching ID.
int linearSearchRoadById(Road roads[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (roads[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

// Scans the roads array using lowercase comparison for a case-insensitive exact match.
int linearSearchRoadByName(Road roads[], int count, const string& targetName) {
    string lowerTarget = toLowerStr(targetName);
    for (int i = 0; i < count; i++) {
        if (toLowerStr(roads[i].name) == lowerTarget) {
            return i;
        }
    }
    return -1;
}

// Halves the search range on each step; requires the array to be sorted by ID ascending.
int binarySearchRoadById(Road roads[], int count, int targetId) {
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (roads[mid].id == targetId) {
            return mid;
        } else if (roads[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Checks whether every adjacent pair of roads is in ascending ID order.
bool isSortedById(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        if (roads[i].id > roads[i + 1].id) {
            return false;
        }
    }
    return true;
}
