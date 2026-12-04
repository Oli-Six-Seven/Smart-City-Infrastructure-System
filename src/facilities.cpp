#include <iostream>
#include <iomanip>
#include <string>
#include "facilities.h"
#include "common.h"

using namespace std;

// Linear scan so unsorted facility records can still be looked up by ID.
int findFacilityById(Facility facilities[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Repeats until the user enters an ID that is not yet in the array.
int readUniqueFacilityId(Facility facilities[], int count) {
    while (true) {
        int id = readPositiveInt("Enter Facility ID: ");
        if (inputEnded()) {
            return -1;
        }
        if (findFacilityById(facilities, count, id) == -1) {
            return id;
        }
        cout << "ID already exists. Please enter a different ID.\n";
    }
}

// Shifts records left so there is no empty gap after removing one item.
void deleteFacilityAt(Facility facilities[], int& count, int index) {
    if (index < 0 || index >= count) {
        return;
    }
    for (int i = index; i < count - 1; i++) {
        facilities[i] = facilities[i + 1];
    }
    count--;
}

// Prints one facility record vertically for update and search views.
void printFacilityRecord(const Facility& facility) {
    cout << "\nFacility Details:\n";
    cout << "  ID      : " << facility.id << "\n";
    cout << "  Name    : " << facility.name << "\n";
    cout << "  Type    : " << facility.type << "\n";
    cout << "  Location: " << facility.location << "\n";
    cout << "  Capacity: " << facility.capacity << "\n";
    cout << "  Status  : " << facility.status << "\n";
}

// Adds a new facility only when space remains and all inputs are valid.
void addFacility(Facility facilities[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "The list is full (50 records). Cannot add more.\n";
        return;
    }

    int id = readUniqueFacilityId(facilities, count);
    if (id == -1 || inputEnded()) {
        return;
    }

    Facility newFacility;
    newFacility.id = id;
    newFacility.name = readText("Enter facility name: ");
    newFacility.type = readText("Enter facility type (e.g., Hospital, School): ");
    newFacility.location = readText("Enter location (e.g., Zone 1): ");
    newFacility.capacity = readPositiveInt("Enter capacity: ");

    const string statuses[3] = {"Open", "Closed", "Under Maintenance"};
    newFacility.status = selectOption("Select facility status:", statuses, 3);

    if (inputEnded()) {
        return;
    }

    facilities[count] = newFacility;
    count++;
    cout << "Record added successfully.\n";
}

// Displays all facilities in a fixed-width table under 100 columns wide.
void viewFacilities(Facility facilities[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n"
         << left << setw(8) << "ID"
         << setw(24) << "Name"
         << setw(19) << "Type"
         << setw(14) << "Location"
         << setw(10) << "Capacity"
         << setw(19) << "Status" << "\n";
    cout << string(94, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(8) << facilities[i].id
             << setw(24) << fitText(facilities[i].name, 24)
             << setw(19) << fitText(facilities[i].type, 19)
             << setw(14) << fitText(facilities[i].location, 14)
             << setw(10) << facilities[i].capacity
             << setw(19) << fitText(facilities[i].status, 19) << "\n";
    }
}

// Keeps the original ID while replacing every other field on a match.
void updateFacility(Facility facilities[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Facility ID to update: ");
    if (inputEnded()) {
        return;
    }

    int index = findFacilityById(facilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printFacilityRecord(facilities[index]);
    cout << "\nEnter updated details:\n";

    Facility updatedFacility;
    updatedFacility.id = facilities[index].id;
    updatedFacility.name = readText("Enter facility name: ");
    updatedFacility.type = readText("Enter facility type (e.g., Hospital, School): ");
    updatedFacility.location = readText("Enter location (e.g., Zone 1): ");
    updatedFacility.capacity = readPositiveInt("Enter capacity: ");

    const string statuses[3] = {"Open", "Closed", "Under Maintenance"};
    updatedFacility.status = selectOption("Select facility status:", statuses, 3);

    if (inputEnded()) {
        return;
    }

    facilities[index] = updatedFacility;
    cout << "Record updated successfully.\n";
}

// Finds a facility by ID and removes it using the shift-left helper.
void deleteFacility(Facility facilities[], int& count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Facility ID to delete: ");
    if (inputEnded()) {
        return;
    }

    int index = findFacilityById(facilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    deleteFacilityAt(facilities, count, index);
    cout << "Record deleted successfully.\n";
}

// Looks up a facility by ID and displays its details.
void searchFacility(Facility facilities[], int count) {
    int id = readPositiveInt("Enter Facility ID to search: ");
    if (inputEnded()) {
        return;
    }

    int index = findFacilityById(facilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printFacilityRecord(facilities[index]);
}

// Sub-menu loop for Public Facility Management.
void facilityManagement(Facility facilities[], int& facilityCount) {
    int choice;
    do {
        cout << "\n===== PUBLIC FACILITY MANAGEMENT =====\n";
        cout << "[1] Add Facility\n";
        cout << "[2] View All Facilities\n";
        cout << "[3] Update Facility\n";
        cout << "[4] Delete Facility\n";
        cout << "[5] Search Facility by ID\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                addFacility(facilities, facilityCount);
                break;
            case 2:
                viewFacilities(facilities, facilityCount);
                break;
            case 3:
                updateFacility(facilities, facilityCount);
                break;
            case 4:
                deleteFacility(facilities, facilityCount);
                break;
            case 5:
                searchFacility(facilities, facilityCount);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
