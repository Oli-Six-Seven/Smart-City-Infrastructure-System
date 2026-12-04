#include <iostream>
#include <string>
#include "algorithms.h"
#include "roads.h"

using namespace std;

// Swaps two Road structs manually using a temporary Road variable.
void swapRoads(Road& first, Road& second) {
    Road temp = first;
    first = second;
    second = temp;
}

// Sorts roads by ID ascending and exits early if a pass makes no swaps.
void bubbleSortById(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < count - i - 1; j++) {
            if (roads[j].id > roads[j + 1].id) {
                swapRoads(roads[j], roads[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Picks the alphabetically smallest road name on each pass for A-Z order.
void selectionSortByName(Road roads[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < count; j++) {
            if (toLowerStr(roads[j].name) < toLowerStr(roads[minIndex].name)) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swapRoads(roads[i], roads[minIndex]);
        }
    }
}

// Maps road condition text to a numeric severity rank so Good comes before Fair and Poor.
static int conditionRank(const string& condition) {
    string lowerCondition = toLowerStr(condition);
    if (lowerCondition == "good") {
        return 1;
    }
    if (lowerCondition == "fair") {
        return 2;
    }
    if (lowerCondition == "poor") {
        return 3;
    }
    return 4;
}

// Inserts each road into the sorted prefix ordered by severity: Good, Fair, Poor.
void insertionSortByCondition(Road roads[], int count) {
    for (int i = 1; i < count; i++) {
        Road key = roads[i];
        int keyRank = conditionRank(key.condition);
        int j = i - 1;
        while (j >= 0 && conditionRank(roads[j].condition) > keyRank) {
            roads[j + 1] = roads[j];
            j--;
        }
        roads[j + 1] = key;
    }
}

// Handles linear search by ID or name and prints the matching road or a not-found notice.
static void runLinearSearchMenu(Road roads[], int roadCount) {
    cout << "[1] Search by ID\n";
    cout << "[2] Search by Name\n";
    int searchChoice = readIntInRange("Enter your choice: ", 1, 2);
    if (inputEnded()) {
        return;
    }

    int index = -1;
    if (searchChoice == 1) {
        int targetId = readPositiveInt("Enter Road ID to search: ");
        if (inputEnded()) {
            return;
        }
        index = linearSearchRoadById(roads, roadCount, targetId);
    } else {
        string targetName = readText("Enter Road Name to search: ");
        if (inputEnded()) {
            return;
        }
        index = linearSearchRoadByName(roads, roadCount, targetName);
    }

    if (index != -1) {
        printRoadByPointer(&roads[index]);
    } else {
        cout << "Record not found.\n";
    }
}

// Searches by ID using binary search, sorting a temporary copy if the array is unsorted.
static void runBinarySearchMenu(Road roads[], int roadCount) {
    int targetId = readPositiveInt("Enter Road ID to search: ");
    if (inputEnded()) {
        return;
    }

    if (isSortedById(roads, roadCount)) {
        int index = binarySearchRoadById(roads, roadCount, targetId);
        if (index != -1) {
            printRoadByPointer(&roads[index]);
        } else {
            cout << "Record not found.\n";
        }
        return;
    }

    // Copy to a temporary array so binary search stays valid without altering display order.
    cout << "Roads are not sorted by ID. Sorting a temporary copy by ID for Binary Search (display order unchanged)...\n";
    Road temp[MAX_RECORDS];
    for (int i = 0; i < roadCount; i++) {
        temp[i] = roads[i];
    }
    bubbleSortById(temp, roadCount);

    int index = binarySearchRoadById(temp, roadCount, targetId);
    if (index != -1) {
        printRoadByPointer(&temp[index]);
    } else {
        cout << "Record not found.\n";
    }
}

// Menu for searching and sorting the roads array.
void searchAndSortCenter(Road roads[], int roadCount) {
    int choice;
    do {
        cout << "\n===== SEARCH & SORT CENTER =====\n";
        cout << "[1] Linear Search\n";
        cout << "[2] Binary Search\n";
        cout << "[3] Sort by ID (Bubble Sort)\n";
        cout << "[4] Sort by Name (Selection Sort)\n";
        cout << "[5] Sort by Status (Insertion Sort)\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        if (choice != 0 && roadCount == 0) {
            cout << "No records found.\n";
            continue;
        }

        switch (choice) {
            case 1:
                runLinearSearchMenu(roads, roadCount);
                break;
            case 2:
                runBinarySearchMenu(roads, roadCount);
                break;
            case 3:
                bubbleSortById(roads, roadCount);
                cout << "Roads sorted by ID using Bubble Sort.\n";
                viewRoads(roads, roadCount);
                break;
            case 4:
                selectionSortByName(roads, roadCount);
                cout << "Roads sorted by Name using Selection Sort.\n";
                viewRoads(roads, roadCount);
                break;
            case 5:
                insertionSortByCondition(roads, roadCount);
                cout << "Roads sorted by Status (road condition) using Insertion Sort.\n";
                viewRoads(roads, roadCount);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
