#ifndef SETUP_H
#define SETUP_H
#include "defines.h"

void checkSimulationParameters();

void setupSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent *agents, int* currentTime);

void iterateSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime);

void runSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime);

#endif