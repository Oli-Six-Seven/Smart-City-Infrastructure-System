#include <iostream>
#include <string>
#include <iomanip>
#include "memory.h"

using namespace std;

// Allocates a new node on the heap and links it at the tail of the list.
void appendRequestNode(RequestNode*& head, const ServiceRequest& req) {
    RequestNode* newNode = new RequestNode(req);

    if (head == nullptr) {
        head = newNode;
        return;
    }

    RequestNode* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

// Walks the linked list and updates the node matching id, returning true if found.
bool updateRequestNode(RequestNode* head, int id, const ServiceRequest& updated) {
    RequestNode* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            current->data = updated;
            return true;
        }
        current = current->next;
    }
    return false;
}

// Unlinks and deletes the node with matching id, handling empty, head, middle, and tail cases.
bool deleteRequestNodeById(RequestNode*& head, int id) {
    if (head == nullptr) {
        return false;
    }

    // Special case when the first node matches because head itself must advance.
    if (head->data.id == id) {
        RequestNode* temp = head;
        head = head->next;
        delete temp;
        temp = nullptr;
        return true;
    }

    RequestNode* current = head;
    while (current->next != nullptr && current->next->data.id != id) {
        current = current->next;
    }

    if (current->next == nullptr) {
        return false;
    }

    // Bypass the target node first so the rest of the list stays connected before freeing.
    RequestNode* temp = current->next;
    current->next = temp->next;
    delete temp;
    temp = nullptr;
    return true;
}

// Prints every node in the linked list along with its memory address for defense walkthroughs.
void displayRequestList(RequestNode* head) {
    if (head == nullptr) {
        cout << "The request history list is empty.\n";
        return;
    }

    cout << "\n===== REQUEST HISTORY (LINKED LIST) =====\n";
    cout << left
         << setw(6) << "Node"
         << setw(7) << "ID"
         << setw(22) << "Requester"
         << setw(14) << "Status"
         << "Memory Address\n";
    cout << string(67, '-') << "\n";

    RequestNode* current = head;
    int nodeCount = 0;
    while (current != nullptr) {
        nodeCount++;
        cout << left
             << setw(6) << nodeCount
             << setw(7) << current->data.id
             << setw(22) << fitText(current->data.requester, 22)
             << setw(14) << fitText(current->data.status, 14)
             << current << "\n";
        current = current->next;
    }
    cout << "Total nodes in list: " << nodeCount << "\n";
}

// Frees every node in the linked list and leaves head as nullptr to prevent memory leaks.
void freeRequestList(RequestNode*& head) {
    while (head != nullptr) {
        RequestNode* temp = head;
        head = head->next;
        delete temp;
        temp = nullptr;
    }
}

// Computes average and maximum traffic using a dynamically allocated array and pointer arithmetic.
void analyzeTrafficDynamic(Road roads[], int roadCount, double& avgTraffic, int& maxTraffic) {
    // Guard against zero or negative count so we never divide by zero or call new int[0].
    if (roadCount <= 0) {
        avgTraffic = 0.0;
        maxTraffic = 0;
        return;
    }

    // Allocate an exact-size dynamic array on the heap for current road traffic levels.
    int *trafficData = new int[roadCount];

    // Copy traffic values using pointer arithmetic instead of bracket indexing.
    for (int i = 0; i < roadCount; i++) {
        *(trafficData + i) = roads[i].trafficLevel;
    }

    // Compute total and maximum from the dynamic array using pointer offsets.
    int sum = 0;
    maxTraffic = *(trafficData + 0);
    for (int i = 0; i < roadCount; i++) {
        sum += *(trafficData + i);
        if (*(trafficData + i) > maxTraffic) {
            maxTraffic = *(trafficData + i);
        }
    }

    avgTraffic = static_cast<double>(sum) / roadCount;

    // Release heap memory immediately and clear the pointer so it does not dangle.
    delete[] trafficData;
    trafficData = nullptr;
}

// Demonstrates pointer addresses, dereferencing, and indirect modification (Address Detective).
void runPointerDemo() {
    int activeModules = 5;
    int *ptr = &activeModules;

    cout << "\n----- Pointer Demo (Address Detective) -----\n";
    cout << "Initial activeModules value : " << activeModules << "\n";
    cout << "Address of activeModules (&)  : " << &activeModules << "\n";
    cout << "Address stored in ptr         : " << ptr << "\n";
    cout << "Value read through *ptr       : " << *ptr << "\n";

    // Modify the original variable indirectly through the dereferenced pointer.
    *ptr = 8;
    cout << "After setting *ptr = 8:\n";
    cout << "activeModules is now          : " << activeModules << "\n";
    cout << "Explanation: ptr holds the address of activeModules, so writing *ptr updates activeModules directly.\n";
}

// Displays project metadata, module data structures, system limits, and the pointer demo.
void systemInformation() {
    cout << "\n===== SYSTEM INFORMATION =====\n";
    cout << "Project : Smart City Infrastructure System\n";
    cout << "Course  : Data Structures - Milestone 3\n";
    cout << "Version : 1.0\n\n";

    cout << "Modules & Data Structures Used:\n";
    cout << "  [1] Road & Transportation   - Fixed array of Road structs, struct pointer display\n";
    cout << "  [2] Public Facilities       - Fixed array of Facility structs\n";
    cout << "  [3] Emergency Services      - Fixed array of EmergencyUnit structs\n";
    cout << "  [4] Utility Monitoring      - Fixed array of Utility structs\n";
    cout << "  [5] Citizen Requests        - Fixed array of ServiceRequest structs + Singly Linked List\n";
    cout << "  [6] City Statistics         - Dynamic array (new[]/delete[]) + 4x4 2D Connectivity Matrix\n";
    cout << "  [7] Search & Sort Center    - Linear Search, Binary Search, Bubble/Selection/Insertion Sort\n";
    cout << "  [8] System Information      - Pointer and memory address demonstration\n\n";

    cout << "System Limits:\n";
    cout << "  - Maximum 50 records per module (MAX_RECORDS = " << MAX_RECORDS << ")\n";
    cout << "  - 4 city zones in the connectivity matrix (MATRIX_SIZE = " << MATRIX_SIZE << ")\n";
    cout << "  - All data is stored in memory and resets on each program run\n";

    runPointerDemo();
}
