#include <iostream>
#include <iomanip>
#include <string>
#include "emergency.h"
#include "common.h"

using namespace std;

// Linear scan so unsorted unit records can still be looked up by ID.
int findUnitById(EmergencyUnit units[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (units[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Repeats until the user enters an ID that is not yet in the array.
int readUniqueUnitId(EmergencyUnit units[], int count) {
    while (true) {
        int id = readPositiveInt("Enter Emergency Unit ID: ");
        if (inputEnded()) {
            return -1;
        }
        if (findUnitById(units, count, id) == -1) {
            return id;
        }
        cout << "ID already exists. Please enter a different ID.\n";
    }
}

// Shifts records left so there is no empty gap after removing one item.
void deleteUnitAt(EmergencyUnit units[], int& count, int index) {
    if (index < 0 || index >= count) {
        return;
    }
    for (int i = index; i < count - 1; i++) {
        units[i] = units[i + 1];
    }
    count--;
}

// Prints one emergency unit record vertically for update and search views.
void printUnitRecord(const EmergencyUnit& unit) {
    cout << "\nEmergency Unit Details:\n";
    cout << "  ID             : " << unit.id << "\n";
    cout << "  Unit Type      : " << unit.unitType << "\n";
    cout << "  Location       : " << unit.location << "\n";
    cout << "  Available      : " << (unit.available ? "Yes" : "No") << "\n";
    cout << "  Response Status: " << unit.responseStatus << "\n";
}

// Adds a new emergency unit only when space remains and all inputs are valid.
void addUnit(EmergencyUnit units[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "The list is full (50 records). Cannot add more.\n";
        return;
    }

    int id = readUniqueUnitId(units, count);
    if (id == -1 || inputEnded()) {
        return;
    }

    EmergencyUnit newUnit;
    newUnit.id = id;
    newUnit.unitType = readText("Enter unit type (e.g., Ambulance, Fire Truck): ");
    newUnit.location = readText("Enter location (e.g., Zone 1): ");

    const string availabilityOptions[2] = {"Yes (Available)", "No (Unavailable)"};
    string availChoice = selectOption("Is the unit available?", availabilityOptions, 2);
    newUnit.available = (availChoice == "Yes (Available)");

    const string responseOptions[3] = {"Idle", "Responding", "Returning"};
    newUnit.responseStatus = selectOption("Select response status:", responseOptions, 3);

    if (inputEnded()) {
        return;
    }

    units[count] = newUnit;
    count++;
    cout << "Record added successfully.\n";
}

// Displays all emergency units in a fixed-width table under 100 columns wide.
void viewUnits(EmergencyUnit units[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n"
         << left << setw(8) << "ID"
         << setw(22) << "Unit Type"
         << setw(16) << "Location"
         << setw(12) << "Available"
         << setw(16) << "Response Status" << "\n";
    cout << string(74, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(8) << units[i].id
             << setw(22) << fitText(units[i].unitType, 22)
             << setw(16) << fitText(units[i].location, 16)
             << setw(12) << (units[i].available ? "Yes" : "No")
             << setw(16) << fitText(units[i].responseStatus, 16) << "\n";
    }
}

// Keeps the original ID while replacing every other field on a match.
void updateUnit(EmergencyUnit units[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Emergency Unit ID to update: ");
    if (inputEnded()) {
        return;
    }

    int index = findUnitById(units, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printUnitRecord(units[index]);
    cout << "\nEnter updated details:\n";

    EmergencyUnit updatedUnit;
    updatedUnit.id = units[index].id;
    updatedUnit.unitType = readText("Enter unit type (e.g., Ambulance, Fire Truck): ");
    updatedUnit.location = readText("Enter location (e.g., Zone 1): ");

    const string availabilityOptions[2] = {"Yes (Available)", "No (Unavailable)"};
    string availChoice = selectOption("Is the unit available?", availabilityOptions, 2);
    updatedUnit.available = (availChoice == "Yes (Available)");

    const string responseOptions[3] = {"Idle", "Responding", "Returning"};
    updatedUnit.responseStatus = selectOption("Select response status:", responseOptions, 3);

    if (inputEnded()) {
        return;
    }

    units[index] = updatedUnit;
    cout << "Record updated successfully.\n";
}

// Finds an emergency unit by ID and removes it using the shift-left helper.
void deleteUnit(EmergencyUnit units[], int& count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Emergency Unit ID to delete: ");
    if (inputEnded()) {
        return;
    }

    int index = findUnitById(units, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    deleteUnitAt(units, count, index);
    cout << "Record deleted successfully.\n";
}

// Looks up an emergency unit by ID and displays its details.
void searchUnit(EmergencyUnit units[], int count) {
    int id = readPositiveInt("Enter Emergency Unit ID to search: ");
    if (inputEnded()) {
        return;
    }

    int index = findUnitById(units, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printUnitRecord(units[index]);
}

// Sub-menu loop for Emergency Service Management.
void emergencyManagement(EmergencyUnit units[], int& unitCount) {
    int choice;
    do {
        cout << "\n===== EMERGENCY SERVICE MANAGEMENT =====\n";
        cout << "[1] Add Emergency Unit\n";
        cout << "[2] View All Emergency Units\n";
        cout << "[3] Update Emergency Unit\n";
        cout << "[4] Delete Emergency Unit\n";
        cout << "[5] Search Emergency Unit by ID\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                addUnit(units, unitCount);
                break;
            case 2:
                viewUnits(units, unitCount);
                break;
            case 3:
                updateUnit(units, unitCount);
                break;
            case 4:
                deleteUnit(units, unitCount);
                break;
            case 5:
                searchUnit(units, unitCount);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
