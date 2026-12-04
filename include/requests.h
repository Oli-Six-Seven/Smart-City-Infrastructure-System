#ifndef REQUESTS_H
#define REQUESTS_H

#include <string>
#include "common.h"

// Module 5: Citizen Service Requests (array store plus a linked list history).
void citizenServiceRequests(ServiceRequest requests[], int& requestCount, RequestNode*& requestHead);
int findRequestById(ServiceRequest requests[], int count, int id);
int readUniqueRequestId(ServiceRequest requests[], int count);
void deleteRequestAt(ServiceRequest requests[], int& count, int index);
void addRequest(ServiceRequest requests[], int& count, RequestNode*& requestHead);
void viewRequests(ServiceRequest requests[], int count);
void updateRequest(ServiceRequest requests[], int count, RequestNode* requestHead);
void deleteRequest(ServiceRequest requests[], int& count, RequestNode*& requestHead);
void searchRequest(ServiceRequest requests[], int count);

#endif
