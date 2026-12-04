#include <iostream>
#include <string>
#include "common.h"
#include "memory.h"

using namespace std;

// Becomes true when the input stream ends (piped file finished or Ctrl+Z).
// After that, every helper returns a safe value so the menus can exit.
bool endOfInput = false;

bool inputEnded() {
    return endOfInput;
}

// Removes spaces and tabs from both ends of the text.
string trimText(const string& text) {
    int start = 0;
    int end = static_cast<int>(text.length()) - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r')) {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r')) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return text.substr(start, end - start + 1);
}

// Reads one whole line. Returns false when there is no more input.
bool readLine(string& line) {
    if (endOfInput || !getline(cin, line)) {
        if (!endOfInput) {
            cout << "\n[Input ended. Closing the program safely.]\n";
        }
        endOfInput = true;
        line = "";
        return false;
    }
    return true;
}

// Checks that the text is a whole number, like "12" or "-5". "1abc" is not.
bool isWholeNumber(const string& text) {
    if (text.empty() || text.length() > 9) {
        return false;
    }
    int start = 0;
    if (text[0] == '-') {
        if (text.length() == 1) {
            return false;
        }
        start = 1;
    }
    for (int i = start; i < static_cast<int>(text.length()); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

int readInt(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!readLine(line)) {
            return 0;
        }
        line = trimText(line);
        if (isWholeNumber(line)) {
            return stoi(line);
        }
        cout << "Invalid input. Please enter a whole number.\n";
    }
}

int readPositiveInt(const string& prompt) {
    while (true) {
        int value = readInt(prompt);
        if (endOfInput) {
            return 1;
        }
        if (value > 0) {
            return value;
        }
        cout << "Invalid input. Please enter a number greater than 0.\n";
    }
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    while (true) {
        int value = readInt(prompt);
        if (endOfInput) {
            return minVal;
        }
        if (value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Invalid input. Please enter a number from " << minVal << " to " << maxVal << ".\n";
    }
}

string readText(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!readLine(line)) {
            return "N/A";
        }
        line = trimText(line);
        if (!line.empty()) {
            return line;
        }
        cout << "Invalid input. This field cannot be blank.\n";
    }
}

// Shows a numbered list and returns the text of the picked option.
string selectOption(const string& title, const string options[], int optionCount) {
    cout << title << "\n";
    for (int i = 0; i < optionCount; i++) {
        cout << "  " << (i + 1) << ". " << options[i] << "\n";
    }
    int choice = readIntInRange("Choose an option: ", 1, optionCount);
    return options[choice - 1];
}

string toLowerStr(const string& text) {
    string result = text;
    for (int i = 0; i < static_cast<int>(result.length()); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] - 'A' + 'a';
        }
    }
    return result;
}

// Cuts long text so table columns made with setw stay aligned.
string fitText(const string& text, int width) {
    if (static_cast<int>(text.length()) < width) {
        return text;
    }
    return text.substr(0, width - 4) + "...";
}

// Loads sample records so the demo does not need typing.
// Roads are out of order on purpose, for the search and sort demos.
void seedSampleData(
    Road roads[], int& roadCount,
    Facility facilities[], int& facilityCount,
    EmergencyUnit units[], int& unitCount,
    Utility utilities[], int& utilityCount,
    ServiceRequest requests[], int& requestCount,
    RequestNode*& requestHead,
    int connectivityMatrix[][MATRIX_SIZE]
) {
    roads[0] = {103, "EDSA Northbound", "Zone 1", 5, "Fair"};
    roads[1] = {101, "Roxas Boulevard", "Zone 2", 3, "Good"};
    roads[2] = {104, "Commonwealth Ave", "Zone 3", 4, "Poor"};
    roads[3] = {102, "Katipunan Ave", "Zone 4", 2, "Good"};
    roadCount = 4;

    facilities[0] = {201, "City General Hospital", "Hospital", "Zone 1", 350, "Open"};
    facilities[1] = {202, "Central High School", "School", "Zone 2", 1200, "Open"};
    facilities[2] = {203, "Rizal Evacuation Hub", "Evacuation Center", "Zone 3", 500, "Under Maintenance"};
    facilityCount = 3;

    units[0] = {301, "Ambulance Alpha", "Zone 1", true, "Idle"};
    units[1] = {302, "Fire Truck 02", "Zone 3", false, "Responding"};
    units[2] = {303, "Police Patrol 07", "Zone 2", true, "Idle"};
    unitCount = 3;

    utilities[0] = {401, "Water Main A", "Zone 1", "Normal", 3};
    utilities[1] = {402, "Power Grid East", "Zone 3", "Warning", 4};
    utilities[2] = {403, "Waste Station B", "Zone 4", "Outage", 5};
    utilityCount = 3;

    requests[0] = {501, "Maria Santos", "Road Repair", "Zone 3", 3, "Pending"};
    requests[1] = {502, "Juan Dela Cruz", "Streetlight", "Zone 2", 2, "In Progress"};
    requests[2] = {503, "Ana Reyes", "Water Leak", "Zone 1", 1, "Resolved"};
    requestCount = 3;

    // The linked list mirrors the requests array.
    for (int i = 0; i < requestCount; i++) {
        appendRequestNode(requestHead, requests[i]);
    }

    // Start with no links, then add Z1-Z2, Z1-Z3, Z2-Z3 and Z3-Z4 both ways.
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            connectivityMatrix[i][j] = 0;
        }
    }
    connectivityMatrix[0][1] = 1;
    connectivityMatrix[1][0] = 1;
    connectivityMatrix[0][2] = 1;
    connectivityMatrix[2][0] = 1;
    connectivityMatrix[1][2] = 1;
    connectivityMatrix[2][1] = 1;
    connectivityMatrix[2][3] = 1;
    connectivityMatrix[3][2] = 1;
}
