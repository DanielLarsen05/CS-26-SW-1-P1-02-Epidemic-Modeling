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
    //Check if there is enough space for the amount of agents we want to use
    int hubSpaces = HUB_SIZE_X*HUB_SIZE_Y*HUB_COUNT;
    int matrixSpaces = MATRIX_SIZE_X*MATRIX_SIZE_Y;
    int emptySpaces = matrixSpaces - hubSpaces;
    printf("Hub space = %d\nMatrix space = %d\nEmpty space = %d\n", hubSpaces, matrixSpaces, emptySpaces);
    //Check if there is enough space in our matrix for our hubs
    if(hubSpaces > matrixSpaces){
        printf("There is not enough space for the hubs in our matrix. %d/%d\n", hubSpaces, matrixSpaces);
        exit(EXIT_FAILURE);
    }
    if(POPULATION > emptySpaces){
        printf("There is not enough empty space for the amount of agents in our matrix. %d/%d\n", emptySpaces, POPULATION);
        exit(EXIT_FAILURE);
    }
    //Check if there are enough hubs for our agents.
    if(hubSpaces < POPULATION){
        printf("There are not enough hub space for agents. %d/%d\n", hubSpaces, POPULATION);
        exit(EXIT_FAILURE);
    }
    // sets the current time to 0, completely empties the matrix, and spawns agents into the matrix and Agent array
    *currentTime = 0;
    emptyMatrix(agentMatrix);
    resetMatrix(infectedNeighborCountMatrix);
    spawnHubs(hubMatrix, hubs, agents);
    spawnAgents(agentMatrix, hubMatrix, agents);
    setInfectedNeighborCount(infectedNeighborCountMatrix, agents);
    //printAgentMatrix(agentMatrix, agents, *currentTime);
}

void iterateSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime){
    // this function moves the simulation forwards by one timestep and accordingly moves the timestep forwards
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
}

void runSimulation(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int* currentTime){
    double timeSeconds;
    double deltaSeconds;
    //opens the output file to write the results of the simulation into
    FILE* file = fopen("Output/data.csv", "w");
    //checks if the output file is present
    if(file == NULL){
        printf("Could not open file Output/data.txt");
        exit(EXIT_FAILURE);
    }
    // Print the hub matrix
    printHubMatrix(hubMatrix);
    //setup the data file
    setupDataFile(file);
    // this writes the stats for our agents into the file and then prints the starting matrix into the console
    printDataToFile(file, agents);
    printAgentMatrix(agentMatrix, agents, *currentTime);
    // this is the main loop of the simulation, at the end of the while loop it tests if there are infected left
    // if there are no infected left, or if they simulation has hit the max timesteps, the simulation ends
    while(getInfectedCount(agents) > 0 && *currentTime < MAX_SIMULATION_TIMESTEPS){
        timeSeconds = (double) clock() / CLOCKS_PER_SEC;
        // this moves the simulation forwards one step and prints the matrix to console each step
        iterateSimulation(agentMatrix, infectedNeighborCountMatrix, hubMatrix, agents, currentTime);
        printAgentMatrix(agentMatrix, agents, *currentTime);

        // it then writes the agent data to the output file
        printDataToFile(file, agents);
        deltaSeconds = (double) clock() / CLOCKS_PER_SEC - timeSeconds;
        double waitSeconds = (double) PRINT_DELAY - deltaSeconds;
        if(VISUAL_MODE && waitSeconds > 0){
            usleep((int)(waitSeconds*1000000));
        }
    }
    // after the simulation has ended, it closes the output file as it is bo longer needed
    fclose(file);
}

#endif
