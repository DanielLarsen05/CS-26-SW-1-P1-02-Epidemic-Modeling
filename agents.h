#ifndef AGENTS_H
#define AGENTS_H
#include "defines.h"

void moveAgent(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const int currentTime);

void moveAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, const int currentTime);

double calculateMovementRating(Position targetDirection, Position neighborDirection);

Position calculateTargetDirection(Agent* agent);

void switchTarget(Agent* agent, const int currentTime);

int compareTwoPositions(Position position1, Position position2);

void spawnAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, Position* hubs);

void distributeHubPositions(Agent* agents, Position* hubs);

void runRecovery(Agent* agents, MitigationPolices* activePolices, int currentTime);

void runTransmissions(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, MitigationPolices* activePolices, int currentTime);

void setInfectedNeighborCount(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const Agent* agents);

int getInfectedNeighborCount(const Agent* agent, int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]);

int getsInfected(int infectedCount, MitigationPolices* activePolices);

void runVaccination(Agent* agents, const int currentTime);

void runQuarantineProgram(Agent* agents, const int currentTime);

int getTotalTimeInfected(Agent* agent, int currentTime);



void highestAmountOfInfected(int* currentInfectedHigh, Agent *agents);

int amountOfInfectedThisRound(Agent *agents, int* infectedCounts, int* recoveredCounts, int currentTime);

int amountOfRecoveredThisRound(Agent *agents, int recoveredCountLastRound);

double basicReproductionNumber(Agent *agents, int* infectedCounts, int* recoveredCounts, int currentTime);

void turnBetweenGettingInfected(int *timeSinceLastInfected, int *infectedCountThisRound);

void medianOverTimesteps(int *infectedPerTimesteps[MAX_SIMULATION_TIMESTEPS], int *infectedCountThisRound, int currentTime,Agent *agent, int *medianOfInfected);

void averageOverTimesteps(int *infectedCountThisRound, int *totalAmountOfInfected,int *averageAmountOfInfected, Agent *agent, int currentTime);
#endif
