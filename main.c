#include "defines.h"
#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initializes the matrices
Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y];

// Initializes the agents
Agent agents[POPULATION];

MitigationPolices activePolices = {False, False, False};

int infectedCounts[MAX_SIMULATION_TIMESTEPS];
int recoveredCounts[MAX_SIMULATION_TIMESTEPS];
double effectiveReproductionNumbers[MAX_SIMULATION_TIMESTEPS];

int currentTime;

int main(){
    // Instantiates the random seed based on the computer time
    srand(time(NULL));

    runMultipleSimulations(matrix, agents, &activePolices, &currentTime, 10, infectedCounts, recoveredCounts, effectiveReproductionNumbers);
    return EXIT_SUCCESS;
}