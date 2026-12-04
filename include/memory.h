#ifndef MEMORY_H
#define MEMORY_H

#include <string>
#include "common.h"

// Pointers, dynamic memory, the request linked list and System Information.
void systemInformation();
void runPointerDemo();
void analyzeTrafficDynamic(Road roads[], int roadCount, double& avgTraffic, int& maxTraffic);
void appendRequestNode(RequestNode*& head, const ServiceRequest& req);
bool updateRequestNode(RequestNode* head, int id, const ServiceRequest& updated);
bool deleteRequestNodeById(RequestNode*& head, int id);
void displayRequestList(RequestNode* head);
void freeRequestList(RequestNode*& head);

#endif
