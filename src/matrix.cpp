#include <iostream>
#include <iomanip>
#include "matrix.h"

using namespace std;

// Prints the zone connectivity grid with Z1..Z4 headers and a legend.
void displayMatrix(int connectivityMatrix[][MATRIX_SIZE], int size) {
    cout << "\n--- Zone Connectivity Matrix ---\n";
    cout << "    ";
    for (int j = 0; j < size; j++) {
        cout << "Z" << (j + 1) << "  ";
    }
    cout << "\n";

    for (int i = 0; i < size; i++) {
        cout << "Z" << (i + 1) << "  ";
        for (int j = 0; j < size; j++) {
            cout << left << setw(4) << connectivityMatrix[i][j];
        }
        cout << "\n";
    }
    cout << "1 = connected, 0 = not connected\n";
}

// Updates a two-way road connection between two distinct zones.
void updateMatrixConnection(int connectivityMatrix[][MATRIX_SIZE], int size) {
    int zoneA = readIntInRange("Enter first zone (1-4): ", 1, size);
    if (inputEnded()) {
        return;
    }
    int zoneB = readIntInRange("Enter second zone (1-4): ", 1, size);
    if (inputEnded()) {
        return;
    }

    if (zoneA == zoneB) {
        cout << "A zone cannot link to itself.\n";
        return;
    }

    int status = readIntInRange("Enter connection value (1 = connected, 0 = not connected): ", 0, 1);
    if (inputEnded()) {
        return;
    }

    // Roads go both ways, so both symmetric entries are updated together.
    connectivityMatrix[zoneA - 1][zoneB - 1] = status;
    connectivityMatrix[zoneB - 1][zoneA - 1] = status;
    cout << "Connection between Z" << zoneA << " and Z" << zoneB << " set to " << status << ".\n";
}

// Scans one zone's row to list every zone directly connected to it.
void checkZoneConnections(int connectivityMatrix[][MATRIX_SIZE], int size) {
    int zone = readIntInRange("Enter zone to check (1-4): ", 1, size);
    if (inputEnded()) {
        return;
    }

    int row = zone - 1;
    int total = 0;
    for (int j = 0; j < size; j++) {
        if (connectivityMatrix[row][j] == 1) {
            total++;
        }
    }

    if (total == 0) {
        cout << "Zone " << zone << " has no connections.\n";
        return;
    }

    cout << "Zone " << zone << " is connected to: ";
    int printed = 0;
    for (int j = 0; j < size; j++) {
        if (connectivityMatrix[row][j] == 1) {
            if (printed > 0) {
                cout << ", ";
            }
            cout << "Z" << (j + 1);
            printed++;
        }
    }
    cout << " (Total: " << total << ")\n";
}

// Sums each row to find the zone(s) with the highest number of direct connections.
void findMostConnectedZone(int connectivityMatrix[][MATRIX_SIZE], int size) {
    int rowTotals[MATRIX_SIZE];
    int maxConnections = 0;

    for (int i = 0; i < size; i++) {
        int sum = 0;
        for (int j = 0; j < size; j++) {
            sum += connectivityMatrix[i][j];
        }
        rowTotals[i] = sum;
        if (sum > maxConnections) {
            maxConnections = sum;
        }
    }

    if (maxConnections == 0) {
        cout << "No zone connections exist yet.\n";
        return;
    }

    cout << "Most connected zone(s) with " << maxConnections << " connection(s): ";
    int printed = 0;
    for (int i = 0; i < size; i++) {
        if (rowTotals[i] == maxConnections) {
            if (printed > 0) {
                cout << ", ";
            }
            cout << "Z" << (i + 1);
            printed++;
        }
    }
    cout << "\n";
}

// Multiplies the connectivity matrix by itself to count two-step routes via one middle zone.
void showTwoStepRoutes(const int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int result[MATRIX_SIZE][MATRIX_SIZE];

    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += matrix[i][k] * matrix[k][j];
            }
        }
    }

    cout << "\n--- Two-Step Routes Matrix ---\n";
    cout << "    ";
    for (int j = 0; j < MATRIX_SIZE; j++) {
        cout << "Z" << (j + 1) << "  ";
    }
    cout << "\n";

    for (int i = 0; i < MATRIX_SIZE; i++) {
        cout << "Z" << (i + 1) << "  ";
        for (int j = 0; j < MATRIX_SIZE; j++) {
            cout << left << setw(4) << result[i][j];
        }
        cout << "\n";
    }
    cout << "Each number counts the routes from the row zone to the column zone that pass through exactly one middle zone.\n";
}

// Sub-menu for inspecting and updating the 4x4 city zone connectivity matrix.
void matrixFeature(int connectivityMatrix[][MATRIX_SIZE], int size) {
    int choice;
    do {
        cout << "\n===== CITY CONNECTIVITY MATRIX =====\n";
        cout << "[1] Display Connectivity Matrix\n";
        cout << "[2] Add / Update Connection\n";
        cout << "[3] Check Zone Connections\n";
        cout << "[4] Most Connected Zone\n";
        cout << "[5] Show Two-Step Routes\n";
        cout << "[0] Back\n";
        choice = readIntInRange("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                displayMatrix(connectivityMatrix, size);
                break;
            case 2:
                updateMatrixConnection(connectivityMatrix, size);
                break;
            case 3:
                checkZoneConnections(connectivityMatrix, size);
                break;
            case 4:
                findMostConnectedZone(connectivityMatrix, size);
                break;
            case 5:
                showTwoStepRoutes(connectivityMatrix);
                break;
            case 0:
                break;
        }
    } while (choice != 0 && !inputEnded());
}
