#include "defines.h"
#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initializes the matrices
int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];
int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];
int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];

// Initializes the agents
Agent agents[POPULATION];

int currentTime;

int main(){
    // Instantiates the random seed based on the computer time
    srand(time(NULL));

    // Runs the setup for the simulation and then runs the simulation
    setupSimulation(agentMatrix, hubMatrix, agents, &currentTime);
    runSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, &currentTime);
    return EXIT_SUCCESS;
}