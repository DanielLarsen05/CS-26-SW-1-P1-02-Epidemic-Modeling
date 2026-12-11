#ifndef MATRIX_H
#define MATRIX_H

#include "defines.h"

void printMatrixValues(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int currentTime);

void printHubMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void printAgentMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime);

void resetMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

void emptyMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

Position getRandomPosition();

Position getRandomEmptyPosition(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getMatrixValue(Position position, Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);
void setMatrixValue(Position position, int value, Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getInfectedCount(Agent* agents);

int getSusceptibleCount(Agent* agents);

int getRecoveredCount(Agent* agents);

int getVaccinatedCount(Agent* agents);

#endif