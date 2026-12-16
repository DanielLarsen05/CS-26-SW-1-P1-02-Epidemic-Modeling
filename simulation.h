#ifndef SETUP_H
#define SETUP_H
#include "defines.h"
#include <stdio.h>

void checkSimulationParameters();

void setupSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent *agents, int* currentTime);

void printAverageTravelTime(Agent* agents, int currentTime);

void iterateSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, int* infectedcounts, int* getRecoveredCounts, double* effectiveReproductionNumbers, int* hubInfectionCount, int* indexOfLastVaccinated);

void runSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, FILE* outputFile, int* infectedCounts, int* recoveredCounts, double* effectiveReproductionNumbers, int* hubInfectionCount);

void runMultipleSimulations(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, int runCount, int* infectedCounts, int* recoveredCounts, double* effectiveReproductionNumbers);

#endif