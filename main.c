#include "defines.h"
#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];
int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];
int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];
Agent agents[POPULATION];
Hub hubs[HUB_COUNT];
int currentTime = 0;
/*
int currentInfectedHigh = 0;
int infectedCountThisRound = 0;
int infectedCountLastRound = 0;
int RecoveredCountThisRound = 0;
int RecoveredCountLastRound = 0;
int basicReproductionNumber = 0;
int timeSinceLastInfected = 0;
int totalAmountOfInfected = 0;
int averageAmountOfInfected = 0;
*/


int main(){
    //define the matrix size for our simulations, create the array needed for our Agent management,
    //and start the simulation timer
    // it then instantiates the random seed based on the computer clock(?)
    srand(time(NULL));
    // we then do the setup for the simulation before running it to completion
    setupSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, hubs, &currentTime);
    runSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, &currentTime);
    return EXIT_SUCCESS;
}