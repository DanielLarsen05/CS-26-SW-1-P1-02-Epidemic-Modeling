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

void checkSimulationParameters(){
    // The total combined area of the hubs
    int hubsCombinedArea = HUB_SIZE_X*HUB_SIZE_Y*HUB_COUNT;
    // The total area of the matrices
    int matrixArea = MATRIX_SIZE_X*MATRIX_SIZE_Y;
    // The total amount of cells that do not contain hubs
    int emptyCells = matrixArea - hubsCombinedArea;

    // Slet senere
    printf("Hub space = %d\nMatrix space = %d\nEmpty space = %d\n", hubsCombinedArea, matrixArea, emptyCells);

    // Checks if there is enough area in the matrix for the hubs
    if(hubsCombinedArea > matrixArea){
        printf("There is not enough area for the hubs in the matrix. %d/%d\n", hubsCombinedArea, matrixArea);
        exit(EXIT_FAILURE);
    }

    // Checks if there are enough empty cells in the matrix for the agents
    if(POPULATION > emptyCells){
        printf("There are not enough empty cells for the amount of agents in the matrix. %d/%d\n", emptyCells, POPULATION);
        exit(EXIT_FAILURE);
    }

    // Checks if there is enough hub area for the amount of agents
    if(hubsCombinedArea < POPULATION){
        printf("There is not enough hub area for the agents. %d/%d\n", hubsCombinedArea, POPULATION);
        exit(EXIT_FAILURE);
    }
}

// Sets up the hubs and agents
void setupSimulation(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    int* currentTime
){

    // Checks if the parameters are valid
    checkSimulationParameters();

    // Resets the current time
    *currentTime = 0;

    Position hubs[HUB_COUNT];
    spawnHubs(hubMatrix, agents, hubs);
    spawnAgents(agentMatrix, hubMatrix, agents, hubs);
}

// Runs recovery, vaccination, movement and transmissions of the simulation
void iterateSimulation(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents, int*
    currentTime
){
    // Runs recovery for all agents
    runRecovery(agents, *currentTime);

    // Runs vaccination if they are active
    if(VACCINES_ACTIVE){
        runVaccination(agents, *currentTime);
    }

    moveAgents(agentMatrix, hubMatrix, agents, *currentTime);

    // Counts how many infected neighbors each cell has
    setInfectedNeighborCount(infectedNeighborCountMatrix, agents);
    runTransmissions(infectedNeighborCountMatrix, agents, *currentTime);

    // Increase the time by 1 timestep
    *currentTime += TIMESTEP;
    infectedCounts[*currentTime] = getInfectedCount(agents);
    recoveredCounts[*currentTime] = getRecoveredCount(agents);
}

/*
Creates the data file and iterates through the simulation
while it prints the data to the file and prints the agent matrix to the terminal
*/
void runSimulation(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    int* currentTime
){
    int infectedCounts[MAX_SIMULATION_TIMESTEPS];
    int recoveredCounts[MAX_SIMULATION_TIMESTEPS];

    infectedCounts[0] = 0;
    recoveredCounts[0] = 0;
    // Opens the output file to log data
    FILE* file = fopen("Output/data.csv", "w");

    // Checks if the output file is available 
    if(file == NULL){
        printf("Could not open file Output/data.csv");
        exit(EXIT_FAILURE);
    }

    // Sets up the data file
    setupDataFile(file);
    // Writes the data for the agents into the file
    printDataToFile(file, agents, infectedCounts, recoveredCounts, *currentTime);

    // Prints the hub matrix
    printHubMatrix(hubMatrix);

    // Prints the newly created agent matrix into the terminal
    printAgentMatrix(agentMatrix, agents, *currentTime);

    // The total time the program has been running
    double timeSeconds;
    // The total time of each iteration
    double deltaSeconds;
    // Main loop that runs until there are no infected left or it has reached the max timesteps
    while(getInfectedCount(agents) > 0 && *currentTime < MAX_SIMULATION_TIMESTEPS){
        timeSeconds = (double) clock() / CLOCKS_PER_SEC;

        // Moves the simulation forward one step and prints the matrix to console each step
        iterateSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, currentTime, infectedCounts, recoveredCounts);
        
        if(VISUAL_MODE){
            printAgentMatrix(agentMatrix, agents, *currentTime);
        }

        // Writes the agent data to the output file
        printDataToFile(file, agents, infectedCounts, recoveredCounts, *currentTime);
        deltaSeconds = (double) clock() / CLOCKS_PER_SEC - timeSeconds;
        double waitSeconds = (double) PRINT_DELAY - deltaSeconds;
        if(VISUAL_MODE && waitSeconds > 0){
            usleep((int)(waitSeconds*1000000));
        }
    }

    // Closes the output file and saves the data to the file
    fclose(file);
}

#endif
