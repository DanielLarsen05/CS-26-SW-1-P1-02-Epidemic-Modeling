#ifndef SETUP_H
#define SETUP_H
#include "defines.h"
#include <stdio.h>

void checkSimulationParameters();

void setupSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent *agents, int* currentTime);

void printAverageTravelTime(Agent* agents, int currentTime);

void iterateSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, int *RecoveredCountLastRound, int *infectedCountLastRound, int* indexOfLastVaccinated);

void runSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, FILE* outputFile);

void runMultipleSimulations(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int* currentTime, int runCount);

#endif