#include <iostream>
#include "common.h"
#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "requests.h"
#include "algorithms.h"
#include "statistics.h"
#include "memory.h"

using namespace std;

// Prints the main dashboard, same options and names as the project overview.
void displayMainMenu() {
    cout << "\n=========================================\n";
    cout << "    SMART CITY INFRASTRUCTURE SYSTEM\n";
    cout << "=========================================\n";
    cout << "[1] Road & Transportation Management\n";
    cout << "[2] Public Facility Management\n";
    cout << "[3] Emergency Service Management\n";
    cout << "[4] Utility Monitoring\n";
    cout << "[5] Citizen Service Requests\n";
    cout << "[6] City Statistics\n";
    cout << "[7] Search and Sort Records\n";
    cout << "[8] System Information\n";
    cout << "[0] Exit\n";
}

int main() {
    // Each module keeps its records in a fixed-size array plus a count.
    Road roads[MAX_RECORDS];
    Facility facilities[MAX_RECORDS];
    EmergencyUnit units[MAX_RECORDS];
    Utility utilities[MAX_RECORDS];
    ServiceRequest requests[MAX_RECORDS];
    int roadCount = 0;
    int facilityCount = 0;
    int unitCount = 0;
    int utilityCount = 0;
    int requestCount = 0;

    // The request history linked list starts empty.
    RequestNode* requestHead = nullptr;

    int connectivityMatrix[MATRIX_SIZE][MATRIX_SIZE];

    seedSampleData(roads, roadCount, facilities, facilityCount, units, unitCount,
                   utilities, utilityCount, requests, requestCount,
                   requestHead, connectivityMatrix);

    int choice;
    do {
        displayMainMenu();
        choice = readIntInRange("Enter your choice: ", 0, 8);

        switch (choice) {
            case 1:
                roadManagement(roads, roadCount);
                break;
            case 2:
                facilityManagement(facilities, facilityCount);
                break;
            case 3:
                emergencyManagement(units, unitCount);
                break;
            case 4:
                utilityMonitoring(utilities, utilityCount);
                break;
            case 5:
                citizenServiceRequests(requests, requestCount, requestHead);
                break;
            case 6:
                cityStatistics(roads, roadCount, facilities, facilityCount, units, unitCount,
                               utilities, utilityCount, requests, requestCount,
                               connectivityMatrix, MATRIX_SIZE);
                break;
            case 7:
                searchAndSortCenter(roads, roadCount);
                break;
            case 8:
                systemInformation();
                break;
            case 0:
                cout << "Exiting Smart City Infrastructure System. Goodbye!\n";
                break;
        }
    } while (choice != 0);

    // Free every linked list node before the program ends, so nothing leaks.
    freeRequestList(requestHead);
    return 0;
}
