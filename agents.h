#ifndef AGENTS_H
#define AGENTS_H
#include "defines.h"

void moveAgent(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const int currentTime);

void moveAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, const int currentTime);

int calculateMovementRating(Position targetDirection, Position neighborDirection);

Position calculateTargetDirection(Agent* agent);

void switchTarget(Agent* agent, const int currentTime);

int compareTwoPositions(Position position1, Position position2);

void spawnAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents);

void runRecovery(Agent* agents, int currentTime);

void runTransmissions(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime);

void setInfectedNeighborCount(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const Agent* agents);

int getInfectedNeighborCount(const Agent* agent, int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

State getInfection(int infectedCount);

void runVaccination(Agent* agents, const int currentTime);

void sendToQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]) ;

void releaseFromQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int agentIndex);

void runQuarantineProgram(Agent* agents, const int currentTime, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

#endif
