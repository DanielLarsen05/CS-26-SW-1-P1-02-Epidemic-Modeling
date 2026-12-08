#ifndef HUB_H
#define HUB_H
#include "defines.h"

void findSpacingBetweenElements(int size, int elementSize, int dimension, int* spacing, int* spacingRest);

void findCurrentSpacing(int position, int spacing, int spacingRest, int dimension, int* currentSpacing);

void spreadEvenly(Position position, int startIndex, int sizeX, int sizeY, int elementSizeX, int elementSizeY, int elementCount, void* array, void (*function)(Position, int, void*));

void setupAgentHub(Position spawnPosition, int index, void* agents);

void setHubStartPosition(Position startPosition, int index, void* hubs);

void distributeHubPositions(Agent* agents, Position* hubs);

void spawnHubs(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Agent* agents);

#endif