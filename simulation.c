#ifndef SETUP_C
#define SETUP_C

#include "simulation.h"
#include "matrix.h"
#include "agents.h"
#include "input_output.h"
#include "hub.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

void setupSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, Hub* hubs, int* currentTime){
    // Checks if there is enough space for the amount of agents we want to use
    int hubSpaces = HUB_SIZE_X*HUB_SIZE_Y*HUB_COUNT;
    int matrixSpaces = MATRIX_SIZE_X*MATRIX_SIZE_Y;
    int emptySpaces = matrixSpaces - hubSpaces;
    printf("Hub space = %d\nMatrix space = %d\nEmpty space = %d\n", hubSpaces, matrixSpaces, emptySpaces);
    // Checks if there is enough space in our matrix for our hubs
    if(hubSpaces > matrixSpaces){
        printf("There is not enough space for the hubs in our matrix. %d/%d\n", hubSpaces, matrixSpaces);
        exit(EXIT_FAILURE);
    }
    if(POPULATION > emptySpaces){
        printf("There is not enough empty space for the amount of agents in our matrix. %d/%d\n", emptySpaces, POPULATION);
        exit(EXIT_FAILURE);
    }
    // Checks if there are enough hubs for amount of agents
    if(hubSpaces < POPULATION){
        printf("There are not enough hub space for agents. %d/%d\n", hubSpaces, POPULATION);
        exit(EXIT_FAILURE);
    }
    // Sets the current time to 0, completely empties the matrix, and spawns agents into the matrix and agent array
    *currentTime = 0;
    emptyMatrix(agentMatrix);
    resetMatrix(infectedNeighborCountMatrix);
    spawnHubs(hubMatrix, hubs, agents);
    spawnAgents(agentMatrix, hubMatrix, agents);
    setInfectedNeighborCount(infectedNeighborCountMatrix, agents);
    //printAgentMatrix(agentMatrix, agents, *currentTime);
}

void iterateSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime, int *infectedCounts, int *recoveredCounts){
    // This function moves the simulation forward by one timestep and accordingly moves the timestep forwards
    srand(time(NULL));
    runRecovery(agents, *currentTime);
    if(QUARANTINE_ACTIVE){
        runQuarantineProgram(agents, *currentTime, agentMatrix, hubMatrix);
    }
    moveAgents(agentMatrix, hubMatrix, agents, *currentTime);
    setInfectedNeighborCount(infectedNeighborCountMatrix, agents);
    runTransmissions(infectedNeighborCountMatrix, agents, *currentTime);
    if(VACCINES_ACTIVE){
        runVaccination(agents, *currentTime);
    }
    *currentTime += TIMESTEP;
    infectedCounts[*currentTime] = getInfectedCount(agents);
    recoveredCounts[*currentTime] = getRecoveredCount(agents);
}

void runSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime){
    double timeSeconds;
    double deltaSeconds;

    int infectedCounts[MAX_SIMULATION_TIMESTEPS];
    int recoveredCounts[MAX_SIMULATION_TIMESTEPS];

    infectedCounts[0] = 0;
    recoveredCounts[0] = 0;

    // Opens the output file to write the results of the simulation into
    FILE* file = fopen("Output/data.csv", "w");
    // Checks if the output file is present
    if(file == NULL){
        printf("Could not open file Output/data.csv");
        exit(EXIT_FAILURE);
    }
    // Prints the hub matrix
    printHubMatrix(hubMatrix);
    // Sets up the data file
    setupDataFile(file);
    // Writes the stats for our agents into the file and then prints the starting matrix into the console
    printDataToFile(file, agents, infectedCounts, recoveredCounts, *currentTime);
    printAgentMatrix(agentMatrix, agents, *currentTime);
    // This is the main loop of the simulation, at the end of the while loop it tests if there are infected left
    // If there are no infected left, or if the simulation has hit the max timesteps, the simulation ends
    while(getInfectedCount(agents) > 0 && *currentTime < MAX_SIMULATION_TIMESTEPS){
        timeSeconds = (double) clock() / CLOCKS_PER_SEC;
        // Moves the simulation forward one step and prints the matrix to console each step
        iterateSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, currentTime, infectedCounts, recoveredCounts);
        printAgentMatrix(agentMatrix, agents, *currentTime);

        // Writes the agent data to the output file
        printDataToFile(file, agents, infectedCounts, recoveredCounts, *currentTime);
        deltaSeconds = (double) clock() / CLOCKS_PER_SEC - timeSeconds;
        double waitSeconds = (double) PRINT_DELAY - deltaSeconds;
        if(VISUAL_MODE && waitSeconds > 0){
            usleep((int)(waitSeconds*1000000));
        }
    }
    // Closes the output file after the simulation ends, as it is no longer needed
    fclose(file);
}

#endif
