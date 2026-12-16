#ifndef AGENTS_C
#define AGENTS_C
#include "agents.h"
#include "matrix.h"
#include "hub.h"
#include <stdlib.h>
#include <math.h>

void moveAgent(Agent* agent,Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],const int currentTime){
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
            if(matrix[neighborPosition.x][neighborPosition.y].agentIndex != EMPTY){
                continue;
            }

            // Skips positions inside hubs the agent does not have access to
            if(matrix[neighborPosition.x][neighborPosition.y].hubIndex != EMPTY && matrix[neighborPosition.x][neighborPosition.y].hubIndex != agent->hubIndex){
                continue;
            }

            // Calculates and returns total movement rating for a neighbor position
            double movementRating = calculateMovementRating(targetDirection, neighborDirection);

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
    int index = matrix[agent->position.x][agent->position.y].agentIndex;
    matrix[selectedPosition.x][selectedPosition.y].agentIndex = index;
    matrix[agent->position.x][agent->position.y].agentIndex = EMPTY;

    // Updates the agent's position
    agent->previousPosition = agent->position;
    agent->position = selectedPosition;

    switchTarget(agent, currentTime);
}


void moveAgents(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],Agent* agents,const int currentTime){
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
        moveAgent(&agents[index], matrix, currentTime);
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
void spawnAgents(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents, Position* hubs){
    matrixEmptyAgentIndex(matrix);
    
    // Assigns the values to the agents fields
    for(int index = 0; index < POPULATION; index++){
        // Finds a random empty position
        Position randomPosition = getRandomEmptyPosition(matrix);

        // Assigns starting position
        agents[index].position = randomPosition;
        matrix[randomPosition.x][randomPosition.y].agentIndex = index;
        agents[index].previousPosition = randomPosition;
        agents[index].home = randomPosition;

        agents[index].timeAtTargetArrival = -RESTING_TIME;
        agents[index].timesTargetReached = 0;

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
        agent->timesTargetReached++;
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


void runTransmissions(Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    Agent* agents,
    MitigationPolices* activePolices,
    int currentTime,
    int* hubInfectionCount
){
    // Iterates through the entire agent array
    for(int index = 0; index < POPULATION; index++){
        // Skip if the agent is not susceptible
        if(agents[index].state != SUSCEPTIBLE){
            continue;
        }

        // Skip agents who are home
        if(compareTwoPositions(agents[index].position, agents[index].home)){
            continue;
        }

        int infectedCount = matrix[agents[index].position.x][agents[index].position.y].infectedNeighborCount;

        if(getsInfected(infectedCount, activePolices)) {
            agents[index].state = INFECTED;
            agents[index].infectionTime = currentTime;
            if(matrix[agents[index].position.x][agents[index].position.y].hubIndex != EMPTY){
                *hubInfectionCount += 1;
            }
        }
    }
}

void setInfectedNeighborCount(
    Cell matrix[MATRIX_SIZE_X][MATRIX_SIZE_Y],
    const Agent* agents
){
    // Resets the infected neighbor matrix
    matrixResetInfectedNeighborCount(matrix);

    // Iterates through the entire agent array
    for(int index = 0; index < POPULATION; index++){
        if(agents[index].state != INFECTED){
            continue;
        }

        // If the agent is in quarantine and home, they should not be able to infect others
        if(compareTwoPositions(agents[index].position, agents[index].home)){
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
                
                // If the position is not in the same hub then skip it, so that infected agents only infects agents within the same hubs.
                if(matrix[neighborPosition.x][neighborPosition.y].hubIndex != matrix[agents[index].position.x][agents[index].position.y].hubIndex){
                    continue;
                }

                // Adds 1 for all neighbors
                matrix[neighborPosition.x][neighborPosition.y].infectedNeighborCount += 1;
            }
        }
    }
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
            // Removes agent from quarantine
            agents[index].isInQuarantine = False;
        }
        // Checks if infected agents should be sent to quarantine
        else if(agents[index].state == INFECTED && !agents[index].isInQuarantine){
            int timeInfected = currentTime - agents[index].infectionTime;
            if (timeInfected > QUARANTINE_DETECTION_TIME){
                // Sets the agent in quarantine
                agents[index].isInQuarantine = True;
                // Sends agent home
                agents[index].target = agents[index].home;
            }
        }
    }
}

void runVaccination(Agent* agents, const int currentTime, int* indexOfLastVaccinated) {
    // Checks if vaccinations should start yet or have ended
    if (currentTime <= VACCINATION_START || currentTime % TURNS_BETWEEN_VACCINATION > 0 || *indexOfLastVaccinated == -1) {
        return;
    }

    // Goes through all agents until VACCINATION_RATE is reached
    int agentIndex = *indexOfLastVaccinated + 1;
    for(int vaccinatedCount = 0; agentIndex < POPULATION && vaccinatedCount < VACCINATION_RATE; agentIndex++){
        if(agents[agentIndex].state == SUSCEPTIBLE){
            agents[agentIndex].state = VACCINATED;
            vaccinatedCount++;
            *indexOfLastVaccinated = agentIndex;
        }
    }
    // If the loop reached the end of the agents array, then set the index of last vaccinated to -1 to signal that vaccination has stopped
    if(agentIndex == POPULATION){
        *indexOfLastVaccinated = -1;
    }
}

// Checks the difference between this time step and last time step in amount of infected
int getNewInfectedAtTimestep(int* infectedCounts, int* recoveredCounts, int timestep) {
    int infectedCount = infectedCounts[timestep];
    int newRecovered = recoveredCounts[timestep] - recoveredCounts[timestep-1];
    int infectedCountLastRound = infectedCounts[timestep-1];
    return infectedCount + newRecovered - infectedCountLastRound;
}

// Caculate the basic repoduction number
double getEffectiveReproductionNumberAtTimestep(int* infectedCounts, int* recoveredCounts, int timestep) {
    int sumOfPreviousNewInfected = 0;
    int sumOfPreviousTotalInfected = 0;

    int timestepsToGoThrough = INFECTION_DURATION/5;
    int startingTimestep = timestep - timestepsToGoThrough;

    if(startingTimestep <= 0){
        return 0;
    }

    for(int currentTimestep = startingTimestep; currentTimestep <= timestep; currentTimestep++){
        int newInfected = getNewInfectedAtTimestep(infectedCounts, recoveredCounts, currentTimestep);
        sumOfPreviousNewInfected += newInfected;
        sumOfPreviousTotalInfected += infectedCounts[currentTimestep];
    }

    double averageNewInfections = (double) sumOfPreviousNewInfected / timestepsToGoThrough;
    double averageTotalInfected = (double) sumOfPreviousTotalInfected / timestepsToGoThrough;

    double reproductionNumber = averageNewInfections / averageTotalInfected * INFECTION_DURATION;
    return reproductionNumber;
}

int getInfectedPeak(int* infectedCounts, int currentTime){
    int max = 0;
    for(int index = 0; index <= currentTime; index++){
        if(infectedCounts[index] > max){
            max = infectedCounts[index];
        }
    }
    return max;
}

int getTimestepOfInfectionDecline(double* effectiveReproductionNumbers){
    int index = 0;
    while(effectiveReproductionNumbers[index] == 0 || effectiveReproductionNumbers[index] >= 1.0){
        index++;
    }
    return index;
}

#endif
