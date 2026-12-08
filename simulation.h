#ifndef SETUP_H
#define SETUP_H
#include "defines.h"

void setupSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, Hub* hubs, int* currentTime);

void iterateSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime, int *RecoveredCountLastRound, int *infectedCountLastRound);

void runSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime);



#endif