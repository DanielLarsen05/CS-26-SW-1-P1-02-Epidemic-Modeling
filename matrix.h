#ifndef MATRIX_H
#define MATRIX_H

#include "defines.h"

void printHubMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void printAgentMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime);

void matrixResetInfectedNeighborCount(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void matrixEmptyHubIndex(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void matrixEmptyAgentIndex(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

Position getRandomPosition();

Position getRandomEmptyPosition(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getInfectedCount(Agent* agents);

int getSusceptibleCount(Agent* agents);

int getRecoveredCount(Agent* agents);

int getVaccinatedCount(Agent* agents);

#endif