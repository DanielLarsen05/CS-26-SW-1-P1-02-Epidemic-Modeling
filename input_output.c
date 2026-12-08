#ifndef INPUT_OUTPUT_C
#define INPUT_OUTPUT_C
#include "input_output.h"
#include "matrix.h"
#include "defines.h"
#include <stdio.h>

void setupDataFile(FILE* f){
    fprintf(f, "Susceptible,Infected,Recovered,Vaccinated\n");
}

void printDataToFile(FILE* f, Agent* agents,int *currentInfectedHigh,int *infectedCountThisRound,int *infectedCountLastRound,int *totalAmountOfInfected, int *averageAmountOfInfected,int *RecoveredCountThisRound,int *RecoveredCountLastRound, int *basicReproductionNumber, int *timeSinceLastInfected){
    int countOfSusceptible = getSusceptibleCount(agents);
    int countOfInfected = getInfectedCount(agents);
    int countOfRecovered = getRecoveredCount(agents);
    int countOfVaccinated = getVaccinatedCount(agents);

    int HighestInfectedAmount = *currentInfectedHigh;
    int infectedOneRound = *infectedCountThisRound;
    int infectedLastRound = *infectedCountLastRound;
    int RecoveredOneRound = *RecoveredCountThisRound;
    int RecoveredLastRound = *RecoveredCountLastRound;
    int ReproductionNumber = *basicReproductionNumber;
    int timeLastInfected = *timeSinceLastInfected;
    int totalInfectedTimestep = *totalAmountOfInfected;
    int averageInfected = *averageAmountOfInfected;

    fprintf(f, "HighestInfectedAmount: %d, infectedOneRound: %d,infectedOneRound: %d,RecoveredOneRound: %d,\n RecoveredLastRound: %d,ReproductionNumber: %d,timeLastInfected: %d,totalInfectedTimestep: %d,averageInfected: %d",HighestInfectedAmount,infectedOneRound,infectedLastRound,RecoveredOneRound,RecoveredLastRound,ReproductionNumber,timeLastInfected,totalInfectedTimestep,averageInfected);
    fprintf(f, "%d,%d,%d,%d\n", countOfSusceptible, countOfInfected, countOfRecovered, countOfVaccinated);
}

#endif