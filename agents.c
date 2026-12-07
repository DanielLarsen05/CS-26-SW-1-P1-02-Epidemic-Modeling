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

    double selectedMovementRating = -1;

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
            
            // Skips the position the agent was in previously to prevent an endless cycle of back and forth
            if(compareTwoPositions(agent->previousPosition, neighborPosition)){
                continue;
            }

            // Skips positions where there already is an agent present
            if(getMatrixValue(neighborPosition, agentMatrix) != EMPTY){
                continue;
            }

            // Skips positions inside hubs the agent does not have access to
            if(getMatrixValue(neighborPosition, hubMatrix) != EMPTY && getMatrixValue(neighborPosition, hubMatrix) != agent->hubIndex){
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
    agent->previousPosition = agent->position;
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
        if(compareTwoPositions(agent->target, agent->home) && agent->isInQuarantine){
            continue;
        }
        moveAgent(agent, agentMatrix, hubMatrix, currentTime);
    }
}


double calculateMovementRating(Position targetDirection, Position neighborDirection) {
    // Use formula cosine similarity and shift the range from (-1, 1) to (0, 2)
    double scalarProduct = targetDirection.x * neighborDirection.x + targetDirection.y * neighborDirection.y;
    double neighborDirectionLength = sqrt(abs(neighborDirection.x) + abs(neighborDirection.y));
    double targetDirectionLength = sqrt(abs(targetDirection.x) + abs(targetDirection.y));
    double movementRating = scalarProduct / (neighborDirectionLength * targetDirectionLength) + 1;
    // Return the rating
    return movementRating;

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
        agent->previousPosition = randomPosition;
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
        if (compareTwoPositions(agent->target, agent->hubPosition)) {
            agent->target = agent->home;
        } else if (compareTwoPositions(agent->target, agent->home)) {
            agent->target = agent->hubPosition;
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
        // Skip if the agent is not susceptible
        if(agent->state != SUSCEPTIBLE){
            continue;
        }
        int infectedCount = getInfectedNeighborCount(agent, infectedNeighborCountMatrix);
        agent->state = getInfection(infectedCount);

        // If the agent becomes infected, assign the current time as the infection time
        if(agent->state == INFECTED) {
            agent->infectionTime = currentTime;
        }
    }
}

void setInfectedNeighborCount(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const Agent* agents){

    // Empties the earliest entry of the infection matrix
    resetMatrix(infectedNeighborCountMatrix);

    // Iterates through the entire Agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){

        // Defines an agent for use, skipping it if it isn't infected
        Agent agent = agents[agentIndex];
        if(agent.state != INFECTED){
            continue;
        }
        // If the agent is in quarantine and home, they shouldn't be able to infect others
        if(compareTwoPositions(agent.target, agent.home) && agent.isInQuarantine){
            continue;
        }

        // Defines a Position struct and iterates through the neighbouring positions of the agent
        Position neighborDirection;
        for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
            for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){

                // Defines the specific position currently being iterated
                Position neighborPosition = {agent.position.x + neighborDirection.x, agent.position.y + neighborDirection.y};

                // skips the current position if it is outside the matrix
                if(neighborPosition.x < 0 || neighborPosition.x >= MATRIX_SIZE_X){
                    continue;
                }
                if(neighborPosition.y < 0 || neighborPosition.y >= MATRIX_SIZE_Y){
                    continue;
                }

                // Adds a counter to the infectedNeighbourCountMatrix on the position given for later reference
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

    // rolls a random number for whether they get infected or not
    double randomNumber = rand() /(double)RAND_MAX;

    // If the random number (between 0 and 1) is lower than the risk of infection, return infected
    if(randomNumber < riskOfInfection){
        return INFECTED;
    }
    else{
        return SUSCEPTIBLE;
    }
}

void sendToQuarantine(Agent* agent) {
    // Set the agent in quarantine
    agent->isInQuarantine = True;
    // Send them home
    agent->target = agent->home;
}

void releaseFromQuarantine(Agent* agent) {
    // Remove agent from quarantine
    agent->isInQuarantine = False;
}

void runQuarantineProgram(Agent* agents, const int currentTime) {

    // Iterates through the Agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++) {

        // Tests if an agent is in quarantine
        Agent* agent = &agents[agentIndex];
        if(agent->isInQuarantine){
            // If the agent is in quarantine and they have since recovered, release the agent from quarantine
            if(agent->state == RECOVERED){
                releaseFromQuarantine(agent);
            }
        }else{
            // if the agent is not in quarantine and has been infected for enough time, put them in quarantine
            if (agent->state == INFECTED && currentTime - agent->infectionTime >= QUARANTINE_DETECTION_TIME){
                sendToQuarantine(agent);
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

             // Already vaccinated agents get added to the total count without any changes
             } else if (agent->state == VACCINATED) {

                 vaccinatedCount++;
             }
        }
    }
}

#endif
