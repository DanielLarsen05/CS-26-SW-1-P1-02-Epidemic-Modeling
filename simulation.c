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

int lessThan(const void* p1, const void* p2){
    double* doubleP1 = (double*) p1;
    double* doubleP2 = (double*) p2;
    if(*doubleP1 < *doubleP2){
        return -1;
    }
    if(*doubleP1 > *doubleP2){
        return 1;
    }
    if(*doubleP1 == *doubleP2){
        return 0;
    }
}

void printAverageTravelTime(Agent* agents, int currentTime){
    double avgTravelTimeArray[POPULATION];
    int dataCount = 0;
    for(int index = 0; index < POPULATION; index++){
        if(agents[index].timesTargetReached == 0){
            continue;
        }
        double avgTravelTime = (double) currentTime / agents[index].timesTargetReached;
        avgTravelTimeArray[dataCount] = avgTravelTime;
        dataCount++;
    }
    qsort(avgTravelTimeArray, dataCount, sizeof(double), lessThan);
    printf("\nAverage travel time = %lf\n", avgTravelTimeArray[dataCount/2]);
}

// Sets up the hubs and agents
void setupSimulation(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent* agents,int* currentTime){

    // Checks if the parameters are valid
    checkSimulationParameters();

    // Resets the current time
    *currentTime = 0;

    Position hubs[HUB_COUNT];
    spawnHubs(matrix, agents, hubs);
    spawnAgents(matrix, agents, hubs);
}

// Runs recovery, vaccination, movement and transmissions of the simulation
void iterateSimulation(
    Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    MitigationPolices* activePolices,
    int* currentTime,
    int* infectedCounts,
    int* recoveredCounts,
    double* effectiveReproductionNumbers,
    int* hubInfectionCount,
    int* indexOfLastVaccinated
){
    // Runs recovery for all agents
    runRecovery(agents, activePolices, *currentTime);

    // Runs vaccination if they are active
    if(activePolices->vaccinesActive){
        runVaccination(agents, *currentTime, indexOfLastVaccinated);
    }

    moveAgents(matrix, agents, *currentTime);

    // Counts how many infected neighbors each cell has
    setInfectedNeighborCount(matrix, agents);
    runTransmissions(matrix, agents, activePolices, *currentTime, hubInfectionCount);

    // Increase the time by 1 timestep
    *currentTime += TIMESTEP;
    infectedCounts[*currentTime] = getInfectedCount(agents);
    recoveredCounts[*currentTime] = getRecoveredCount(agents);
    effectiveReproductionNumbers[*currentTime] = getEffectiveReproductionNumberAtTimestep(infectedCounts, recoveredCounts, *currentTime);
}

/*
Creates the data file and iterates through the simulation
while it prints the data to the file and prints the agent matrix to the terminal
*/
void runSimulation(
    Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    MitigationPolices* activePolices,
    int* currentTime,
    FILE* outputFile,
    int* infectedCounts,
    int* recoveredCounts,
    double* effectiveReproductionNumbers,
    int* hubInfectionCount
){

    infectedCounts[0] = START_INFECTED_COUNT;
    recoveredCounts[0] = 0;
    effectiveReproductionNumbers[0] = 0;
    *hubInfectionCount = 0;

    int indexOfLastVaccinated = 0;

    if(outputFile != NULL){
        // Sets up the data file
        setupDataFile(outputFile);
        // Writes the data for the agents into the file
        printDataToFile(outputFile, agents, infectedCounts, recoveredCounts, *currentTime);
    }

    if(VISUAL_MODE){
        // Prints the hub matrix
        printHubMatrix(matrix);

        // Prints the newly created agent matrix into the terminal
        printAgentMatrix(matrix, agents, *currentTime);
    }

    // The total time the program has been running
    double timeSeconds;
    // The total time of each iteration
    double deltaSeconds;
    // Main loop that runs until there are no infected left or it has reached the max timesteps
    while(getInfectedCount(agents) > 0 && *currentTime < MAX_SIMULATION_TIMESTEPS){
        timeSeconds = (double) clock() / CLOCKS_PER_SEC;

        // Moves the simulation forward one step and prints the matrix to console each step
        iterateSimulation(matrix, agents, activePolices, currentTime, infectedCounts, recoveredCounts, effectiveReproductionNumbers, hubInfectionCount, &indexOfLastVaccinated);
        
        if(VISUAL_MODE){
            printAgentMatrix(matrix, agents, *currentTime);
        }

        if(outputFile != NULL){
            // Writes the agent data to the output file
            printDataToFile(outputFile, agents, infectedCounts, recoveredCounts, *currentTime);
        }
        deltaSeconds = (double) clock() / CLOCKS_PER_SEC - timeSeconds;
        double waitSeconds = (double) PRINT_DELAY - deltaSeconds;
        if(VISUAL_MODE && waitSeconds > 0){
            usleep((int)(waitSeconds*1000000));
        }
    }
}

void runMultipleSimulations(
    Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    MitigationPolices* activePolices,
    int* currentTime,
    int runCount
){
    // Opens the output file to log data
    FILE* combinedMitigationPolicyFile = openFile("Output/combined_mitigation_policies_data.csv");
    fprintf(combinedMitigationPolicyFile, "Control R_e < 1, Control Infected max, Control Remaining susceptible, Control Hub infections, Masks R_e < 1, Masks Infected max, Masks Remaining susceptible, Masks Hub infections, Vaccines R_e < 1, Vaccines Infected max, Vaccines Remaining susceptible, Vaccines Hub infections, Quarantine R_e < 1, Quarantine Infected max, Quarantine Remaining susceptible, Quarantine Hub infections, All polices R_e < 1, All polices Infected max, All polices Remaining susceptible, All polices Hub infections\n");
    for(int simulationIndex = 0; simulationIndex < runCount; simulationIndex++){
        FILE* controlFile = NULL;
        FILE* masksFile = NULL;
        FILE* vaccinesFile = NULL;
        FILE* quarantineFile = NULL;
        FILE* allPolicesFile = NULL;
        if(simulationIndex == 0){
            controlFile = openFile("Output/control_data.csv");
            masksFile = openFile("Output/masks_data.csv");
            vaccinesFile = openFile("Output/vaccines_data.csv");
            quarantineFile = openFile("Output/quarantine_data.csv");
            allPolicesFile = openFile("Output/all_polices_data.csv");
        }

        int infectedCounts[MAX_SIMULATION_TIMESTEPS];
        int recoveredCounts[MAX_SIMULATION_TIMESTEPS];
        double effectiveReproductionNumbers[MAX_SIMULATION_TIMESTEPS];
        int hubInfectionCount = 0;

        // Control
        activePolices->masksActive = False;
        activePolices->quarantineActive = False;
        activePolices->vaccinesActive = False;
        setupSimulation(matrix, agents, currentTime);
        runSimulation(matrix, agents, activePolices, currentTime, controlFile, infectedCounts, recoveredCounts, effectiveReproductionNumbers, &hubInfectionCount);
        int timestepAtInfectionDecline = getTimestepOfInfectionDecline(effectiveReproductionNumbers);
        int infectedPeak = getInfectedPeak(infectedCounts, *currentTime);
        int survivors = POPULATION - recoveredCounts[*currentTime];
        fprintf(combinedMitigationPolicyFile, "%d, %d, %d, %d, ", timestepAtInfectionDecline, infectedPeak, survivors, hubInfectionCount);
        fclose(controlFile);
        //printAverageTravelTime(agents, *currentTime);

        // Masks
        activePolices->masksActive = True;
        activePolices->quarantineActive = False;
        activePolices->vaccinesActive = False;
        setupSimulation(matrix, agents, currentTime);
        runSimulation(matrix, agents, activePolices, currentTime, masksFile, infectedCounts, recoveredCounts, effectiveReproductionNumbers, &hubInfectionCount);
        timestepAtInfectionDecline = getTimestepOfInfectionDecline(effectiveReproductionNumbers);
        infectedPeak = getInfectedPeak(infectedCounts, *currentTime);
        survivors = POPULATION - recoveredCounts[*currentTime];
        fprintf(combinedMitigationPolicyFile, "%d, %d, %d, %d, ", timestepAtInfectionDecline, infectedPeak, survivors, hubInfectionCount);
        fclose(masksFile);

        // Vaccines
        activePolices->masksActive = False;
        activePolices->quarantineActive = False;
        activePolices->vaccinesActive = True;
        setupSimulation(matrix, agents, currentTime);
        runSimulation(matrix, agents, activePolices, currentTime, vaccinesFile, infectedCounts, recoveredCounts, effectiveReproductionNumbers, &hubInfectionCount);
        timestepAtInfectionDecline = getTimestepOfInfectionDecline(effectiveReproductionNumbers);
        infectedPeak = getInfectedPeak(infectedCounts, *currentTime);
        survivors = POPULATION - recoveredCounts[*currentTime];
        fprintf(combinedMitigationPolicyFile, "%d, %d, %d, %d, ", timestepAtInfectionDecline, infectedPeak, survivors, hubInfectionCount);
        fclose(vaccinesFile);

        // Quarantine
        activePolices->masksActive = False;
        activePolices->quarantineActive = True;
        activePolices->vaccinesActive = False;
        setupSimulation(matrix, agents, currentTime);
        runSimulation(matrix, agents, activePolices, currentTime, quarantineFile, infectedCounts, recoveredCounts, effectiveReproductionNumbers, &hubInfectionCount);
        timestepAtInfectionDecline = getTimestepOfInfectionDecline(effectiveReproductionNumbers);
        infectedPeak = getInfectedPeak(infectedCounts, *currentTime);
        survivors = POPULATION - recoveredCounts[*currentTime];
        fprintf(combinedMitigationPolicyFile, "%d, %d, %d, %d, ", timestepAtInfectionDecline, infectedPeak, survivors, hubInfectionCount);
        fclose(quarantineFile);

        // All polices
        activePolices->masksActive = True;
        activePolices->quarantineActive = True;
        activePolices->vaccinesActive = True;
        setupSimulation(matrix, agents, currentTime);
        runSimulation(matrix, agents, activePolices, currentTime, allPolicesFile, infectedCounts, recoveredCounts, effectiveReproductionNumbers, &hubInfectionCount);
        timestepAtInfectionDecline = getTimestepOfInfectionDecline(effectiveReproductionNumbers);
        infectedPeak = getInfectedPeak(infectedCounts, *currentTime);
        survivors = POPULATION - recoveredCounts[*currentTime];
        fprintf(combinedMitigationPolicyFile, "%d, %d, %d, %d\n", timestepAtInfectionDecline, infectedPeak, survivors, hubInfectionCount);
        fclose(allPolicesFile);
        printf("%d / %d\n", simulationIndex+1, runCount);
    }
    fclose(combinedMitigationPolicyFile);
}

#endif
