#ifndef MATRIX_H
#define MATRIX_H

#include "defines.h"

void printMatrixValues(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int currentTime);

void printHubMatrix(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void printAgentMatrix(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime);

void resetMatrix(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void emptyMatrix(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

Position getRandomPosition();

Position getRandomEmptyPosition(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getMatrixValue(Position position, int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);
void setMatrixValue(Position position, int value, int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getInfectedCount(Agent* agents);

int getSusceptibleCount(Agent* agents);

int getRecoveredCount(Agent* agents);

int getVaccinatedCount(Agent* agents);

void getAgentStateCount(Agent* agents, int* countOfSusceptible, int* countOfInfected, int* countOfRecovered, int* countOfVaccinated);

#endif