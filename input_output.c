#ifndef INPUT_OUTPUT_C
#define INPUT_OUTPUT_C
#include "input_output.h"
#include "matrix.h"
#include "defines.h"
#include "agents.h"
#include <stdio.h>
#include <stdlib.h>

void setupDataFile(FILE* f){
    fprintf(f, "Susceptible, Infected, Recovered, Vaccinated, Reproduction Number\n");
}

// int *currentInfectedHigh,int *infectedCountThisRound,int *infectedCountLastRound,int *totalAmountOfInfected, int *averageAmountOfInfected,int *RecoveredCountThisRound,int *RecoveredCountLastRound, int *basicReproductionNumber, int *timeSinceLastInfected
void printDataToFile(FILE* f, Agent* agents, int* infectedCounts, int* recoveredCounts, int currentTime){
    int countOfSusceptible = getSusceptibleCount(agents);
    int countOfInfected = getInfectedCount(agents);
    int countOfRecovered = getRecoveredCount(agents);
    int countOfVaccinated = getVaccinatedCount(agents);
    double ReproductionNumber = basicReproductionNumber(agents, infectedCounts, recoveredCounts, currentTime);

    /*int HighestInfectedAmount = *currentInfectedHigh;
    int infectedOneRound = *infectedCountThisRound;
    int infectedLastRound = *infectedCountLastRound;
    int RecoveredOneRound = *RecoveredCountThisRound;
    int RecoveredLastRound = *RecoveredCountLastRound;
    int timeLastInfected = *timeSinceLastInfected;
    int totalInfectedTimestep = *totalAmountOfInfected;
    int averageInfected = *averageAmountOfInfected;*/

    //fprintf(f, "HighestInfectedAmount: %d, infectedOneRound: %d,infectedOneRound: %d,RecoveredOneRound: %d,\n RecoveredLastRound: %d,ReproductionNumber: %d,timeLastInfected: %d,totalInfectedTimestep: %d,averageInfected: %d",HighestInfectedAmount,infectedOneRound,infectedLastRound,RecoveredOneRound,RecoveredLastRound,ReproductionNumber,timeLastInfected,totalInfectedTimestep,averageInfected);
    fprintf(f, "%d, %d, %d, %d, %lf\n", countOfSusceptible, countOfInfected, countOfRecovered, countOfVaccinated, ReproductionNumber);
}

FILE* openFile(char* fileName){
    FILE* file = fopen(fileName, "w");
    if(file == NULL){
        printf("Could not open file %s", fileName);
        exit(EXIT_FAILURE);
    }
    return file;
}

#endif