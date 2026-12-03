#ifndef AGENTS_C
#define AGENTS_C
#include "agents.h"
#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void moveAgent(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], const int currentTime) {
    //collects the current position of the agent
    Position selectedPosition = {agent->position.x, agent->position.y};

    int selectedMovementRating = -1;

    // Calculate target direction
    Position targetDirection = calculateTargetDirection(agent);

    // Iterates the agents eight neighboring positions
    Position neighborDirection;
    for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
        for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){
            //Skip own position
            if(neighborDirection.x == 0 && neighborDirection.y == 0){
                continue;
            }
            // Finds neighbor position
            Position neighborPosition = {
                agent->position.x + neighborDirection.x,
                agent->position.y + neighborDirection.y
            };

            // Skip positions outside the matrix and occupied positions
            if(neighborPosition.x < 0 || neighborPosition.x >= MATRIX_SIZE_X){
                continue;
            }
            if(neighborPosition.y < 0 || neighborPosition.y >= MATRIX_SIZE_Y){
                continue;
            }
            // Skip positions where there already is an agent present
            if(getMatrixValue(neighborPosition, agentMatrix) != EMPTY){
                continue;
            }
            // Skip positions that is inside a hub the agent does not have access to
            if(getMatrixValue(neighborPosition, hubMatrix) != EMPTY && getMatrixValue(neighborPosition, hubMatrix) != agent->hubPosition.hub->index){
                continue;
            }
            // Skip agents own position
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

    // if the final selected position is the position the agent is currently standing in
    // then skip the following lines
    if(compareTwoPositions(selectedPosition, agent->position)){
        return;
    }
    // Updates the agent position in the matrix
    int agentIndex = getMatrixValue(agent->position, agentMatrix);
    setMatrixValue(selectedPosition, agentIndex, agentMatrix);
    setMatrixValue(agent->position, EMPTY, agentMatrix);
    // Updates the agents position
    agent->position = selectedPosition;
    switchTarget(agent, currentTime);
}


void moveAgents(int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, const int currentTime){
    //iterates through the entire given Agent array for the moveAgent function
    for(int index=0;index<POPULATION;index++){
        Agent* agent = &agents[index];
        if(currentTime - agent->timeAtTargetArrival < RESTING_TIME){
            continue;
        }
        if(agent->activeMitigationPolicies.isInQuarantine){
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
    //finds the difference between the agent's current position and the target position
    int diffX = agent->target.x - agent->position.x;
    int diffY = agent->target.y - agent->position.y;
    Position targetDiff = {diffX, diffY};
    Position targetDirection = {0, 0};

    // Calculate target direction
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
    // creates agents until the amount equals the Population cap
    for(int index=0;index<POPULATION;index++){
        // finds a random empty position and instantiates a new agent
        Position randomPosition = getRandomEmptyPosition(agentMatrix, hubMatrix);
        Agent* agent = &agents[index];

        // start postion
        agent->position = randomPosition;
        setMatrixValue(randomPosition, index, agentMatrix);
        agent->home = randomPosition;

        // Setup time at target arrival
        agent->timeAtTargetArrival = 0;

        agent->activeMitigationPolicies.isInQuarantine = False;

        // if the agent is the first one created, then it becomes infected as Patient 0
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
    //checks if the Agent has reached it's target
    if (compareTwoPositions(agent->position, agent->target)) {
        agent->timeAtTargetArrival = currentTime;
        //if it has, then make the currently unused 'hub' into it's new target position
        if (compareTwoPositions(agent->target, agent->hubPosition.position)) {
            agent->target = agent->home;
        } else if (compareTwoPositions(agent->target, agent->home)) {
            agent->target = agent->hubPosition.position;
        }
    }
}


int compareTwoPositions(Position position1, Position position2) {
    // if the position is the same, returns true, and false if not
    if (position1.x != position2.x || position1.y != position2.y) {
        return False;
    }  return True;
}

void runRecovery(Agent* agents, int currentTime){
    // iterates through the entire Agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){
        // checks if the selected agent has been infected longer or equal to the infection duration
        Agent* agent = &agents[agentIndex];
        if (agent->state == INFECTED && currentTime - agent->infectionTime >= INFECTION_DURATION) {
            // if they've gone past the infection duration, they become recovered
            agent->state = RECOVERED;
        }
    }
}


void runTransmissions(int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, int currentTime){
    //iterates through the entire Agent array
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++){
        Agent* agent = &agents[agentIndex];
        if(agent->activeMitigationPolicies.isInQuarantine){
            continue;
        }
        //checks if the agent is susceptible
        if(agent->state == SUSCEPTIBLE){
            int infectedCount = getInfectedNeighborCount(agent, infectedNeighborCountMatrix);
            agent->state = getInfection(infectedCount);
            // if the Agent becomes infected, assign the current time as the infection time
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
    // converts TRANSMISSION_RISK_PERCENT to a probability between 0-1
    double p;
    if(MASKS_ACTIVE){
        p = TRANSMISSION_RISK_MASK_PERCENT/100.0;
    } else{
        p = TRANSMISSION_RISK_PERCENT/100.0;
    }

    // calculates the risk of at least one of the infected neighbors transmits the infection
    double riskOfInfection = 1-pow(1.0-p, infectedCount);
    double randomNumber = rand() /(double)RAND_MAX;
    //if the random number (between 0 and 1) is lower than risk of infection, return infected
    if(randomNumber < riskOfInfection){
        return INFECTED;
    }
    else{
        return SUSCEPTIBLE;
    }
}

void sendToQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]) {
    // removes the agent from the matrix
    setMatrixValue(agent->position,EMPTY, agentMatrix);
    agent->activeMitigationPolicies.isInQuarantine = True;
}

void releaseFromQuarantine(Agent* agent, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int agentIndex) {
    // insert the agent on a random open space
    Position randomPosition = getRandomEmptyPosition(agentMatrix, hubMatrix);
    setMatrixValue(randomPosition,agentIndex,agentMatrix);
    agent->position = randomPosition;
    agent->activeMitigationPolicies.isInQuarantine = False;
}

void runQuarantineProgram(Agent* agents, const int currentTime, int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]) {
    for(int agentIndex=0;agentIndex<POPULATION;agentIndex++) {
        // checks if they have been out long enough to be quarantined
        Agent* agent = &agents[agentIndex];
        if(agent->activeMitigationPolicies.isInQuarantine){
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
    // First it checks to see if vaccinations should start yet, and ends the function if not
    if (currentTime <= VACCINATION_START) {
        return;
    } else {
        // Maximum limit for amount of vaccinated agents at a given time
        int vaccinatedMax = VACCINATION_RATE * (currentTime - VACCINATION_START);
        // The counter for how many have been vaccinated in total
        int vaccinatedCount = 0;
        // Go through all agents until VACCINATION_RATE is reached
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

#endif
