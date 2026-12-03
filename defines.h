#ifndef DEFINES_H
#define DEFINES_H
// for at lave coden mere læsebar og nemmere at holde styr på har vi lavet true and flase til definet variabler
#define True 1
#define False 0
#define EMPTY -1
#define TIMESTEP 1

// Setup simulation
#define POPULATION 81
#define MATRIX_SIZE_X 19
#define MATRIX_SIZE_Y 19
#define HUB_COUNT 9
#define HUB_SIZE_X 5
#define HUB_SIZE_Y 5
#define TRANSMISSION_RISK_PERCENT 10
#define TRANSMISSION_RISK_MASK_PERCENT 2
#define INFECTION_DURATION 10
#define MAX_SIMULATION_TIMESTEPS 1000
#define RESTING_TIME 3 // The amount of time agents will use to rest once they reach their target
#define VACCINATION_START 10 // the timestep where agents get vaccinated
#define VACCINATION_RATE 2 // how many that can get vaccinated per timestep
#define QUARANTINE_DETECTION_TIME 4 //how long the agents has before they get sent to quarantine.


// Printing
#define VISUAL_MODE True
#define PRINT_DELAY 0.0

// Mitigation policies
#define MASKS_ACTIVE False
#define VACCINES_ACTIVE False
#define QUARANTINE_ACTIVE False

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
    int isInQuarantine; // is used as a true/false variable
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
