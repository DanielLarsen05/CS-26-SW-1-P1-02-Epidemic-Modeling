#ifndef AGENTS_C
#define AGENTS_C
#include "agents.h"
#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void moveAgent(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const int currentTime) {
    // Collects the current position of the agent
    Position selectedPosition = {agent->position.x, agent->position.y};

    int selectedMovementRating = -1;

    // Calculates target direction
    Position targetDirection = calculateTargetDirection(agent);

    // Iterates the agents eight neighboring positions
    Position neighborDirection;
    for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
        for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){
            // Skips own position
            if(neighborDirection.x == 0 && neighborDirection.y == 0){
                continue;
            }
            // Finds neighbor position
            Position neighborPosition = {
                agent->position.x + neighborDirection.x,
                agent->position.y + neighborDirection.y
            };

            // Skips positions outside the matrix
            if(neighborPosition.x < 0 || neighborPosition.x >= MATRIX_SIZE_X){
                continue;
            }
            if(neighborPosition.y < 0 || neighborPosition.y >= MATRIX_SIZE_Y){
                continue;
            }
            // Skips positions where there already is an agent present
            if(getMatrixValue(neighborPosition, agentMatrix) != EMPTY){
                continue;
            }
            // Skips positions inside hubs the agent does not have access to
            if(getMatrixValue(neighborPosition, hubMatrix) != EMPTY && getMatrixValue(neighborPosition, hubMatrix) != agent->hubPosition.hub->index){
                continue;
            }
            // Skips agent's own position
            if (neighborDirection.x == 0 && neighborDirection.y == 0) {
                continue;
            }

            // Calculates and returns total movement rating for a neighbor position
            int movementRating = calculateMovementRating(targetDirection, neighborDirection);

            // Selects the position with the highest movement rating
            if(movementRating > selectedMovementRating){
                selectedPosition.x = neighborPosition.x;
                selectedPosition.y = neighborPosition.y;
                selectedMovementRating = movementRating;
            }
        }
    }

    // Skips the following lines if the agent's final position is the same as before
    if(compareTwoPositions(selectedPosition, agent->position)){
        return;
    }
    // Updates the agent's position in the matrix
    int agentIndex = getMatrixValue(agent->position, agentMatrix);
    setMatrixValue(selectedPosition, agentIndex, agentMatrix);
    setMatrixValue(agent->position, EMPTY, agentMatrix);
    // Updates the agent's position
    agent->position = selectedPosition;
    switchTarget(agent, currentTime);
}


void moveAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, const int currentTime){
    // Iterates through the entire given agent array for the moveAgent function
    for(int index=0;index<POPULATION;index++){
        Agent* agent = &agents[index];
        if(currentTime - agent->timeAtTargetArrival < RESTING_TIME){
            continue;
        }
        if(agent->isInQuarantine){
            continue;
        }
        moveAgent(agent, agentMatrix, hubMatrix, currentTime);
    }
}


int calculateMovementRating(Position targetDirection, Position neighborDirection) {
    int movementRating = 2;

    // Adds 1 for each matching direction
    // Subtracts 1 for each opposite direction

    if(targetDirection.y == neighborDirection.y){
        movementRating += 1;
    } else if (targetDirection.y == -neighborDirection.y){
        movementRating -= 1;
    }

    if(targetDirection.x == neighborDirection.x){
        movementRating += 1;
    } else if(targetDirection.x == -neighborDirection.x){
        movementRating -= 1;
    }

    return movementRating;
}

Position calculateTargetDirection(Agent* agent) {
    // Finds the difference between the agent's current position and the target position
    int diffX = agent->target.x - agent->position.x;
    int diffY = agent->target.y - agent->position.y;
    Position targetDiff = {diffX, diffY};
    Position targetDirection = {0, 0};

    // Calculates target direction
    if (targetDiff.x > 0) {
        targetDirection.x = 1;
    } else if (targetDiff.x < 0) {
        targetDirection.x = -1;
    }

    if (targetDiff.y > 0) {
        targetDirection.y = 1;
    } else if (targetDiff.y < 0) {
        targetDirection.y = -1;
    }
    return targetDirection;
}


void spawnAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents){
    // Creates agents until the amount equals the population cap
    for(int index=0;index<POPULATION;index++){
        // Finds a random empty position and instantiates a new agent
        Position randomPosition = getRandomEmptyPosition(agentMatrix, hubMatrix);
        Agent* agent = &agents[index];

        // Creates starting position
        agent->position = randomPosition;
        setMatrixValue(randomPosition, index, agentMatrix);
        agent->home = randomPosition;

        // Sets up time at target arrival
        agent->timeAtTargetArrival = 0;

        agent->isInQuarantine = False;

        // If the agent is the first one created it becomes infected as Patient 0
        if(index == 0){
            agent->state = INFECTED;
            agent->infectionTime = 0;
        } else{
            agent->state = SUSCEPTIBLE;
            agent->infectionTime = -1;
        }
    }
}

void switchTarget(Agent* agent, const int currentTime) {
    // Checks if the agent has reached its target
    if (compareTwoPositions(agent->position, agent->target)) {
        agent->timeAtTargetArrival = currentTime;
        // If it has, then make the currently unused 'hub' into its new target position
        if (compareTwoPositions(agent->target, agent->hubPosition.position)) {
            agent->target = agent->home;
        } else if (compareTwoPositions(agent->target, agent->home)) {
            agent->target = agent->hubPosition.position;
        }
    }
}


int compareTwoPositions(Position position1, Position position2) {
    // If the position is the same, returns true, and false if not
    if (position1.x != position2.x || position1.y != position2.y) {
        return False;
    }  return True;
}

void runRecovery(Agent* agents, int currentTime){
    // Iterates through the entire agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){
        // Checks if the selected agent has been infected longer or equal to the infection duration
        Agent* agent = &agents[agentIndex];
        if (agent->state == INFECTED && currentTime - agent->infectionTime >= INFECTION_DURATION) {
            // If they've gone past the infection duration, they become recovered
            agent->state = RECOVERED;
        }
    }
}


void runTransmissions(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime){
    // Iterates through the entire agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){
        Agent* agent = &agents[agentIndex];
        if(agent->isInQuarantine){
            continue;
        }
        // Checks if the agent is susceptible
        if(agent->state == SUSCEPTIBLE){
            int infectedCount = getInfectedNeighborCount(agent, infectedNeighborCountMatrix);
            agent->state = getInfection(infectedCount);
            // If the agent becomes infected, assign the current time as the infection time
            if(agent->state == INFECTED) {
                agent->infectionTime = currentTime;
            }
        }
    }
}

void setInfectedNeighborCount(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const Agent* agents){
    resetMatrix(infectedNeighborCountMatrix);
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){
        Agent agent = agents[agentIndex];
        if(agent.state != INFECTED){
            continue;
        }
        Position neighborDirection;
        for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
            for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){
                Position neighborPosition = {agent.position.x + neighborDirection.x, agent.position.y + neighborDirection.y};
                if(neighborPosition.x < 0 || neighborPosition.x >= MATRIX_SIZE_X){
                    continue;
                }
                if(neighborPosition.y < 0 || neighborPosition.y >= MATRIX_SIZE_Y){
                    continue;
                }
                int infectedCount = getMatrixValue(neighborPosition, infectedNeighborCountMatrix);
                setMatrixValue(neighborPosition, infectedCount+1, infectedNeighborCountMatrix);
            }
        }
    }
}

int getInfectedNeighborCount(const Agent* agent, int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    return getMatrixValue(agent->position, infectedNeighborCountMatrix);
}

State getInfection(int infectedCount){
    // Converts TRANSMISSION_RISK_PERCENT to a probability between 0-1
    double p;
    if(MASKS_ACTIVE){
        p = TRANSMISSION_RISK_MASK_PERCENT/100.0;
    } else{
        p = TRANSMISSION_RISK_PERCENT/100.0;
    }

    // Calculates the risk of at least one of the infected neighbors transmitting the infection
    double riskOfInfection = 1-pow(1.0-p, infectedCount);
    double randomNumber = rand() /(double)RAND_MAX;
    // If the random number (between 0 and 1) is lower than the risk of infection, return infected
    if(randomNumber < riskOfInfection){
        return INFECTED;
    }
    else{
        return SUSCEPTIBLE;
    }
}

void sendToQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]) {
    // Removes the agent from the matrix
    setMatrixValue(agent->position,EMPTY, agentMatrix);
    agent->isInQuarantine = True;
}

void releaseFromQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int agentIndex) {
    // Inserts the agent on a random open space
    Position randomPosition = getRandomEmptyPosition(agentMatrix, hubMatrix);
    setMatrixValue(randomPosition,agentIndex,agentMatrix);
    agent->position = randomPosition;
    agent->isInQuarantine = False;
}

void runQuarantineProgram(Agent* agents, const int currentTime, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]) {
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++) {
        // Checks if they have been out long enough to be quarantined
        Agent* agent = &agents[agentIndex];
        if(agent->isInQuarantine){
            if(agent->state == RECOVERED){
                releaseFromQuarantine(agent, agentMatrix, hubMatrix, agentIndex);
            }
        }else{
            if (agent->state == INFECTED && currentTime - agent->infectionTime >= QUARANTINE_DETECTION_TIME){
                sendToQuarantine(agent, agentMatrix);
            }
        }
    }
}

void runVaccination(Agent* agents, const int currentTime) {
    // Checks if vaccinations should start yet, ends the function if not
    if (currentTime <= VACCINATION_START) {
        return;
    } else {
        // Maximum limit for amount of vaccinated agents at a given time
        int vaccinatedMax = VACCINATION_RATE * (currentTime - VACCINATION_START);
        // Counts how many have been vaccinated in total
        int vaccinatedCount = 0;
        // Goes through all agents until VACCINATION_RATE is reached
        for (int agentIndex = 0; agentIndex < POPULATION && vaccinatedCount < vaccinatedMax; agentIndex++) {
             Agent* agent = &agents[agentIndex];
             // Only susceptible agents can be vaccinated
             if (agent->state == SUSCEPTIBLE) {
                 agent->state = VACCINATED;
                 vaccinatedCount ++;
             } else if (agent->state == VACCINATED) {
                 // Already vaccinated agents get added to the total count without any changes
                 vaccinatedCount++;
             }
        }
    }
}
// checks the infected to find the highest amount
void highestAmountOfInfected(int* currentInfectedHigh, Agent *agents) {
    int infectedCount = getInfectedCount(agents);
    if (infectedCount > *currentInfectedHigh) {*currentInfectedHigh = infectedCount;}
}
// checks the difference between this time step and last time step in amount of infected
int amountOfInfectedThisRound(Agent *agents, int* infectedCounts, int* recoveredCounts, int currentTime) {
    int infectedCount = infectedCounts[currentTime];
    int newRecovered = recoveredCounts[currentTime] - recoveredCounts[currentTime-1];
    int infectedCountLastRound = infectedCounts[currentTime-1];
    return infectedCount + newRecovered - infectedCountLastRound;
}
// checks the difference between this time step and last time step in amount of recovered
int amountOfRecoveredThisRound(Agent *agents, int recoveredCountLastRound) {
    int RecoveredCount = getRecoveredCount(agents);
    return RecoveredCount - recoveredCountLastRound;
}
// caculate the basic repoduction number
double basicReproductionNumber(Agent *agents, int* infectedCounts, int* recoveredCounts, int currentTime) {
    int sumOfPreviousNewInfected = 0;
    int sumOfPreviousTotalInfected = 0;
    int timestepsToGoThrough = INFECTION_DURATION/5;
    int startingTimestep = currentTime - timestepsToGoThrough;
    if(startingTimestep <= 0){
        return 0;
    }
    for(int timestep = startingTimestep; timestep <= currentTime; timestep++){
        int newInfected = amountOfInfectedThisRound(agents, infectedCounts, recoveredCounts, timestep);
        sumOfPreviousNewInfected += newInfected;
        sumOfPreviousTotalInfected += infectedCounts[timestep];
    }
    double averageNewInfections = (double) sumOfPreviousNewInfected / timestepsToGoThrough;
    double averageTotalInfected = (double) sumOfPreviousTotalInfected / timestepsToGoThrough;
    double reproductionNumber = averageNewInfections / averageTotalInfected * INFECTION_DURATION;
    //printf("sum of new I = %d sum of I = %d\n", sumOfPreviousNewInfected, sumOfPreviousTotalInfected);
    //printf("R0 = %lf avg new I = %lf avg I = %lf\n", reproductionNumber, averageNewInfections, averageTotalInfected);
    return reproductionNumber;
}
// if there is a break in the amount of infected it will display it
void turnBetweenGettingInfected(int *timeSinceLastInfected, int *infectedCountThisRound) {
    if (infectedCountThisRound == 0) {timeSinceLastInfected++;}
    else {timeSinceLastInfected = 0;}
}
// finder medianen
void medianOverTimesteps(int *infectedPerTimesteps[MAX_SIMULATION_TIMESTEPS], int *infectedCountThisRound, int currentTime,Agent *agent, int *medianOfInfected){
    *infectedPerTimesteps[currentTime] = *infectedCountThisRound;
    if (currentTime == MAX_SIMULATION_TIMESTEPS || getInfectedCount(agent) == 0) {
        if (*infectedPerTimesteps[currentTime/2] % 2 != 0) {
            *medianOfInfected = (*infectedPerTimesteps[currentTime/2] + *infectedPerTimesteps[currentTime/2]) / 2;
        } else{
            *medianOfInfected = *infectedPerTimesteps[currentTime/2];
        }
    }
}
// gennemsnit af infected over alle timesteps
void averageOverTimesteps(int *infectedCountThisRound, int *totalAmountOfInfected,int *averageAmountOfInfected, Agent *agent, int currentTime) {
    *totalAmountOfInfected = *totalAmountOfInfected + *infectedCountThisRound;
    if (currentTime == MAX_SIMULATION_TIMESTEPS || getInfectedCount(agent) == 0) {*averageAmountOfInfected = *totalAmountOfInfected/currentTime;}
}


#endif
