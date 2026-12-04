#ifndef EMERGENCY_H
#define EMERGENCY_H

#include <string>
#include "common.h"

// Module 3: Emergency Service Management (CRUD on an array of EmergencyUnit).
void emergencyManagement(EmergencyUnit units[], int& unitCount);
int findUnitById(EmergencyUnit units[], int count, int id);
int readUniqueUnitId(EmergencyUnit units[], int count);
void deleteUnitAt(EmergencyUnit units[], int& count, int index);
void addUnit(EmergencyUnit units[], int& count);
void viewUnits(EmergencyUnit units[], int count);
void updateUnit(EmergencyUnit units[], int count);
void deleteUnit(EmergencyUnit units[], int& count);
void searchUnit(EmergencyUnit units[], int count);

#endif
