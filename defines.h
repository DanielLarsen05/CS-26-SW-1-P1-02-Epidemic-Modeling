#ifndef DEFINES_H
#define DEFINES_H
// For better readability and easier management of the code, we have added true and false to define variables
#define True 1
#define False 0
#define EMPTY -1
#define TIMESTEP 1

// Setup simulation
#define POPULATION 3600
#define MATRIX_SIZE_X 104
#define MATRIX_SIZE_Y 104
    // Hubs
    #define HUB_COUNT 144
    #define HUB_SIZE_X 5
    #define HUB_SIZE_Y 5
    #define RESTING_TIME 500 // The amount of time agents will use to rest once they reach their target
#define TRANSMISSION_RISK_PERCENT 0.02
#define TRANSMISSION_RISK_MASK_PERCENT 0.01
#define INFECTION_DURATION (500+RESTING_TIME)*6
#define START_INFECTED_COUNT POPULATION/20
#define MAX_SIMULATION_TIMESTEPS 100000

// Printing
#define VISUAL_MODE False
#define PRINT_DELAY 0.0

// Mitigation policies
#define VACCINATION_START INFECTION_DURATION/2 // the timestep where agents get vaccinated
#define VACCINATION_RATE 1 // how many that can get vaccinated per timestep
#define TURNS_BETWEEN_VACCINATION 3
#define QUARANTINE_DETECTION_TIME (500+RESTING_TIME)*2 //how long the agents has before they get sent to quarantine.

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
