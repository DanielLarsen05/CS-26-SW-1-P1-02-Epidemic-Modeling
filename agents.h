#ifndef AGENTS_H
#define AGENTS_H
#include "defines.h"

void moveAgent(Agent* agent, int* matrix);

void moveAgents(int* matrix, Agent* agents);

int calculateMovementRating(Position targetDirection, Position neighborDirection);

Position calculateTargetDirection(Agent* agent);

void switchTarget(Agent* agent);

int compareTwoPositions(Position position1, Position position2);

void spawnAgents(int* matrix, Agent* agents);

void runRecovery(Agent* agents, int currentTime);

void runTransmissions(int* matrix, Agent* agents, int currentTime);

void getInfectedNeighborCount(const Agent* agent, int* matrix, Agent* agents, int currentTime, int* infectedMaskCount, int* infectedNoMaskCount);

State getInfection(int infectedMaskCount, int infectedNoMaskCount);

void sentToQuarantine(Agent* agent, int* agentMatrix) ;

void releaseFromQuarantine(Agent* agent, int* agentMatrix,int agentIndex);

void runQuarantineProgram(Agent* agents, const int currentTime, int* agentMatrix);

#endif
