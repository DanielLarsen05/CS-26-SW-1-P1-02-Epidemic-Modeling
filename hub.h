#ifndef HUB_H
#define HUB_H
#include "defines.h"

void spreadEvenly(Position position, int startIndex, int sizeX, int sizeY, int elementSizeX, int elementSizeY, int elementCount, void* array, void (*function)(Position, int, void*));

void setupAgentHub(Position spawnPosition, int index, void* agents);

void spawnHub(Position spawnPosition, int index, void* hubs);

void spawnHubs(int hubMatrix[MATRIX_SIZE_X][MATRIX_SIZE_Y], Hub* hubs, Agent* agents);

#endif