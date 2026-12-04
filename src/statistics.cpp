#include <iostream>
#include <iomanip>
#include "statistics.h"
#include "matrix.h"
#include "memory.h"

using namespace std;

// Computes city-wide counts with loops and runs dynamic traffic analysis.
void showStatisticsReport(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    ServiceRequest requests[], int requestCount
) {
    int highTrafficRoads = 0;
    int poorConditionRoads = 0;
    for (int i = 0; i < roadCount; i++) {
        if (roads[i].trafficLevel >= 4) {
            highTrafficRoads++;
        }
        if (roads[i].condition == "Poor") {
            poorConditionRoads++;
        }
    }

    int openFacilities = 0;
    for (int i = 0; i < facilityCount; i++) {
        if (facilities[i].status == "Open") {
            openFacilities++;
        }
    }

    int availableUnits = 0;
    for (int i = 0; i < unitCount; i++) {
        if (units[i].available) {
            availableUnits++;
        }
    }

    int warningUtilities = 0;
    int outageUtilities = 0;
    for (int i = 0; i < utilityCount; i++) {
        if (utilities[i].status == "Warning") {
            warningUtilities++;
        } else if (utilities[i].status == "Outage") {
            outageUtilities++;
        }
    }

    int pendingRequests = 0;
    int inProgressRequests = 0;
    int resolvedRequests = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status == "Pending") {
            pendingRequests++;
        } else if (requests[i].status == "In Progress") {
            inProgressRequests++;
        } else if (requests[i].status == "Resolved") {
            resolvedRequests++;
        }
    }

    cout << "\n===== CITY STATISTICS REPORT =====\n";
    cout << left << setw(32) << "Total Roads:" << roadCount << "\n";
    cout << left << setw(32) << "High-Traffic Roads (>= 4):" << highTrafficRoads << "\n";
    cout << left << setw(32) << "Roads in Poor Condition:" << poorConditionRoads << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(32) << "Total Facilities:" << facilityCount << "\n";
    cout << left << setw(32) << "Open Facilities:" << openFacilities << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(32) << "Total Emergency Units:" << unitCount << "\n";
    cout << left << setw(32) << "Available Emergency Units:" << availableUnits << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(32) << "Total Utilities:" << utilityCount << "\n";
    cout << left << setw(32) << "Utilities in Warning:" << warningUtilities << "\n";
    cout << left << setw(32) << "Utilities in Outage:" << outageUtilities << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(32) << "Total Service Requests:" << requestCount << "\n";
    cout << left << setw(32) << "Pending Requests:" << pendingRequests << "\n";
    cout << left << setw(32) << "In Progress Requests:" << inProgressRequests << "\n";
    cout << left << setw(32) << "Resolved Requests:" << resolvedRequests << "\n";
    cout << "----------------------------------------\n";

    // Average and maximum traffic are calculated via dynamic allocation in memory.cpp.
    double avgTraffic = 0.0;
    int maxTraffic = 0;
    analyzeTrafficDynamic(roads, roadCount, avgTraffic, maxTraffic);

    if (roadCount == 0) {
        cout << "No road data for traffic analysis.\n";
    } else {
        cout << left << setw(32) << "Average Traffic Level:" << fixed << setprecision(2) << avgTraffic << "\n";
        cout << left << setw(32) << "Maximum Traffic Level:" << maxTraffic << "\n";
        cout.unsetf(ios::fixed);
        cout << setprecision(6);
    }
}

// Sub-menu for city statistics and the zone connectivity matrix.
void cityStatistics(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    ServiceRequest requests[], int requestCount,
    int connectivityMatrix[][MATRIX_SIZE], int matrixSize
) {
    int choice;
    do {
        cout << "\n===== CITY STATISTICS =====\n";
        cout << "[1] Statistics & Traffic Analysis\n";
        cout << "[2] City Connectivity Matrix\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 2);

        switch (choice) {
            case 1:
                showStatisticsReport(roads, roadCount, facilities, facilityCount,
                                     units, unitCount, utilities, utilityCount,
                                     requests, requestCount);
                break;
            case 2:
                matrixFeature(connectivityMatrix, matrixSize);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
