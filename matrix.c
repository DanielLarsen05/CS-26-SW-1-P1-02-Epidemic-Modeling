#ifndef MATRIX_C
#define MATRIX_C
#include "defines.h"
#include "agents.h"
#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>


// Skal slettes
void printMatrixValues(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int currentTime){
    // Writes the current timestep of the simulation
    printf("Time: %d\n", currentTime);

    for(int row = 0; row < MATRIX_SIZE_Y; row++){

        // If it's the first line, it just makes a |, while on other layers it creates a new line before doing so
        if(row == 0){
            printf("|");
        } else{
            printf("\n|");
        }

        for(int column = 0; column < MATRIX_SIZE_X; column++){

            // Write out the index number state in the cell, or nothing if empty
            // Followed by another |
            Position currentPosition = {column, row};
            int value = getMatrixValue(currentPosition, matrix);
            printf("%2d|", value);
        }
    }

    // Creates 2 new lines so there's a gap for the next timestep to be printed
    printf("\n\n");
}

void printVerticalLine(int length){
    for(int i = 0; i < length; i++){
        printf("-");
    }
}

void printHubMatrix(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    printf("Hub matrix:\n");
    printVerticalLine(MATRIX_SIZE_X*3+1);
    printf("\n");
    // Iterates through the rows of the matrix
    for(int row = 0; row < MATRIX_SIZE_Y; row++){

        // Each row, starts with a "|"
        printf("|");

        // Iterates through the columns of the matrix
        for(int column = 0; column < MATRIX_SIZE_X; column++){

            // Gets the current position
            Position currentPosition = {column, row};
            // Gets the index of the hub in the current position
            int hubIndex = getMatrixValue(currentPosition, hubMatrix);

            if(hubIndex == EMPTY){
                printf("  |");
            } else{
                printf("%2d|", hubIndex);
            }
        }
        if(row < MATRIX_SIZE_Y-1){
            printf("\n");
        }
    }
    printf("\n");
    printVerticalLine(MATRIX_SIZE_X*3+1);
    // Creates a double newline to make a gap for future printing
    printf("\n\n");
}

void printAgentMatrix(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime){
    printf("Time: %d\n", currentTime);

    printVerticalLine(MATRIX_SIZE_X*4+1);
    printf("\n");

    // Iterates through the rows of the matrix
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        printf("|");

        // Iterates through the columns of the matrix
        for(int column = 0; column < MATRIX_SIZE_X; column++){

            // Gets the current position
            Position currentPosition = {column, row};
            // Gets the index of the agent in the current position
            int agentIndex = getMatrixValue(currentPosition, agentMatrix);

            if(agentIndex == EMPTY){
                printf("   |");
                continue;
            }

            // Get the state from the agent
            State state = agents[agentIndex].state;
            // Print the state of the agent
            switch (state)
            {
            case SUSCEPTIBLE:
                printf("S%02d|", agentIndex);
                break;
            case INFECTED:
                printf("I%02d|", agentIndex);
                break;
            case RECOVERED:
                printf("R%02d|", agentIndex);
                break;
            case VACCINATED:
                printf("V%02d|", agentIndex);
                break;
            }
        }
        if(row < MATRIX_SIZE_Y-1){
            printf("\n");
        }
    }
    printf("\n");
    printVerticalLine(MATRIX_SIZE_X*4+1);
    // Creates a double newline to make a gap for future printing
    printf("\n\n");
}

void resetMatrix(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        for(int column = 0; column < MATRIX_SIZE_Y; column++){
            Position currentPosition = {column, row};
            setMatrixValue(currentPosition, 0, matrix);
        }
    }
}

void emptyMatrix(int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        for(int column = 0; column < MATRIX_SIZE_Y; column++){
            Position currentPosition = {column, row};
            setMatrixValue(currentPosition, EMPTY, matrix);
        }
    }
}

Position getRandomPosition(){
    // Picks two random numbers up to matrix size
    int randomX = rand() % MATRIX_SIZE_X;
    int randomY = rand() % MATRIX_SIZE_Y;
    Position randomPosition = {randomX, randomY};
    return randomPosition;
}

Position getRandomEmptyPosition(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]
){
    // Takes a random position
    Position randomPosition = getRandomPosition();

    // If it's not empty, it will continue taking a new position until it gets an empty position
    while(getMatrixValue(randomPosition, agentMatrix) != EMPTY || getMatrixValue(randomPosition, hubMatrix) != EMPTY){
        randomPosition = getRandomPosition();
    }

    // Returns the found Empty position
    return randomPosition;
}

int getMatrixValue(Position position, int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){

    // Grabs the value in the matrix of a given position
    return matrix[position.x][position.y];
}

void setMatrixValue(Position position, int value, int matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){

    // Replaces a value at the given position in the matrix
    matrix[position.x][position.y] = value;
}

int getInfectedCount(Agent* agents){
    // Initializes a counter
    int infectedCount = 0;

    // Counts infected agents
    for(int index = 0; index < POPULATION; index++) {
        if (agents[index].state == INFECTED){
            infectedCount++;
        }
    }

    return infectedCount;
}

int getSusceptibleCount(Agent* agents){
    // Initializes a counter
    int susceptibleCount = 0;

    // Counts susceptible agents
    for(int index = 0; index < POPULATION; index++) {
        if (agents[index].state == SUSCEPTIBLE){
            susceptibleCount++;
        }
    }

    return susceptibleCount;
}

int getRecoveredCount(Agent* agents){
    // Initializes a counter
    int recoveredCount=0;

    // Counts recovered agents
    for(int index = 0; index < POPULATION; index++) {
        if (agents[index].state == RECOVERED){
            recoveredCount++;
        }
    }

    return recoveredCount;
}

int getVaccinatedCount(Agent* agents){
    // Initializes a counter
    int vaccinatedCount=0;

    // Counts vaccinated agents
    for(int index = 0; index < POPULATION; index++) {
        if (agents[index].state == VACCINATED){
            vaccinatedCount++;
        }
    }

    return vaccinatedCount;
}

void getAgentStateCount(
    Agent* agents,
    int* countOfSusceptible,
    int* countOfInfected,
    int* countOfRecovered,
    int* countOfVaccinated
    ) {
    for(int index = 0; index < POPULATION; index++) {
        switch (agents[index].state) {
            case SUSCEPTIBLE:
                (*countOfSusceptible)++;
                break;
            case INFECTED:
                (*countOfInfected)++;
                break;
            case RECOVERED:
                (*countOfRecovered)++;
                break;
            case VACCINATED:
                (*countOfVaccinated)++;
                break;
            default:
                printf("Undefined agentState %d\n, check matrix.c/getAgentState()", agents[index].state);
        }
    }
}

#endif
