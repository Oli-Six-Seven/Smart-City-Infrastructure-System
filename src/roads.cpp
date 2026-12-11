#include <iostream>
#include <iomanip>
#include <string>
#include "roads.h"
#include "common.h"

using namespace std;

int findRoadById(Road roads[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (roads[i].id == id) {
            return i;
        }
    }
    return -1;
}

int readUniqueRoadId(Road roads[], int count) {
    while (true) {
        int id = readPositiveInt("Enter Road ID: ");
        if (inputEnded()) {
            return -1;
        }
        if (findRoadById(roads, count, id) == -1) {
            return id;
        }
        cout << "ID already exists. Please enter a different ID.\n";
    }
}

void deleteRoadAt(Road roads[], int& count, int index) {
    if (index < 0 || index >= count) {
        return;
    }
    for (int i = index; i < count - 1; i++) {
        roads[i] = roads[i + 1];
    }
    count--;
}

void printRoadByPointer(const Road* roadPtr) {
    if (roadPtr == nullptr) {
        return;
    }
    cout << "\nRoad Details:\n";
    cout << "  ID           : " << roadPtr->id << "\n";
    cout << "  Name         : " << roadPtr->name << "\n";
    cout << "  Location     : " << roadPtr->location << "\n";
    cout << "  Traffic Level: " << roadPtr->trafficLevel << "/5\n";
    cout << "  Condition    : " << roadPtr->condition << "\n";
}

void addRoad(Road roads[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "The list is full (50 records). Cannot add more.\n";
        return;
    }

    int id = readUniqueRoadId(roads, count);
    if (id == -1 || inputEnded()) {
        return;
    }

    Road newRoad;
    newRoad.id = id;
    newRoad.name = readText("Enter road name: ");
    newRoad.location = readText("Enter location (e.g., Zone 1): ");
    newRoad.trafficLevel = readIntInRange("Enter traffic level (1 = Very Low to 5 = Severe): ", 1, 5);

    const string conditions[3] = {"Good", "Fair", "Poor"};
    newRoad.condition = selectOption("Select road condition:", conditions, 3);

    if (inputEnded()) {
        return;
    }

    roads[count] = newRoad;
    count++;
    cout << "Record added successfully.\n";
}

void viewRoads(Road roads[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n"
         << left << setw(8) << "ID"
         << setw(24) << "Name"
         << setw(18) << "Location"
         << setw(10) << "Traffic"
         << setw(12) << "Condition" << "\n";
    cout << string(72, '-') << "\n";

    for (int i = 0; i < count; i++) {
        string trafficText = to_string(roads[i].trafficLevel) + "/5";
        cout << left << setw(8) << roads[i].id
             << setw(24) << fitText(roads[i].name, 24)
             << setw(18) << fitText(roads[i].location, 18)
             << setw(10) << trafficText
             << setw(12) << fitText(roads[i].condition, 12) << "\n";
    }
}

void updateRoad(Road roads[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Road ID to update: ");
    if (inputEnded()) {
        return;
    }

    int index = findRoadById(roads, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printRoadByPointer(&roads[index]);
    cout << "\nEnter updated details:\n";

    Road updatedRoad;
    updatedRoad.id = roads[index].id;
    updatedRoad.name = readText("Enter road name: ");
    updatedRoad.location = readText("Enter location (e.g., Zone 1): ");
    updatedRoad.trafficLevel = readIntInRange("Enter traffic level (1 = Very Low to 5 = Severe): ", 1, 5);

    const string conditions[3] = {"Good", "Fair", "Poor"};
    updatedRoad.condition = selectOption("Select road condition:", conditions, 3);

    if (inputEnded()) {
        return;
    }

    roads[index] = updatedRoad;
    cout << "Record updated successfully.\n";
}

void deleteRoad(Road roads[], int& count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Road ID to delete: ");
    if (inputEnded()) {
        return;
    }

    int index = findRoadById(roads, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    deleteRoadAt(roads, count, index);
    cout << "Record deleted successfully.\n";
}

void searchRoad(Road roads[], int count) {
    int id = readPositiveInt("Enter Road ID to search: ");
    if (inputEnded()) {
        return;
    }

    int index = findRoadById(roads, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printRoadByPointer(&roads[index]);
}

void roadManagement(Road roads[], int& roadCount) {
    int choice;
    do {
        cout << "\n===== ROAD & TRANSPORTATION MANAGEMENT =====\n";
        cout << "[1] Add Road\n";
        cout << "[2] View All Roads\n";
        cout << "[3] Update Road\n";
        cout << "[4] Delete Road\n";
        cout << "[5] Search Road by ID\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                addRoad(roads, roadCount);
                break;
            case 2:
                viewRoads(roads, roadCount);
                break;
            case 3:
                updateRoad(roads, roadCount);
                break;
            case 4:
                deleteRoad(roads, roadCount);
                break;
            case 5:
                searchRoad(roads, roadCount);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
