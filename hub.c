#ifndef HUB_C
#define HUB_C
#include "defines.h"
#include "matrix.h"
#include <math.h>
#include <stdio.h>

void findSpacingBetweenElements(int size, int elementSize, int dimension, int* spacing, int* spacingRest){
    // Spacing is calculated by getting the total amount of spacing and dividing that with the number of spacings we want
    // Spacing rest is how much spacing is left after the division and would need to be distributed later

    // If dimension is 1 we would like to center it by having 2 spacings one on each side of the element
    if(dimension == 1){
        *spacing = (size - elementSize * dimension) / 2;
        *spacingRest = (size - elementSize * dimension) % 2;

        // If dimension is above 1, we want dimension - 1 spacings between the elements
    } else{
        *spacing = (size - elementSize * dimension) / (dimension - 1);
        *spacingRest = (size - elementSize * dimension) % (dimension - 1);
    }
}


/* Will spread a certain number of elements with a certain size over an area with a certain size, starting from a certain position*/
void spreadEvenly(
    Position startPosition,
    int startIndex,
    int areaWidth,
    int areaHeight,
    int elementWidth,
    int elementHeight,
    int elementCount,
    void* array,
    void (*function)(Position, int, void*)
){
    // Calculate amount of elements per row and per column
    int elementsPerRow = (int) ceil(sqrt((double) elementCount));
    int elementsPerColumn = ceil((double) elementCount / elementsPerRow);

    // Find how many elements exists on the last row based on the rest
    int elementsOnLastRow = elementCount % elementsPerRow;


    int columnSpacing, rowSpacing, columnSpacingRest, rowSpacingRest;
    // Find spacing
    findSpacingBetweenElements(areaWidth, elementWidth, elementsPerRow, &columnSpacing, &columnSpacingRest);
    findSpacingBetweenElements(areaHeight, elementHeight, elementsPerColumn, &rowSpacing, &rowSpacingRest);
    // Initialize index which will be where in our array we are modifying values
    int indexElement = startIndex;
    // Loop through all rows as long as we do not run out of elements


    int sumOfPreviousRowSpacing = 0;
    if (elementsPerColumn == 1) {
        sumOfPreviousRowSpacing = rowSpacing;
    }

    int sumOfPreviousColumnSpacing = 0;
    if (elementsPerRow == 1) {
        sumOfPreviousColumnSpacing = columnSpacing;
    }

    // Loop through rows of elements then columns
    for(int row = 0; indexElement < elementCount + startIndex; row++){

        sumOfPreviousColumnSpacing = 0;

        // If there is a different amount of elements on the last row, change spacing according to this new number of elements
        if(elementsOnLastRow > 0 && row == elementsPerColumn - 1){
            findSpacingBetweenElements(areaWidth, elementWidth, elementsOnLastRow, &columnSpacing, &columnSpacingRest);
            if (elementsOnLastRow == 1) {
                sumOfPreviousColumnSpacing = columnSpacing;
            }
        }

        // Loop through all elements inside of row
        for(int column = 0; indexElement < elementCount + startIndex && column < elementsPerRow; column++){

            // Calculate the start position of an element
            // Agents starts from their hubs start position
            // Hubs starts from position (0,0)
            Position elementStartPosition;
            elementStartPosition.x = (column * elementWidth) + sumOfPreviousColumnSpacing + startPosition.x;
            elementStartPosition.y = (row * elementHeight) + sumOfPreviousRowSpacing + startPosition.y;
            // Run the function on element with the current index
            function(elementStartPosition, indexElement, array);
            indexElement++;

            // Calculate if next hub needs 1 extra spacing
            if (column < columnSpacingRest) {
                sumOfPreviousColumnSpacing = sumOfPreviousColumnSpacing + columnSpacing + 1;
            }
            else {
                sumOfPreviousColumnSpacing = sumOfPreviousColumnSpacing + columnSpacing;
            }
        }

        if (row < rowSpacingRest) {
            sumOfPreviousRowSpacing = sumOfPreviousRowSpacing + rowSpacing + 1;
        }
        else {
            sumOfPreviousRowSpacing = sumOfPreviousRowSpacing + rowSpacing;
        }
    }
}

// Assigns a hub to an agent
void setupAgentHub(Position hubPosition, int index, void* agents){
    Agent* agent = &((Agent*)agents)[index];
    agent->hubPosition = hubPosition;
    agent->target = hubPosition;
}

// Creates a hub inside the hubs array
void setHubStartPosition(Position startPosition, int index, void* hubs){
    Position* hub = &((Position*)hubs)[index];
    *hub = startPosition;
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

// Spawns all hubs using the spreadEvenly() function and assigns agents to each hub using the spreadEvenly() function
void spawnHubs(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents){

    // Initialize the hubMatrix by setting all elements to EMPTY
    emptyMatrix(hubMatrix);

    Position hubs[HUB_COUNT];
    // Setup start positions for hubs starting from position (0, 0)
    Position origin = {0, 0};
    int startIndex = 0;
    spreadEvenly(
        origin,
        startIndex,
        MATRIX_SIZE_X,
        MATRIX_SIZE_Y,
        HUB_SIZE_X,
        HUB_SIZE_Y,
        HUB_COUNT,
        hubs,
        &setHubStartPosition
    );

    // After all hubs have been created loop through them to setup hubMatrix
    for(int hubIndex = 0; hubIndex < HUB_COUNT; hubIndex++){

        // Get the current hub
        Position hubStartPosition = hubs[hubIndex];
        Position hubEndPosition;
        hubEndPosition.x = hubStartPosition.x + HUB_SIZE_X;
        hubEndPosition.y = hubStartPosition.y + HUB_SIZE_Y;

        // Write hubIndexes into the hubMatrix
        Position currentPositionInHub;
        for(currentPositionInHub.x = hubStartPosition.x; currentPositionInHub.x < hubEndPosition.x; currentPositionInHub.x++){
            for(currentPositionInHub.y = hubStartPosition.y; currentPositionInHub.y < hubEndPosition.y; currentPositionInHub.y++){

                // Set hubMatrix in the currentPosition to be equal to the current hubs index
                hubMatrix[currentPositionInHub.x][currentPositionInHub.y] = hubIndex;
            }
        }
    }
    distributeHubPositions(agents, hubs);
}

#endif