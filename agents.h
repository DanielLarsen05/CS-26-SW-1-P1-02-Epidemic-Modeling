#ifndef AGENTS_H
#define AGENTS_H
#include "defines.h"

void moveAgent(Agent* agent,Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],const int currentTime);

void moveAgents(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent* agents,const int currentTime);

double calculateMovementRating(Position targetDirection, Position neighborDirection);

Position calculateTargetDirection(Agent* agent);

void switchTarget(Agent* agent, const int currentTime);

int compareTwoPositions(Position position1, Position position2);

void spawnAgents(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent* agents,Position* hubs);

void distributeHubPositions(Agent* agents, Position* hubs);

void runRecovery(Agent* agents, int currentTime);

void runTransmissions(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime);

void setInfectedNeighborCount(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const Agent* agents);

int getInfectedNeighborCount(const Agent* agent, Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getsInfected(int infectedCount);

void runVaccination(Agent* agents, const int currentTime);

void runQuarantineProgram(Agent* agents, const int currentTime);

int getTotalTimeInfected(Agent* agent, int currentTime);



#endif
