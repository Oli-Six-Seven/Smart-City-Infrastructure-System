#ifndef ROADS_H
#define ROADS_H

#include <string>
#include "common.h"

// Module 1: Road and Transportation Management (CRUD on an array of Road).
void roadManagement(Road roads[], int& roadCount);
int findRoadById(Road roads[], int count, int id);
int readUniqueRoadId(Road roads[], int count);
void deleteRoadAt(Road roads[], int& count, int index);
void addRoad(Road roads[], int& count);
void viewRoads(Road roads[], int count);
void updateRoad(Road roads[], int count);
void deleteRoad(Road roads[], int& count);
void searchRoad(Road roads[], int count);
void printRoadByPointer(const Road* roadPtr);

#endif
