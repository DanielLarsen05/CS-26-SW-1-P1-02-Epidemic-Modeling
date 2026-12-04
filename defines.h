#ifndef DEFINES_H
#define DEFINES_H
// For better readability and easier management of the code, we have added true and false to define variables
#define True 1
#define False 0
#define EMPTY -1
#define TIMESTEP 1

// Setup simulation
#define POPULATION 80
#define MATRIX_SIZE_X 19
#define MATRIX_SIZE_Y 19
// Hubs
    #define HUB_COUNT 20
    #define HUB_SIZE_X 2
    #define HUB_SIZE_Y 2
    #define RESTING_TIME 3 // The amount of time agents will use to rest once they reach their target
#define TRANSMISSION_RISK_PERCENT 10
#define TRANSMISSION_RISK_MASK_PERCENT 2
#define INFECTION_DURATION 100
#define MAX_SIMULATION_TIMESTEPS 1000

// Printing
#define VISUAL_MODE True
#define PRINT_DELAY 0.0

// Mitigation policies
#define MASKS_ACTIVE False
#define VACCINES_ACTIVE False
#define QUARANTINE_ACTIVE False
#define VACCINATION_START 10 // the timestep where agents get vaccinated
#define VACCINATION_RATE 2 // how many that can get vaccinated per timestep
#define QUARANTINE_DETECTION_TIME 4 //how long the agents has before they get sent to quarantine.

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
    Position position;
    int sizeX;
    int sizeY;
    int index;
} Hub;

typedef struct {
    Position position;
    Hub* hub;
} HubPosition;

typedef struct {
    // Is used as a true/false variable
    int isInQuarantine;
} MitigationPolicies;

typedef struct {
    State state;
    MitigationPolicies activeMitigationPolicies;
    int infectionTime;
    int timeAtTargetArrival;
    Position position;
    HubPosition hubPosition;
    Position home;
    Position target;
} Agent;

#endif
