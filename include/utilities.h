#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>
#include "common.h"

// Module 4: Utility Monitoring (CRUD on an array of Utility).
void utilityMonitoring(Utility utilities[], int& utilityCount);
int findUtilityById(Utility utilities[], int count, int id);
int readUniqueUtilityId(Utility utilities[], int count);
void deleteUtilityAt(Utility utilities[], int& count, int index);
void addUtility(Utility utilities[], int& count);
void viewUtilities(Utility utilities[], int count);
void updateUtility(Utility utilities[], int count);
void deleteUtility(Utility utilities[], int& count);
void searchUtility(Utility utilities[], int count);

#endif
