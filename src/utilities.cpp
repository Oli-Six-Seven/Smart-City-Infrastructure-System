#include <iostream>
#include <iomanip>
#include <string>
#include "utilities.h"
#include "common.h"

using namespace std;

int findUtilityById(Utility utilities[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

int readUniqueUtilityId(Utility utilities[], int count) {
    while (true) {
        int id = readPositiveInt("Enter Utility ID: ");
        if (inputEnded()) {
            return -1;
        }
        if (findUtilityById(utilities, count, id) == -1) {
            return id;
        }
        cout << "ID already exists. Please enter a different ID.\n";
    }
}

void deleteUtilityAt(Utility utilities[], int& count, int index) {
    if (index < 0 || index >= count) {
        return;
    }
    for (int i = index; i < count - 1; i++) {
        utilities[i] = utilities[i + 1];
    }
    count--;
}

void printUtilityRecord(const Utility& utility) {
    cout << "\nUtility Details:\n";
    cout << "  ID         : " << utility.id << "\n";
    cout << "  Type       : " << utility.type << "\n";
    cout << "  Area       : " << utility.area << "\n";
    cout << "  Status     : " << utility.status << "\n";
    cout << "  Usage Level: " << utility.usageLevel << "/5\n";
}

void addUtility(Utility utilities[], int& count) {
    if (count >= MAX_RECORDS) {
        cout << "The list is full (50 records). Cannot add more.\n";
        return;
    }

    int id = readUniqueUtilityId(utilities, count);
    if (id == -1 || inputEnded()) {
        return;
    }

    Utility newUtility;
    newUtility.id = id;
    newUtility.type = readText("Enter utility type (e.g., Water, Power, Waste): ");
    newUtility.area = readText("Enter area (e.g., Zone 1): ");

    const string statuses[3] = {"Normal", "Warning", "Outage"};
    newUtility.status = selectOption("Select utility status:", statuses, 3);
    newUtility.usageLevel = readIntInRange("Enter usage level (1 = Very Low to 5 = Critical): ", 1, 5);

    if (inputEnded()) {
        return;
    }

    utilities[count] = newUtility;
    count++;
    cout << "Record added successfully.\n";
}

void viewUtilities(Utility utilities[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n"
         << left << setw(8) << "ID"
         << setw(22) << "Type"
         << setw(16) << "Area"
         << setw(12) << "Status"
         << setw(10) << "Usage" << "\n";
    cout << string(68, '-') << "\n";

    for (int i = 0; i < count; i++) {
        string usageText = to_string(utilities[i].usageLevel) + "/5";
        cout << left << setw(8) << utilities[i].id
             << setw(22) << fitText(utilities[i].type, 22)
             << setw(16) << fitText(utilities[i].area, 16)
             << setw(12) << fitText(utilities[i].status, 12)
             << setw(10) << usageText << "\n";
    }
}

void updateUtility(Utility utilities[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Utility ID to update: ");
    if (inputEnded()) {
        return;
    }

    int index = findUtilityById(utilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printUtilityRecord(utilities[index]);
    cout << "\nEnter updated details:\n";

    Utility updatedUtility;
    updatedUtility.id = utilities[index].id;
    updatedUtility.type = readText("Enter utility type (e.g., Water, Power, Waste): ");
    updatedUtility.area = readText("Enter area (e.g., Zone 1): ");

    const string statuses[3] = {"Normal", "Warning", "Outage"};
    updatedUtility.status = selectOption("Select utility status:", statuses, 3);
    updatedUtility.usageLevel = readIntInRange("Enter usage level (1 = Very Low to 5 = Critical): ", 1, 5);

    if (inputEnded()) {
        return;
    }

    utilities[index] = updatedUtility;
    cout << "Record updated successfully.\n";
}

void deleteUtility(Utility utilities[], int& count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Utility ID to delete: ");
    if (inputEnded()) {
        return;
    }

    int index = findUtilityById(utilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    deleteUtilityAt(utilities, count, index);
    cout << "Record deleted successfully.\n";
}

void searchUtility(Utility utilities[], int count) {
    int id = readPositiveInt("Enter Utility ID to search: ");
    if (inputEnded()) {
        return;
    }

    int index = findUtilityById(utilities, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    printUtilityRecord(utilities[index]);
}

void utilityMonitoring(Utility utilities[], int& utilityCount) {
    int choice;
    do {
        cout << "\n===== UTILITY MONITORING =====\n";
        cout << "[1] Add Utility\n";
        cout << "[2] View All Utilities\n";
        cout << "[3] Update Utility\n";
        cout << "[4] Delete Utility\n";
        cout << "[5] Search Utility by ID\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                addUtility(utilities, utilityCount);
                break;
            case 2:
                viewUtilities(utilities, utilityCount);
                break;
            case 3:
                updateUtility(utilities, utilityCount);
                break;
            case 4:
                deleteUtility(utilities, utilityCount);
                break;
            case 5:
                searchUtility(utilities, utilityCount);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
