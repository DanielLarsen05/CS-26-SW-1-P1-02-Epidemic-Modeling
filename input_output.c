#ifndef INPUT_OUTPUT_C
#define INPUT_OUTPUT_C
#include "input_output.h"
#include "matrix.h"
#include "defines.h"
#include <stdio.h>

void setupDataFile(FILE* f){
    // Prints the four possible Agent states at the top of the given file for reference
    fprintf(f, "Susceptible,Infected,Recovered,Vaccinated\n");
}

void printDataToFile(FILE* f, Agent* agents){
    // Counts how many Agents there are in each state
    int countOfSusceptible = getSusceptibleCount(agents);
    int countOfInfected = getInfectedCount(agents);
    int countOfRecovered = getRecoveredCount(agents);
    int countOfVaccinated = getVaccinatedCount(agents);

    // Then writes the number of the counted states in order
    fprintf(f, "%d,%d,%d,%d\n", countOfSusceptible, countOfInfected, countOfRecovered, countOfVaccinated);
}

#endif