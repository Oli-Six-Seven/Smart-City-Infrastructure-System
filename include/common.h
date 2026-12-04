#ifndef COMMON_H
#define COMMON_H

#include <string>

// Fixed sizes for every module array and for the zone matrix.
const int MAX_RECORDS = 50;
const int MATRIX_SIZE = 4;

struct Road {
    int id;
    std::string name;
    std::string location;
    int trafficLevel;       // 1 (very low) to 5 (severe); 4 or more is high traffic
    std::string condition;  // Good, Fair or Poor
};

struct Facility {
    int id;
    std::string name;
    std::string type;
    std::string location;
    int capacity;
    std::string status;     // Open, Closed or Under Maintenance
};

struct EmergencyUnit {
    int id;
    std::string unitType;
    std::string location;
    bool available;
    std::string responseStatus;  // Idle, Responding or Returning
};

struct Utility {
    int id;
    std::string type;
    std::string area;
    std::string status;     // Normal, Warning or Outage
    int usageLevel;         // 1 (very low) to 5 (critical)
};

struct ServiceRequest {
    int id;
    std::string requester;
    std::string category;
    std::string location;
    int priority;           // 1 Low, 2 Medium, 3 High
    std::string status;     // Pending, In Progress or Resolved
};

// One node of the request history linked list.
struct RequestNode {
    ServiceRequest data;
    RequestNode* next;

    RequestNode(const ServiceRequest& req) {
        data = req;
        next = nullptr;
    }
};

// Input helpers. Every module reads input only through these.
int readInt(const std::string& prompt);
int readPositiveInt(const std::string& prompt);
int readIntInRange(const std::string& prompt, int minVal, int maxVal);
std::string readText(const std::string& prompt);
std::string selectOption(const std::string& title, const std::string options[], int optionCount);
bool inputEnded();

// Text helpers for searching and for aligned tables.
std::string toLowerStr(const std::string& text);
std::string fitText(const std::string& text, int width);

void seedSampleData(
    Road roads[], int& roadCount,
    Facility facilities[], int& facilityCount,
    EmergencyUnit units[], int& unitCount,
    Utility utilities[], int& utilityCount,
    ServiceRequest requests[], int& requestCount,
    RequestNode*& requestHead,
    int connectivityMatrix[][MATRIX_SIZE]
);

#endif
