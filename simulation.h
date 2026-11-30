#ifndef SETUP_H
#define SETUP_H
#include "defines.h"

void setupSimulation(int* agentMatrix, int* infectedNeighborCountMatrix, Agent* agents, int* currentTime);

void iterateSimulation(int* agentMatrix, int* infectedNeighborCountMatrix, Agent* agents, int* currentTime);

void runSimulation(int* agentMatrix, int* infectedNeighborCountMatrix, Agent* agents, int* currentTime);

#endif