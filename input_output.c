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

void printDataToFile(FILE* f, Agent* agents, int* countOfVaccinated){
    // Counts how many Agents there are in each state
    int countOfSusceptible = 0;
    int countOfInfected = 0;
    int countOfRecovered = 0;

    //resets count of Vaccinated for recounting (safety measure)
    *countOfVaccinated = 0;

    getAgentStateCount(agents, &countOfSusceptible, &countOfInfected, &countOfRecovered, countOfVaccinated);

    // Then writes the number of the counted states in order
    fprintf(f, "%d,%d,%d,%d\n", countOfSusceptible, countOfInfected, countOfRecovered, *countOfVaccinated);
}

#endif