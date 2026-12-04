#ifndef HUB_C
#define HUB_C
#include "defines.h"
#include "matrix.h"
#include <math.h>
#include <stdio.h>

void findSpacing(int size, int elementSize, int dimension, int* spacing, int* spacingRest){
    // Spacing is calculated by getting the total amount of spacing and dividing that with the number of spacings we want
    // Spacing rest is how much spacing is left after the division and would need to be distributed later
    // If dimension is 1 we would like to center it by having 2 spacings one on each side of the element
    if(dimension == 1){
        *spacing = (size - elementSize * dimension) / (dimension + 1);
        *spacingRest = (size - elementSize * dimension) % (dimension + 1);
    // If dimension is above 1, we want dimension - 1 spacings between the elements
    } else{
        *spacing = (size - elementSize * dimension) / (dimension - 1);
        *spacingRest = (size - elementSize * dimension) % (dimension - 1);
    }
}

void findCurrentSpacing(int position, int spacing, int spacingRest, int dimension, int* currentSpacing){
    // If dimension is 1 we want just one spacing on each side, and therefore we don't change anything
    if(dimension == 1){
        *currentSpacing = spacing;
    }
    // As long as position is below or equal to the number of extra spacing we need to distribute, we add one spacing extra.
    else if(position <= spacingRest){
        *currentSpacing = (spacing + 1) * position;
    }
    // After that we can add the number of spacing from before and add the spacing without the extra + 1 spacing
    else{
        *currentSpacing = (spacing + 1) * spacingRest + spacing * (position - spacingRest);
    }
}

/* Will spread a certain number of elements with a certain size over an area with a certain size, starting from a certain position*/
void spreadEvenly(Position position, int startIndex, int sizeX, int sizeY, int elementSizeX, int elementSizeY, int elementCount, void* array, void (*function)(Position, int, void*)){
    /* Find the dimensions of our grid of elements by taking the square root of elementCount
       Example could be 3x3 for 9 elements */
    int dimensionX = (int) ceil(sqrt((double) elementCount));
    /* DimensionY will be how many rows of size dimensionX we can make from the number of total elements.
       Example could be that we have 5 elements total, so our dimensionX would be ceil(sqrt(5)) = 3
       then we see how many rows we can create from that with ceil(5/3) = 2 
       so the dimensions end up being 3x2 */
    int dimensionY = ceil((double) elementCount / dimensionX);
    // Find how many elements exists on the last row
    int elementRest = elementCount % dimensionX;
    // Initialize the spacing variables
    int spacingX = 0, spacingY = 0, spacingXRest = 0, spacingYRest = 0;
    // Find spacing
    findSpacing(sizeX, elementSizeX, dimensionX, &spacingX, &spacingXRest);
    findSpacing(sizeY, elementSizeY, dimensionY, &spacingY, &spacingYRest);
    // Initialize index which will be where in our array we are modifying values
    int index = startIndex;
    // Loop through all rows as long as we do not run out of elements
    for(int y = 0; index < elementCount + startIndex; y++){
        // Current spacing will be the total amount of spacing the element needs to apply to be placed in the correct spot
        int currentSpacingY;
        findCurrentSpacing(y, spacingY, spacingYRest, dimensionY, &currentSpacingY);
        // If there is a different amount of elements on the last row, change spacing according to this new number of elements
        if(elementRest > 0 && y == dimensionY - 1){
            findSpacing(sizeX, elementSizeX, elementRest, &spacingX, &spacingXRest);
        }
        // Loop through all columns as long as we do not run out of elements
        for(int x = 0; index < elementCount + startIndex && x < dimensionX; x++){
            // Current spacing for x
            int currentSpacingX;
            findCurrentSpacing(x, spacingX, spacingXRest, dimensionX, &currentSpacingX);
            // Calculate the actual correct position the element needs
            Position currentPosition;
            currentPosition.x = x * elementSizeX + currentSpacingX + position.x;
            currentPosition.y = y * elementSizeY + currentSpacingY + position.y;
            // Run the function on element with the current index
            function(currentPosition, index, array);
            index++;
        }
    }
}

// Sets up the hub to the Agent
void setupAgentHub(Position spawnPosition, int index, void* agents){
    Agent* agent = &((Agent*)agents)[index];
    HubPosition* hubPosition = &agent->hubPosition;
    hubPosition->position = spawnPosition;
    agent->target = spawnPosition;
}

// Creates a hub inside the hubs array
void spawnHub(Position spawnPosition, int index, void* hubs){
    Hub* hub = &((Hub*)hubs)[index];
    hub->index = index;
    hub->position = spawnPosition;
    hub->sizeX = HUB_SIZE_X;
    hub->sizeY = HUB_SIZE_Y;
}

// Spawns all hubs using the spreadEvenly() function and assigns agents to each hub using the spreadEvenly() function
void spawnHubs(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Hub* hubs, Agent* agents){
    // Find out how many agents should be included in each hub
    int agentsPerHub = POPULATION / HUB_COUNT;
    // Find out how many leftover agents there would be
    int agentsRest = POPULATION % HUB_COUNT;
    // Empty the hubMatrix
    emptyMatrix(hubMatrix);
    // Spawn hubs using spreadEvenly from position (0, 0)
    Position origin = {0, 0};
    spreadEvenly(origin, 0, MATRIX_SIZE_X, MATRIX_SIZE_Y, HUB_SIZE_X, HUB_SIZE_Y, HUB_COUNT, hubs, &spawnHub);
    // After all hubs have been created loop through them to setup hubMatrix and which agents should have which positions in which hubs
    for(int hubIndex = 0; hubIndex < HUB_COUNT; hubIndex++){
        // Get the current hub
        Hub* hub = &hubs[hubIndex];
        // Loop through all positions included in the hub
        Position currentPosition;
        for(currentPosition.x = hub->position.x; currentPosition.x < hub->position.x + hub->sizeX; currentPosition.x++){
            for(currentPosition.y = hub->position.y; currentPosition.y < hub->position.y + hub->sizeY; currentPosition.y++){
                // Set hubMatrix in the currentPosition to be equal to the current hubs index
                hubMatrix[currentPosition.x][currentPosition.y] = hub->index;
            }
        }
        // Find out which agent we should have reached and how many to add to the currentHub
        int currentAgentIndex;
        int agentCount = agentsPerHub;
        // All hubs with an index below agentsRest should include an extra agent to distribute the leftover agents
        if(hubIndex < agentsRest){
            currentAgentIndex = (agentsPerHub+1) * hubIndex;
            agentCount += 1;
        }
        else{
            currentAgentIndex = (agentsPerHub+1) * agentsRest + agentsPerHub * (hubIndex - agentsRest);
        }
        // Setup agents hub positions with spreadEvenly()
        spreadEvenly(hub->position, currentAgentIndex, hub->sizeX, hub->sizeY, 1, 1, agentCount, agents, &setupAgentHub);
        // Finally set the agents hub to the currentHub
        for(int agentIndex = currentAgentIndex; agentIndex < currentAgentIndex + agentCount; agentIndex++){
            Agent* agent = &agents[agentIndex];
            agent->hubPosition.hub = hub;
        }
    }
}

#endif