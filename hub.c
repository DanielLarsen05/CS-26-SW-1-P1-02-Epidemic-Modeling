#ifndef HUB_C
#define HUB_C
#include "defines.h"
#include "matrix.h"
#include <math.h>
#include <stdio.h>

void spreadEvenly(Position position, int startIndex, int sizeX, int sizeY, int elementSizeX, int elementSizeY, int elementCount, void* array, void (*function)(Position, int, void*)){
    int dimensionX = (int) ceil(sqrt((double) elementCount));
    int dimensionY = ceil((double) elementCount / dimensionX);
    int elementRest = elementCount % dimensionX;
    int spacingX = 0, spacingY = 0, spacingXRest = 0, spacingYRest = 0;
    if(dimensionX > 1){
        spacingX = (sizeX - elementSizeX * dimensionX) / (dimensionX - 1);
        spacingXRest = (sizeX - elementSizeX * dimensionX) % (dimensionX - 1);
    } else{
        spacingX = (sizeX - elementSizeX * dimensionX) / (dimensionX + 1);
        spacingXRest = (sizeX - elementSizeX * dimensionX) % (dimensionX + 1);
    }
    if(dimensionY > 1){
        spacingY = (sizeY - elementSizeY * dimensionY) / (dimensionY - 1);
        spacingYRest = (sizeY - elementSizeY * dimensionY) % (dimensionY - 1);
    } else{
        spacingY = (sizeY - elementSizeY * dimensionY) / (dimensionY + 1);
        spacingYRest = (sizeY - elementSizeY * dimensionY) % (dimensionY + 1);
    }
    int index = startIndex;
    int y = 0;
    while(index < elementCount + startIndex){
        int x = 0;
        int currentSpacingY;
        if(dimensionY == 1){
            currentSpacingY = spacingY;
        }
        else if(y <= spacingYRest){
            currentSpacingY = (spacingY + 1) * y;
        } else{
            currentSpacingY = (spacingY + 1) * spacingYRest + spacingY * (y - spacingYRest);
        }
        if(elementRest > 1 && y == dimensionY - 1){
            dimensionX = elementRest;
            spacingX = (sizeX - elementSizeX * dimensionX) / (dimensionX - 1);
            spacingXRest = (sizeX - elementSizeX * dimensionX) % (dimensionX - 1);
        } else if(elementRest == 1 && y == dimensionY - 1){
            dimensionX = elementRest;
            spacingX = (sizeX - elementSizeX * dimensionX) / (dimensionX + 1);
            spacingXRest = (sizeX - elementSizeX * dimensionX) % (dimensionX + 1);
        }
        while(index < elementCount + startIndex && x < dimensionX){
            int currentSpacingX;
            if(dimensionX == 1){
                currentSpacingX = spacingX;
            }
            else if(x <= spacingXRest){
                currentSpacingX = (spacingX + 1) * x;
            } else{
                currentSpacingX = (spacingX + 1) * spacingXRest + spacingX * (x - spacingXRest);
            }
            Position currentPosition;
            currentPosition.x = x * elementSizeX + currentSpacingX + position.x;
            currentPosition.y = y * elementSizeY + currentSpacingY + position.y;
            function(currentPosition, index, array);
            x++;
            index++;
        }
        y++;
    }
}

void setupAgentHub(Position spawnPosition, int index, void* agents){
    Agent* agent = &((Agent*)agents)[index];
    HubPosition* hubPosition = &agent->hubPosition;
    hubPosition->position = spawnPosition;
    agent->target = spawnPosition;
}

void spawnHub(Position spawnPosition, int index, void* hubs){
    Hub* hub = &((Hub*)hubs)[index];
    hub->index = index;
    hub->position = spawnPosition;
    hub->sizeX = HUB_SIZE_X;
    hub->sizeY = HUB_SIZE_Y;
}

void spawnHubs(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Hub* hubs, Agent* agents){
    int agentsPerHub = POPULATION / HUB_COUNT;
    int agentsRest = POPULATION % HUB_COUNT;
    emptyMatrix(hubMatrix);
    Position origin = {0, 0};
    spreadEvenly(origin, 0, MATRIX_SIZE_X, MATRIX_SIZE_Y, HUB_SIZE_X, HUB_SIZE_Y, HUB_COUNT, hubs, &spawnHub);
    for(int hubIndex = 0; hubIndex < HUB_COUNT; hubIndex++){
        Hub* hub = &hubs[hubIndex];
        Position currentPosition;
        for(currentPosition.x = hub->position.x; currentPosition.x < hub->position.x + hub->sizeX; currentPosition.x++){
            for(currentPosition.y = hub->position.y; currentPosition.y < hub->position.y + hub->sizeY; currentPosition.y++){
                hubMatrix[currentPosition.x][currentPosition.y] = hub->index;
            }
        }
        int currentAgentIndex;
        int agentCount = agentsPerHub;
        if(hubIndex < agentsRest){
            currentAgentIndex = (agentsPerHub+1) * hubIndex;
            agentCount += 1;
        }
        else{
            currentAgentIndex = (agentsPerHub+1) * agentsRest + agentsPerHub * (hubIndex - agentsRest);
        }
        spreadEvenly(hub->position, currentAgentIndex, hub->sizeX, hub->sizeY, 1, 1, agentCount, agents, &setupAgentHub);
        for(int agentIndex = currentAgentIndex; agentIndex < currentAgentIndex + agentCount; agentIndex++){
            Agent* agent = &agents[agentIndex];
            agent->hubPosition.hub = hub;
        }
    }
}

#endif