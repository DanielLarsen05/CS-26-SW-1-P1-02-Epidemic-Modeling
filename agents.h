#ifndef AGENTS_H
#define AGENTS_H
#include "defines.h"

void moveAgent(Agent* agent, int* agentMatrix);

void moveAgents(int* agentMatrix, Agent* agents);

int calculateMovementRating(Position targetDirection, Position neighborDirection);

Position calculateTargetDirection(Agent* agent);

void switchTarget(Agent* agent);

int compareTwoPositions(Position position1, Position position2);

void spawnAgents(int* agentMatrix, Agent* agents);

void runRecovery(Agent* agents, int currentTime);

void runTransmissions(int* infectedNeighborCountMatrix, Agent* agents, int currentTime);

void setInfectedNeighborCount(int* infectedNeighborCountMatrix, const Agent* agents);

int getInfectedNeighborCount(const Agent* agent, int* infectedNeighborCountMatrix);

State getInfection(int infectedCount);

void runVaccination(Agent* agents, int currentTime);

#endif
