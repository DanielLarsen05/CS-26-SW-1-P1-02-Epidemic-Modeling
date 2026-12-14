#ifndef DEFINES_H
#define DEFINES_H
// For better readability and easier management of the code, we have added true and false to define variables
#define True 1
#define False 0
#define EMPTY -1
#define TIMESTEP 1

// Setup simulation
#define POPULATION 100
#define MATRIX_SIZE_X 20
#define MATRIX_SIZE_Y 20
    // Hubs
    #define HUB_COUNT 10
    #define HUB_SIZE_X 4
    #define HUB_SIZE_Y 4
    #define RESTING_TIME 3 // The amount of time agents will use to rest once they reach their target
#define TRANSMISSION_RISK_PERCENT 0.1
#define TRANSMISSION_RISK_MASK_PERCENT 0.05
#define INFECTION_DURATION 500
#define START_INFECTED_COUNT 10
#define MAX_SIMULATION_TIMESTEPS 100000

// Printing
#define VISUAL_MODE False
#define PRINT_DELAY 0.0

// Mitigation policies
#define VACCINATION_START 10 // the timestep where agents get vaccinated
#define VACCINATION_RATE 2 // how many that can get vaccinated per timestep
#define QUARANTINE_DETECTION_TIME 4 //how long the agents has before they get sent to quarantine.

typedef struct {
    int masksActive;
    int vaccinesActive;
    int quarantineActive;
} MitigationPolices;

typedef enum {
    SUSCEPTIBLE,
    INFECTED,
    RECOVERED,
    VACCINATED
} State;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    State state;
    int infectionTime;
    int timeAtTargetArrival;
    Position position;
    Position previousPosition;
    Position hubPosition;
    int hubIndex;
    Position home;
    Position target;
    int isInQuarantine;
    int timesTargetReached;
} Agent;

typedef struct {
    int agentIndex;
    int infectedNeighborCount;
    int hubIndex;
} Cell;

#endif
