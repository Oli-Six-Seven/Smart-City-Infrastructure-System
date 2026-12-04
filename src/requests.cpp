#include <iostream>
#include <string>
#include <iomanip>
#include "requests.h"
#include "memory.h"

using namespace std;

// Converts numeric priority (1-3) into a readable label for tables and search output.
string priorityToText(int priority) {
    if (priority == 1) {
        return "Low";
    }
    if (priority == 2) {
        return "Medium";
    }
    if (priority == 3) {
        return "High";
    }
    return "Unknown";
}

// Finds the array index of a request by its ID, or returns -1 if not found.
int findRequestById(ServiceRequest requests[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (requests[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Keeps asking for a positive ID until a unique one is entered or input ends.
int readUniqueRequestId(ServiceRequest requests[], int count) {
    while (true) {
        int id = readPositiveInt("Enter Request ID: ");
        if (inputEnded()) {
            return -1;
        }
        if (findRequestById(requests, count, id) == -1) {
            return id;
        }
        cout << "ID already exists. Please enter a different ID.\n";
    }
}

// Removes one request by shifting later records left so no gap remains in the array.
void deleteRequestAt(ServiceRequest requests[], int& count, int index) {
    if (index < 0 || index >= count) {
        return;
    }
    for (int i = index; i < count - 1; i++) {
        requests[i] = requests[i + 1];
    }
    count--;
}

// Adds a new service request to the array and appends a matching node to the linked list.
void addRequest(ServiceRequest requests[], int& count, RequestNode*& requestHead) {
    // Check capacity before prompting so the user does not type fields that cannot fit.
    if (count >= MAX_RECORDS) {
        cout << "The list is full (50 records). Cannot add more.\n";
        return;
    }

    int id = readUniqueRequestId(requests, count);
    if (id == -1) {
        return;
    }

    string requester = readText("Enter Requester Name: ");
    if (inputEnded()) {
        return;
    }
    string category = readText("Enter Category: ");
    if (inputEnded()) {
        return;
    }
    string location = readText("Enter Location: ");
    if (inputEnded()) {
        return;
    }
    int priority = readIntInRange("Enter Priority (1 = Low, 2 = Medium, 3 = High): ", 1, 3);
    if (inputEnded()) {
        return;
    }

    string statusOptions[3] = {"Pending", "In Progress", "Resolved"};
    string status = selectOption("Select Request Status:", statusOptions, 3);
    if (inputEnded()) {
        return;
    }

    ServiceRequest newRequest;
    newRequest.id = id;
    newRequest.requester = requester;
    newRequest.category = category;
    newRequest.location = location;
    newRequest.priority = priority;
    newRequest.status = status;

    requests[count] = newRequest;
    count++;

    // Keep the linked list synchronized with the array store.
    appendRequestNode(requestHead, newRequest);
    cout << "Record added successfully.\n";
}

// Displays all service requests in a fixed-width table.
void viewRequests(ServiceRequest requests[], int count) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n"
         << left
         << setw(6) << "ID"
         << setw(20) << "Requester"
         << setw(18) << "Category"
         << setw(14) << "Location"
         << setw(10) << "Priority"
         << setw(14) << "Status" << "\n";
    cout << string(82, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left
             << setw(6) << requests[i].id
             << setw(20) << fitText(requests[i].requester, 20)
             << setw(18) << fitText(requests[i].category, 18)
             << setw(14) << fitText(requests[i].location, 14)
             << setw(10) << priorityToText(requests[i].priority)
             << setw(14) << fitText(requests[i].status, 14) << "\n";
    }
}

// Updates an existing service request in both the array and the linked list.
void updateRequest(ServiceRequest requests[], int count, RequestNode* requestHead) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Request ID to update: ");
    if (inputEnded()) {
        return;
    }

    int index = findRequestById(requests, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    string requester = readText("Enter New Requester Name: ");
    if (inputEnded()) {
        return;
    }
    string category = readText("Enter New Category: ");
    if (inputEnded()) {
        return;
    }
    string location = readText("Enter New Location: ");
    if (inputEnded()) {
        return;
    }
    int priority = readIntInRange("Enter New Priority (1 = Low, 2 = Medium, 3 = High): ", 1, 3);
    if (inputEnded()) {
        return;
    }

    string statusOptions[3] = {"Pending", "In Progress", "Resolved"};
    string status = selectOption("Select New Request Status:", statusOptions, 3);
    if (inputEnded()) {
        return;
    }

    requests[index].requester = requester;
    requests[index].category = category;
    requests[index].location = location;
    requests[index].priority = priority;
    requests[index].status = status;

    // Mirror the updated values into the linked-list node with the same ID.
    updateRequestNode(requestHead, id, requests[index]);
    cout << "Record updated successfully.\n";
}

// Deletes a service request from both the array and the linked list.
void deleteRequest(ServiceRequest requests[], int& count, RequestNode*& requestHead) {
    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    int id = readPositiveInt("Enter Request ID to delete: ");
    if (inputEnded()) {
        return;
    }

    int index = findRequestById(requests, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    deleteRequestAt(requests, count, index);
    deleteRequestNodeById(requestHead, id);
    cout << "Record deleted successfully.\n";
}

// Searches for a service request by ID and prints its details.
void searchRequest(ServiceRequest requests[], int count) {
    int id = readPositiveInt("Enter Request ID to search: ");
    if (inputEnded()) {
        return;
    }

    int index = findRequestById(requests, count, id);
    if (index == -1) {
        cout << "Record not found.\n";
        return;
    }

    cout << "\nRequest Found:\n";
    cout << "  ID        : " << requests[index].id << "\n";
    cout << "  Requester : " << requests[index].requester << "\n";
    cout << "  Category  : " << requests[index].category << "\n";
    cout << "  Location  : " << requests[index].location << "\n";
    cout << "  Priority  : " << priorityToText(requests[index].priority) << "\n";
    cout << "  Status    : " << requests[index].status << "\n";
}

// Runs the Citizen Service Requests sub-menu loop.
void citizenServiceRequests(ServiceRequest requests[], int& requestCount, RequestNode*& requestHead) {
    int choice;
    do {
        cout << "\n===== CITIZEN SERVICE REQUESTS =====\n";
        cout << "[1] Add Request\n";
        cout << "[2] View All Requests\n";
        cout << "[3] Update Request\n";
        cout << "[4] Delete Request\n";
        cout << "[5] Search Request by ID\n";
        cout << "[6] View Request History (Linked List)\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 6);

        switch (choice) {
            case 1:
                addRequest(requests, requestCount, requestHead);
                break;
            case 2:
                viewRequests(requests, requestCount);
                break;
            case 3:
                updateRequest(requests, requestCount, requestHead);
                break;
            case 4:
                deleteRequest(requests, requestCount, requestHead);
                break;
            case 5:
                searchRequest(requests, requestCount);
                break;
            case 6:
                displayRequestList(requestHead);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
