#ifndef FACILITIES_H
#define FACILITIES_H

#include <string>
#include "common.h"

// Module 2: Public Facility Management (CRUD on an array of Facility).
void facilityManagement(Facility facilities[], int& facilityCount);
int findFacilityById(Facility facilities[], int count, int id);
int readUniqueFacilityId(Facility facilities[], int count);
void deleteFacilityAt(Facility facilities[], int& count, int index);
void addFacility(Facility facilities[], int& count);
void viewFacilities(Facility facilities[], int count);
void updateFacility(Facility facilities[], int count);
void deleteFacility(Facility facilities[], int& count);
void searchFacility(Facility facilities[], int count);

#endif
