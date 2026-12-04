#ifndef STATISTICS_H
#define STATISTICS_H

#include <string>
#include "common.h"

// City Statistics sub-menu: report with traffic analysis, and the zone matrix.
void cityStatistics(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    ServiceRequest requests[], int requestCount,
    int connectivityMatrix[][MATRIX_SIZE], int matrixSize
);
void showStatisticsReport(
    Road roads[], int roadCount,
    Facility facilities[], int facilityCount,
    EmergencyUnit units[], int unitCount,
    Utility utilities[], int utilityCount,
    ServiceRequest requests[], int requestCount
);

#endif
