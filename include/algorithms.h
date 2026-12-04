#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include "common.h"

// Search and Sort Center: hand-written searches and sorts on the roads array.
void searchAndSortCenter(Road roads[], int roadCount);
int linearSearchRoadById(Road roads[], int count, int targetId);
int linearSearchRoadByName(Road roads[], int count, const std::string& targetName);
int binarySearchRoadById(Road roads[], int count, int targetId);
bool isSortedById(Road roads[], int count);
void swapRoads(Road& a, Road& b);
void bubbleSortById(Road roads[], int count);
void selectionSortByName(Road roads[], int count);
void insertionSortByCondition(Road roads[], int count);

#endif
