#ifndef MATRIX_C
#define MATRIX_C
#include "defines.h"
#include "agents.h"
#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

void printVerticalLine(int length){
    for(int i = 0; i < length; i++){
        printf("-");
    }
}

void printHubMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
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
            int hubIndex = matrix[currentPosition.x][currentPosition.y].hubIndex;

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

void printAgentMatrix(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime){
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
            int agentIndex = matrix[currentPosition.x][currentPosition.y].agentIndex;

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

void matrixResetInfectedNeighborCount(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        for(int column = 0; column < MATRIX_SIZE_X; column++){
            matrix[column][row].infectedNeighborCount = 0;
        }
    }
}

void matrixEmptyHubIndex(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        for(int column = 0; column < MATRIX_SIZE_X; column++){
            matrix[column][row].hubIndex = EMPTY;
        }
    }
}

void matrixEmptyAgentIndex(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    for(int row = 0; row < MATRIX_SIZE_Y; row++){
        for(int column = 0; column < MATRIX_SIZE_X; column++){
            matrix[column][row].agentIndex = EMPTY;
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

Position getRandomEmptyPosition(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    // Takes a random position
    Position randomPosition = getRandomPosition();
    // If it's not empty, it will continue taking a new position until it gets an empty position
    while(matrix[randomPosition.x][randomPosition.y].agentIndex != EMPTY || matrix[randomPosition.x][randomPosition.y].hubIndex != EMPTY){
        randomPosition = getRandomPosition();
    }

    // Returns the found Empty position
    return randomPosition;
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

#endif
