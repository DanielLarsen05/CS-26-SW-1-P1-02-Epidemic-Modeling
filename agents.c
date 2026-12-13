#ifndef AGENTS_C
#define AGENTS_C
#include "agents.h"
#include "matrix.h"
#include "hub.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void moveAgent(
    Agent* agent,
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    const int currentTime
){
    // The position the agent will move to at the end of the function
    Position selectedPosition = {agent->position.x, agent->position.y};
    // The rating of the selected position
    double selectedMovementRating = -1;

    // Calculates target direction
    Position targetDirection = calculateTargetDirection(agent);

    // Iterates the agents eight neighboring positions
    Position neighborDirection;
    for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
        for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){

            // Skips agents own position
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

            // Skips occupied cells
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
                selectedPosition = neighborPosition;
                selectedMovementRating = movementRating;
            }
        }
    }

    // Skips the following lines if the agent's final position is the same as before
    if(compareTwoPositions(selectedPosition, agent->position)){
        return;
    }

    // Updates the agent's position in the matrix
    int index = getMatrixValue(agent->position, agentMatrix);
    setMatrixValue(selectedPosition, index, agentMatrix);
    setMatrixValue(agent->position, EMPTY, agentMatrix);

    // Updates the agent's position
    agent->previousPosition = agent->position;
    agent->position = selectedPosition;

    switchTarget(agent, currentTime);
}


void moveAgents(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    const int currentTime
){
    // Iterates through all agents and moves them individually
    for(int index = 0; index < POPULATION; index++){
        int timeSpentAtTarget = currentTime - agents[index].timeAtTargetArrival;
        if(timeSpentAtTarget < RESTING_TIME){
            continue;
        }
        // If the agent is home and in quarantine then it should not move until it gets out of quarantine
        if(compareTwoPositions(agents[index].position, agents[index].home) && agents[index].isInQuarantine){
            continue;
        }
        moveAgent(&agents[index], agentMatrix, hubMatrix, currentTime);
    }
}


double calculateMovementRating(Position targetDirection, Position neighborDirection) {
    // Use formula cosine similarity and shift the range from (-1, 1) to (0, 2)
    double scalarProduct = targetDirection.x * neighborDirection.x + targetDirection.y * neighborDirection.y;
    double neighborDirectionLength = sqrt(pow(neighborDirection.x, 2.0) + pow(neighborDirection.y, 2.0));
    double targetDirectionLength = sqrt(pow(targetDirection.x, 2.0) + pow(targetDirection.y, 2.0));
    double movementRating = scalarProduct / (neighborDirectionLength * targetDirectionLength) + 1;
    // Return the rating
    return movementRating;
}

Position calculateTargetDirection(Agent* agent) {
    // Finds the distance between the agent's current position and the target position
    int distX = agent->target.x - agent->position.x;
    int distY = agent->target.y - agent->position.y;
    Position targetDirection = {distX, distY};
    return targetDirection;
}

// Assigns the starting position, states, quarantine of all agents
void spawnAgents(
    int agentMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    Position* hubs
){
    emptyMatrix(agentMatrix);
    
    // Assigns the values to the agents fields
    for(int index = 0; index < POPULATION; index++){
        // Finds a random empty position
        Position randomPosition = getRandomEmptyPosition(agentMatrix, hubMatrix);

        // Assigns starting position
        agents[index].position = randomPosition;
        setMatrixValue(randomPosition, index, agentMatrix);
        agents[index].previousPosition = randomPosition;
        agents[index].home = randomPosition;

        agents[index].timeAtTargetArrival = 0;

        // Assigns the state of the agent
        if(index < START_INFECTED_COUNT){
            agents[index].state = INFECTED;
            agents[index].infectionTime = 0;
        } else{
            agents[index].state = SUSCEPTIBLE;
        }

        agents[index].isInQuarantine = False;
    }

    // Assigns all agents to a cell in a hub
    distributeHubPositions(agents, hubs);

}

// Distributes agents between hubs
void distributeHubPositions(Agent* agents, Position* hubs){
    int agentsPerHub = POPULATION / HUB_COUNT;

    // Find out how many leftover agents there would be
    int agentsRest = POPULATION % HUB_COUNT;

    for(int hubIndex = 0; hubIndex < HUB_COUNT; hubIndex++){

        // Determine if hub needs 1 more agent
        int hasExtra = hubIndex < agentsRest;
        int agentCount = agentsPerHub + hasExtra;

        // Determine location of first agent per hub
        int firstAgentInHub;
        if (hasExtra) {
            firstAgentInHub = hubIndex * agentsPerHub + hubIndex;
        } else {
            firstAgentInHub = hubIndex * agentsPerHub + agentsRest;
        }

        // Distribute agent's target in a hub
        Position hubStartPosition = hubs[hubIndex];
        int agentSizeX = 1;
        int agentSizeY = 1;

        spreadEvenly(hubs[hubIndex], firstAgentInHub, HUB_SIZE_X, HUB_SIZE_Y, agentSizeX, agentSizeY, agentCount, agents, &setupAgentHub);

        // Set an agent's belinging to hub index
        for (int agentIndex = firstAgentInHub; agentIndex < firstAgentInHub + agentCount; agentIndex++) {
            agents[agentIndex].hubIndex = hubIndex;
        }
    }
}

void switchTarget(Agent* agent, const int currentTime) {
    // Checks if the agent has reached its target
    if (compareTwoPositions(agent->position, agent->target)) {
        agent->timeAtTargetArrival = currentTime;

        // Switch target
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

void runRecovery(Agent* agents, MitigationPolices* activePolices, int currentTime){
    // Iterates through the entire agent array
    for(int index = 0; index < POPULATION ; index++){
        if(agents[index].state != INFECTED){
            continue;
        }

        int timeInfected = currentTime - agents[index].infectionTime;
        if (timeInfected > INFECTION_DURATION) {
            agents[index].state = RECOVERED;
        }
    }
    // If we have Quarantines active in the simulation, it runs the quarantine program
    if(activePolices->quarantineActive){
        runQuarantineProgram(agents, currentTime);
    }
}


void runTransmissions(
    int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    MitigationPolices* activePolices,
    int currentTime
){
    // Iterates through the entire agent array
    for(int index = 0; index < POPULATION; index++){
        // Skip if the agent is not susceptible
        if(agents[index].state != SUSCEPTIBLE){
            continue;
        }
        int infectedCount = getMatrixValue(agents[index].position, infectedNeighborCountMatrix);

        if(getsInfected(infectedCount, activePolices)) {
            agents[index].state = INFECTED;
            agents[index].infectionTime = currentTime;
        }
    }
}

void setInfectedNeighborCount(
    int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    const Agent* agents
){
    // Resets the infected neighbor matrix
    resetMatrix(infectedNeighborCountMatrix);

    // Iterates through the entire agent array
    for(int index = 0; index < POPULATION; index++){
        if(agents[index].state != INFECTED){
            continue;
        }

        // If the agent is in quarantine and home, they should not be able to infect others
        if(compareTwoPositions(agents[index].position, agents[index].home) && agents[index].isInQuarantine){
            continue;
        }

        // The direction of the neighbor in relation to the agent
        Position neighborDirection;
        for(neighborDirection.x = -1; neighborDirection.x <= 1; neighborDirection.x++) {
            for(neighborDirection.y = -1; neighborDirection.y <= 1; neighborDirection.y++){

                // The position of the neighbor
                Position neighborPosition = {
                    agents[index].position.x + neighborDirection.x,
                    agents[index].position.y + neighborDirection.y
                };
                
                // Skips positions outside the matrix
                if(neighborPosition.x < 0 || neighborPosition.x >= MATRIX_SIZE_X){
                    continue;
                }
                if(neighborPosition.y < 0 || neighborPosition.y >= MATRIX_SIZE_Y){
                    continue;
                }

                // Adds 1 for all neighbors
                int infectedCount = getMatrixValue(neighborPosition, infectedNeighborCountMatrix);
                setMatrixValue(neighborPosition, infectedCount+1, infectedNeighborCountMatrix);
            }
        }
    }
}


int getInfectedNeighborCount(const Agent* agent, int infectedNeighborCountMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y]){
    return getMatrixValue(agent->position, infectedNeighborCountMatrix);
}


int getsInfected(int infectedCount, MitigationPolices* activePolices){
    // Converts TRANSMISSION_RISK_PERCENT to a probability between 0-1
    double p;
    if(activePolices->masksActive){
        p = TRANSMISSION_RISK_MASK_PERCENT/100.0;
    } else{
        p = TRANSMISSION_RISK_PERCENT/100.0;
    }

    // Calculates the risk of at least one of the infected neighbors transmitting the infection
    double riskOfInfection = 1.0-pow(1.0-p, infectedCount);

    // rolls a random number for whether they get infected or not
    double randomNumber = (double) rand() / RAND_MAX;

    // If the random number (between 0 and 1) is lower than the risk of infection, return infected
    if(randomNumber < riskOfInfection){
        return True;
    }
    else{
        return False;
    }
}

void runQuarantineProgram(Agent* agents, const int currentTime) {
    // Iterates through the Agent array
    for(int index = 0; index < POPULATION; index++) {
        // Releases recovered agents from quarantine
        if(agents[index].state == RECOVERED && agents[index].isInQuarantine){
            // Sets the agent in quarantine
            agents[index].isInQuarantine = True;
            // Sends agent home
            agents[index].target = agents[index].home;
        }
        // Checks if infected agents should be sent to quarantine
        else if(agents[index].state == INFECTED && !agents[index].isInQuarantine){
            int timeInfected = currentTime - agents[index].infectionTime;
            if (timeInfected > QUARANTINE_DETECTION_TIME){
                // Removes agent from quarantine
                agents[index].isInQuarantine = False;
            }
        }
    }
}

void runVaccination(Agent* agents, const int currentTime) {

    // Checks if vaccinations should start yet
    if (currentTime <= VACCINATION_START) {
        return;
    }

    // Maximum limit for amount of vaccinated agents at a given time
    int vaccinatedMax = VACCINATION_RATE * (currentTime - VACCINATION_START);

    // Counts how many have been vaccinated in total
    int vaccinatedCount = 0;

    // Goes through all agents until VACCINATION_RATE is reached
    for (int index = 0; index < POPULATION && vaccinatedCount < vaccinatedMax; index++) {

        // Only susceptible agents can be vaccinated
        if (agents[index].state == SUSCEPTIBLE) {
            agents[index].state = VACCINATED;
            vaccinatedCount++;
        }
        // Already vaccinated agents get added to the total count
        else if (agents[index].state == VACCINATED) {
            vaccinatedCount++;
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


int getTotalTimeInfected(Agent* agent, int currentTime){
    return currentTime - agent->infectionTime;
}



#endif
