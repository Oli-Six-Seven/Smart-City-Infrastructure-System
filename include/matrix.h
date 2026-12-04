#ifndef MATRIX_H
#define MATRIX_H

#include <string>
#include "common.h"

// 4x4 zone connectivity matrix: 1 = connected, 0 = not connected.
void matrixFeature(int connectivityMatrix[][MATRIX_SIZE], int size);
void displayMatrix(int connectivityMatrix[][MATRIX_SIZE], int size);
void updateMatrixConnection(int connectivityMatrix[][MATRIX_SIZE], int size);
void checkZoneConnections(int connectivityMatrix[][MATRIX_SIZE], int size);
void findMostConnectedZone(int connectivityMatrix[][MATRIX_SIZE], int size);
void showTwoStepRoutes(const int matrix[MATRIX_SIZE][MATRIX_SIZE]);

#endif
