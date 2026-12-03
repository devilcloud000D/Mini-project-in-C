#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define MAX_LOCATIONS 8
#define MAX_STATIONS 3
#define MAX_HOSPITALS 3
#define INF 999999
#define INCIDENT_FILE "fire_incidents.dat"

/* =========================================================
   FIREGUARD
   Fire Emergency Response & Rescue Management System
   ========================================================= */

/* ---------------- ENUMS ---------------- */

typedef enum
{
    HOUSE = 1,
    APARTMENT,
    SCHOOL_COLLEGE,
    HOSPITAL_BUILDING,
    FACTORY,
    FOREST,
    COMMERCIAL
} BuildingType;

typedef enum
{
    ELECTRICAL = 1,
    GAS_FIRE,
    CHEMICAL,
    GENERAL_FIRE,
    FOREST_FIRE,
    VEHICLE_FIRE
} FireType;

typedef enum
{
    RECEIVED = 1,
    DISPATCHED,
    ARRIVED,
    RESCUE_STARTED,
    CONTROLLED,
    CLOSED
} IncidentStatus;


/* ---------------- STRUCTURES ---------------- */

typedef struct
{
    int id;
    char name[50];

} Location;

typedef struct
{
    int id;
    char name[60];
    int locationIndex;

    int totalEngines;
    int availableEngines;

    int totalFirefighters;
    int availableFirefighters;

} FireStation;

typedef struct
{
    int id;
    char name[60];
    int locationIndex;

    int totalBeds;
    int availableBeds;

} Hospital;

typedef struct
{
    int incidentID;

    char locationName[60];
    int locationIndex;

    int buildingType;
    int fireType;
    int fireLevel;

    int peopleTrapped;
    int injuredPeople;

    int riskScore;

    int enginesRequired;
    int firefightersRequired;
    int ambulancesRequired;
    int waterTankersRequired;

    int selectedStation;
    int selectedHospital;

    float stationDistance;
    float hospitalDistance;

    float fireEngineETA;
    float ambulanceETA;

    int status;

} Incident;


/* =========================================================
                     GLOBAL DATA
   ========================================================= */

Location locations[MAX_LOCATIONS] =
{
    {0, "Central Area"},
    {1, "North Zone"},
    {2, "South Zone"},
    {3, "East Zone"},
    {4, "West Zone"},
    {5, "Industrial Area"},
    {6, "University Area"},
    {7, "Residential Area"}
};


/*
   Graph represents road distances in KM.

   0 means no direct road.
*/

int graph[MAX_LOCATIONS][MAX_LOCATIONS] =
{
    {0, 4, 6, 0, 7, 0, 0, 0},
    {4, 0, 3, 5, 0, 0, 0, 0},
    {6, 3, 0, 2, 0, 6, 0, 0},
    {0, 5, 2, 0, 4, 0, 5, 0},
    {7, 0, 0, 4, 0, 3, 0, 6},
    {0, 0, 6, 0, 3, 0, 4, 0},
    {0, 0, 0, 5, 0, 4, 0, 3},
    {0, 0, 0, 0, 6, 0, 3, 0}
};


FireStation stations[MAX_STATIONS] =
{
    {
        101,
        "Central Fire Station",
        0,
        5,
        5,
        25,
        25
    },

    {
        102,
        "Industrial Fire Station",
        5,
        4,
        4,
        20,
        20
    },

    {
        103,
        "North Fire Station",
        1,
        3,
        3,
        15,
        15
    }
};


Hospital hospitals[MAX_HOSPITALS] =
{
    {
        201,
        "City General Hospital",
        3,
        30,
        30
    },

    {
        202,
        "Central Emergency Hospital",
        0,
        20,
        20
    },

    {
        203,
        "University Medical Centre",
        6,
        15,
        15
    }
};


/* =========================================================
                    FUNCTION PROTOTYPES
   ========================================================= */

void showMainMenu(void);

void displayLocations(void);

int getValidInteger(int min, int max);

void reportEmergency(void);

int calculateRisk(
    int fireLevel,
    int people,
    int buildingType,
    int fireType
);

void calculateResources(Incident *incident);

void dijkstra(
    int source,
    int distances[MAX_LOCATIONS]
);

int findNearestFireStation(
    int location,
    int enginesNeeded,
    int firefightersNeeded,
    int *distance
);

int findNearestHospital(
    int location,
    int *distance
);

void dispatchResources(Incident *incident);

void allocateHospitalBeds(Incident *incident);

float calculateETA(
    float distance,
    float speed
);

void printEmergencyReport(Incident incident);

void saveIncident(Incident incident);

void viewIncidentHistory(void);

void searchIncident(void);

void updateIncidentStatus(void);

void showFireStations(void);

void showHospitals(void);

void showRoadNetwork(void);

void blockRoad(void);

void showStatistics(void);

const char *getBuildingName(int type);

const char *getFireTypeName(int type);

const char *getStatusName(int status);


/* =========================================================
                       MAIN PROGRAM
   ========================================================= */

int main(void)
{
    int choice;

    while (1)
    {
        showMainMenu();

        printf("\nEnter your choice: ");
        choice = getValidInteger(0, 9);

        switch (choice)
        {
            case 1:
                reportEmergency();
                break;

            case 2:
                viewIncidentHistory();
                break;

            case 3:
                searchIncident();
                break;

            case 4:
                updateIncidentStatus();
                break;

            case 5:
                showFireStations();
                break;

            case 6:
                showHospitals();
                break;

            case 7:
                showRoadNetwork();
                break;

            case 8:
                blockRoad();
                break;

            case 9:
                showStatistics();
                break;

            case 0:

                printf("\n========================================\n");
                printf("        FIREGUARD SYSTEM CLOSED\n");
                printf("========================================\n");

                return 0;
        }
    }
}


/* =========================================================
                        MAIN MENU
   ========================================================= */

void showMainMenu(void)
{
    printf("\n\n");
    printf("====================================================\n");
    printf("                 FIREGUARD SYSTEM\n");
    printf("     Fire Emergency Response & Rescue System\n");
    printf("====================================================\n");

    printf("1. Report New Fire Emergency\n");
    printf("2. View Incident History\n");
    printf("3. Search Incident\n");
    printf("4. Update Incident Status\n");
    printf("5. View Fire Stations\n");
    printf("6. View Hospitals\n");
    printf("7. View Road Network\n");
    printf("8. Block / Unblock Road\n");
    printf("9. View Statistics\n");
    printf("0. Exit\n");

    printf("====================================================\n");
}


/* =========================================================
                     INPUT VALIDATION
   ========================================================= */

int getValidInteger(int min, int max)
{
    int number;
    char ch;

    while (1)
    {
        if (scanf("%d", &number) == 1)
        {
            if (number >= min && number <= max)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);

                return number;
            }
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Invalid input. Enter between %d and %d: ",
               min,
               max);
    }
}


/* =========================================================
                     DISPLAY LOCATIONS
   ========================================================= */

void displayLocations(void)
{
    int i;

    printf("\nAVAILABLE LOCATIONS\n");
    printf("----------------------------------------\n");

    for (i = 0; i < MAX_LOCATIONS; i++)
    {
        printf("%d. %s\n",
               i + 1,
               locations[i].name);
    }

    printf("----------------------------------------\n");
}


/* =========================================================
                    REPORT EMERGENCY
   ========================================================= */

void reportEmergency(void)
{
    Incident incident;

    int locationChoice;

    memset(&incident, 0, sizeof(Incident));

    /*
       Generate a simple incident ID
       using current time.
    */

    incident.incidentID =
        (int)(time(NULL) % 900000) + 100000;


    printf("\n\n");
    printf("====================================================\n");
    printf("              NEW FIRE EMERGENCY\n");
    printf("====================================================\n");


    /* LOCATION */

    displayLocations();

    printf("Select fire location: ");

    locationChoice =
        getValidInteger(1, MAX_LOCATIONS);

    incident.locationIndex =
        locationChoice - 1;

    strcpy(
        incident.locationName,
        locations[incident.locationIndex].name
    );


    /* BUILDING TYPE */

    printf("\nLOCATION / BUILDING TYPE\n");

    printf("1. House\n");
    printf("2. Apartment\n");
    printf("3. School / College\n");
    printf("4. Hospital\n");
    printf("5. Factory\n");
    printf("6. Forest\n");
    printf("7. Commercial Building\n");

    printf("Select: ");

    incident.buildingType =
        getValidInteger(1, 7);


    /* FIRE TYPE */

    printf("\nTYPE OF FIRE\n");

    printf("1. Electrical Fire\n");
    printf("2. Gas Fire\n");
    printf("3. Chemical Fire\n");
    printf("4. General Fire\n");
    printf("5. Forest Fire\n");
    printf("6. Vehicle Fire\n");

    printf("Select: ");

    incident.fireType =
        getValidInteger(1, 6);


    /* FIRE LEVEL */

    printf("\nFIRE LEVEL\n");

    printf("1. Low\n");
    printf("2. Moderate\n");
    printf("3. High\n");
    printf("4. Critical\n");

    printf("Select: ");

    incident.fireLevel =
        getValidInteger(1, 4);


    /* PEOPLE */

    printf("\nNumber of people trapped (0-500): ");

    incident.peopleTrapped =
        getValidInteger(0, 500);


    printf("Estimated injured people (0-500): ");

    incident.injuredPeople =
        getValidInteger(0, 500);


    /*
       Calculate risk.
    */

    incident.riskScore =
        calculateRisk(
            incident.fireLevel,
            incident.peopleTrapped,
            incident.buildingType,
            incident.fireType
        );


    /*
       Calculate required resources.
    */

    calculateResources(&incident);


    /*
       Initial status.
    */

    incident.status = RECEIVED;


    /*
       Find and dispatch fire station.
    */

    dispatchResources(&incident);


    /*
       Find hospitals and allocate victims.
    */

    allocateHospitalBeds(&incident);


    /*
       Print final emergency report.
    */

    printEmergencyReport(incident);


    /*
       Save to binary file.
    */

    saveIncident(incident);
}


/* =========================================================
                     RISK CALCULATION
   ========================================================= */

int calculateRisk(
    int fireLevel,
    int people,
    int buildingType,
    int fireType
)
{
    int score = 0;

    /*
       Fire level contributes maximum 20 points.
    */

    score += fireLevel * 5;


    /*
       Number of trapped people.
    */

    if (people == 0)
    {
        score += 0;
    }
    else if (people <= 5)
    {
        score += 3;
    }
    else if (people <= 10)
    {
        score += 6;
    }
    else if (people <= 20)
    {
        score += 8;
    }
    else
    {
        score += 10;
    }


    /*
       Sensitive building types.
    */

    if (buildingType == HOSPITAL_BUILDING)
    {
        score += 8;
    }
    else if (buildingType == SCHOOL_COLLEGE)
    {
        score += 6;
    }
    else if (buildingType == FACTORY)
    {
        score += 5;
    }
    else if (buildingType == APARTMENT)
    {
        score += 4;
    }
    else
    {
        score += 2;
    }


    /*
       Dangerous fire types.
    */

    if (fireType == CHEMICAL)
    {
        score += 10;
    }
    else if (fireType == GAS_FIRE)
    {
        score += 8;
    }
    else if (fireType == ELECTRICAL)
    {
        score += 6;
    }
    else
    {
        score += 4;
    }


    /*
       Maximum score = 50.
    */

    if (score > 50)
    {
        score = 50;
    }

    return score;
}


/* =========================================================
                  RESOURCE CALCULATION
   ========================================================= */

void calculateResources(Incident *incident)
{
    /*
       Base resources according to fire level.
    */

    switch (incident->fireLevel)
    {
        case 1:

            incident->enginesRequired = 1;
            incident->firefightersRequired = 4;
            incident->waterTankersRequired = 1;

            break;


        case 2:

            incident->enginesRequired = 2;
            incident->firefightersRequired = 8;
            incident->waterTankersRequired = 1;

            break;


        case 3:

            incident->enginesRequired = 3;
            incident->firefightersRequired = 12;
            incident->waterTankersRequired = 2;

            break;


        case 4:

            incident->enginesRequired = 4;
            incident->firefightersRequired = 16;
            incident->waterTankersRequired = 2;

            break;
    }


    /*
       Additional engine for large number
       of trapped people.
    */

    if (incident->peopleTrapped > 20)
    {
        incident->enginesRequired++;
        incident->firefightersRequired += 4;
    }


    /*
       Chemical / gas fire requires
       additional response.
    */

    if (incident->fireType == CHEMICAL ||
        incident->fireType == GAS_FIRE)
    {
        incident->enginesRequired++;
        incident->firefightersRequired += 4;
    }


    /*
       Ambulance calculation.

       Assume one ambulance can transport
       approximately 3 patients for this
       academic simulation.
    */

    if (incident->injuredPeople == 0)
    {
        incident->ambulancesRequired = 1;
    }
    else
    {
        incident->ambulancesRequired =
            (incident->injuredPeople + 2) / 3;
    }
}


/* =========================================================
                      DIJKSTRA
   ========================================================= */

void dijkstra(
    int source,
    int distances[MAX_LOCATIONS]
)
{
    int visited[MAX_LOCATIONS];

    int i;
    int count;
    int min;
    int u;
    int v;


    for (i = 0; i < MAX_LOCATIONS; i++)
    {
        distances[i] = INF;
        visited[i] = 0;
    }


    distances[source] = 0;


    for (count = 0;
         count < MAX_LOCATIONS - 1;
         count++)
    {
        min = INF;
        u = -1;


        /*
           Find nearest unvisited node.
        */

        for (i = 0; i < MAX_LOCATIONS; i++)
        {
            if (!visited[i] &&
                distances[i] < min)
            {
                min = distances[i];
                u = i;
            }
        }


        if (u == -1)
        {
            break;
        }


        visited[u] = 1;


        /*
           Update neighbouring nodes.
        */

        for (v = 0; v < MAX_LOCATIONS; v++)
        {
            if (!visited[v] &&
                graph[u][v] > 0 &&
                distances[u] != INF &&
                distances[u] + graph[u][v]
                    < distances[v])
            {
                distances[v] =
                    distances[u]
                    + graph[u][v];
            }
        }
    }
}


/* =========================================================
                 FIND NEAREST FIRE STATION
   ========================================================= */

int findNearestFireStation(
    int location,
    int enginesNeeded,
    int firefightersNeeded,
    int *distance
)
{
    int distances[MAX_LOCATIONS];

    int i;

    int bestStation = -1;
    int bestDistance = INF;


    dijkstra(location, distances);


    for (i = 0; i < MAX_STATIONS; i++)
    {
        /*
           Station must have enough resources.
        */

        if (stations[i].availableEngines
                >= enginesNeeded &&
            stations[i].availableFirefighters
                >= firefightersNeeded)
        {
            int stationDistance =
                distances[
                    stations[i].locationIndex
                ];


            if (stationDistance < bestDistance)
            {
                bestDistance =
                    stationDistance;

                bestStation = i;
            }
        }
    }


    if (bestStation != -1)
    {
        *distance = bestDistance;
    }

    return bestStation;
}


/* =========================================================
                   FIND NEAREST HOSPITAL
   ========================================================= */

int findNearestHospital(
    int location,
    int *distance
)
{
    int distances[MAX_LOCATIONS];

    int bestHospital = -1;
    int bestDistance = INF;

    int i;


    dijkstra(location, distances);


    for (i = 0; i < MAX_HOSPITALS; i++)
    {
        if (hospitals[i].availableBeds > 0)
        {
            int hospitalDistance =
                distances[
                    hospitals[i].locationIndex
                ];


            if (hospitalDistance < bestDistance)
            {
                bestDistance =
                    hospitalDistance;

                bestHospital = i;
            }
        }
    }


    if (bestHospital != -1)
    {
        *distance = bestDistance;
    }


    return bestHospital;
}


/* =========================================================
                   DISPATCH FIRE RESOURCES
   ========================================================= */

void dispatchResources(Incident *incident)
{
    int distance;

    int stationIndex;


    printf("\n====================================================\n");
    printf("           SEARCHING FIRE STATIONS\n");
    printf("====================================================\n");


    stationIndex =
        findNearestFireStation(
            incident->locationIndex,
            incident->enginesRequired,
            incident->firefightersRequired,
            &distance
        );


    if (stationIndex == -1)
    {
        printf("\nWARNING:\n");
        printf("No single fire station has enough resources.\n");

        /*
           For the first version we simply report this.
           A future extension can combine resources
           from multiple stations.
        */

        incident->selectedStation = -1;
        incident->stationDistance = -1;

        return;
    }


    incident->selectedStation =
        stationIndex;

    incident->stationDistance =
        (float)distance;


    /*
       Deduct resources from station.
    */

    stations[stationIndex].availableEngines
        -= incident->enginesRequired;

    stations[stationIndex].availableFirefighters
        -= incident->firefightersRequired;


    /*
       Calculate ETA.

       Assume fire engine average speed
       = 40 km/h.
    */

    incident->fireEngineETA =
        calculateETA(
            incident->stationDistance,
            40.0
        );


    incident->status = DISPATCHED;


    printf("\nNearest Suitable Station Found!\n");

    printf("Station : %s\n",
           stations[stationIndex].name);

    printf("Distance: %.2f km\n",
           incident->stationDistance);

    printf("ETA     : %.2f minutes\n",
           incident->fireEngineETA);

    printf("\nDispatching:\n");

    printf("%d Fire Engines\n",
           incident->enginesRequired);

    printf("%d Firefighters\n",
           incident->firefightersRequired);
}


/* =========================================================
                    HOSPITAL ALLOCATION
   ========================================================= */

void allocateHospitalBeds(Incident *incident)
{
    int patientsRemaining;

    int distances[MAX_LOCATIONS];

    int used[MAX_HOSPITALS] = {0};

    int i;


    patientsRemaining =
        incident->injuredPeople;


    printf("\n====================================================\n");
    printf("             HOSPITAL ALLOCATION\n");
    printf("====================================================\n");


    if (patientsRemaining == 0)
    {
        printf("No injured patients reported.\n");

        incident->selectedHospital = -1;

        return;
    }


    dijkstra(
        incident->locationIndex,
        distances
    );


    while (patientsRemaining > 0)
    {
        int nearestHospital = -1;
        int nearestDistance = INF;


        /*
           Find nearest hospital that:
           1. Has available beds
           2. Has not already been used
        */

        for (i = 0;
             i < MAX_HOSPITALS;
             i++)
        {
            int hospitalLocation =
                hospitals[i].locationIndex;


            if (!used[i] &&
                hospitals[i].availableBeds > 0 &&
                distances[hospitalLocation]
                    < nearestDistance)
            {
                nearestDistance =
                    distances[hospitalLocation];

                nearestHospital = i;
            }
        }


        if (nearestHospital == -1)
        {
            printf(
                "\nWARNING: Hospital capacity exhausted.\n"
            );

            printf(
                "%d patients still require beds.\n",
                patientsRemaining
            );

            break;
        }


        /*
           Number of patients allocated.
        */

        int allocated;


        if (hospitals[nearestHospital].availableBeds
            >= patientsRemaining)
        {
            allocated =
                patientsRemaining;
        }
        else
        {
            allocated =
                hospitals[
                    nearestHospital
                ].availableBeds;
        }


        hospitals[nearestHospital].availableBeds
            -= allocated;


        patientsRemaining -= allocated;

        used[nearestHospital] = 1;


        printf("\n%s\n",
               hospitals[nearestHospital].name);

        printf("Distance       : %d km\n",
               nearestDistance);

        printf("Patients Sent  : %d\n",
               allocated);

        printf("Beds Remaining : %d\n",
               hospitals[
                   nearestHospital
               ].availableBeds);


        /*
           Store first/nearest hospital
           as primary hospital.
        */

        if (incident->selectedHospital == 0)
        {
            incident->selectedHospital =
                nearestHospital + 1;

            incident->hospitalDistance =
                (float)nearestDistance;

            incident->ambulanceETA =
                calculateETA(
                    incident->hospitalDistance,
                    45.0
                );
        }
    }


    /*
       Convert back to array index.
    */

    if (incident->selectedHospital > 0)
    {
        incident->selectedHospital--;
    }
    else
    {
        incident->selectedHospital = -1;
    }
}


/* =========================================================
                       ETA CALCULATION
   ========================================================= */

float calculateETA(
    float distance,
    float speed
)
{
    float hours;
    float minutes;

    if (speed <= 0)
    {
        return 0;
    }


    hours =
        distance / speed;


    minutes =
        hours * 60;


    return minutes;
}


/* =========================================================
                    EMERGENCY REPORT
   ========================================================= */

void printEmergencyReport(
    Incident incident
)
{
    printf("\n\n");
    printf("====================================================\n");
    printf("               EMERGENCY REPORT\n");
    printf("====================================================\n");

    printf("Incident ID      : FIRE-%d\n",
           incident.incidentID);

    printf("Location         : %s\n",
           incident.locationName);

    printf("Building Type    : %s\n",
           getBuildingName(
               incident.buildingType
           ));

    printf("Fire Type        : %s\n",
           getFireTypeName(
               incident.fireType
           ));

    printf("Fire Level       : %d\n",
           incident.fireLevel);

    printf("People Trapped   : %d\n",
           incident.peopleTrapped);

    printf("Injured People   : %d\n",
           incident.injuredPeople);


    printf("\n---------------- RISK ------------------\n");

    printf("Risk Score       : %d / 50\n",
           incident.riskScore);


    if (incident.riskScore >= 40)
    {
        printf("Risk Category    : CRITICAL\n");
    }
    else if (incident.riskScore >= 30)
    {
        printf("Risk Category    : HIGH\n");
    }
    else if (incident.riskScore >= 20)
    {
        printf("Risk Category    : MODERATE\n");
    }
    else
    {
        printf("Risk Category    : LOW\n");
    }


    printf("\n------------- RESOURCES ----------------\n");

    printf("Fire Engines     : %d\n",
           incident.enginesRequired);

    printf("Firefighters     : %d\n",
           incident.firefightersRequired);

    printf("Ambulances       : %d\n",
           incident.ambulancesRequired);

    printf("Water Tankers    : %d\n",
           incident.waterTankersRequired);


    printf("\n------------ FIRE STATION --------------\n");


    if (incident.selectedStation >= 0)
    {
        printf("Selected Station : %s\n",
               stations[
                   incident.selectedStation
               ].name);

        printf("Distance         : %.2f km\n",
               incident.stationDistance);

        printf("Estimated ETA    : %.2f minutes\n",
               incident.fireEngineETA);
    }
    else
    {
        printf(
            "No single station had enough resources.\n"
        );
    }


    printf("\n--------------- HOSPITAL ---------------\n");


    if (incident.selectedHospital >= 0)
    {
        printf("Primary Hospital : %s\n",
               hospitals[
                   incident.selectedHospital
               ].name);

        printf("Distance         : %.2f km\n",
               incident.hospitalDistance);

        printf("Ambulance ETA    : %.2f minutes\n",
               incident.ambulanceETA);
    }
    else
    {
        printf("No hospital allocation required.\n");
    }


    printf("\n----------------------------------------\n");

    printf("Current Status   : %s\n",
           getStatusName(
               incident.status
           ));

    printf("====================================================\n");
}


/* =========================================================
                       SAVE INCIDENT
   ========================================================= */

void saveIncident(
    Incident incident
)
{
    FILE *file;


    file =
        fopen(
            INCIDENT_FILE,
            "ab"
        );


    if (file == NULL)
    {
        printf(
            "\nERROR: Could not save incident.\n"
        );

        return;
    }


    fwrite(
        &incident,
        sizeof(Incident),
        1,
        file
    );


    fclose(file);


    printf(
        "\nIncident saved successfully.\n"
    );
}


/* =========================================================
                    VIEW INCIDENT HISTORY
   ========================================================= */

void viewIncidentHistory(void)
{
    FILE *file;

    Incident incident;

    int count = 0;


    file =
        fopen(
            INCIDENT_FILE,
            "rb"
        );


    if (file == NULL)
    {
        printf(
            "\nNo incident records found.\n"
        );

        return;
    }


    printf("\n\n");
    printf("====================================================\n");
    printf("                INCIDENT HISTORY\n");
    printf("====================================================\n");


    while (
        fread(
            &incident,
            sizeof(Incident),
            1,
            file
        ) == 1
    )
    {
        count++;


        printf("\nIncident #%d\n",
               count);

        printf("----------------------------------------\n");

        printf("ID       : FIRE-%d\n",
               incident.incidentID);

        printf("Location : %s\n",
               incident.locationName);

        printf("Level    : %d\n",
               incident.fireLevel);

        printf("Risk     : %d/50\n",
               incident.riskScore);

        printf("Trapped  : %d\n",
               incident.peopleTrapped);

        printf("Status   : %s\n",
               getStatusName(
                   incident.status
               ));
    }


    fclose(file);


    printf("\nTotal Incidents: %d\n",
           count);
}


/* =========================================================
                      SEARCH INCIDENT
   ========================================================= */

void searchIncident(void)
{
    FILE *file;

    Incident incident;

    int id;

    int found = 0;


    printf("\nEnter Incident ID number: FIRE-");

    scanf("%d", &id);


    file =
        fopen(
            INCIDENT_FILE,
            "rb"
        );


    if (file == NULL)
    {
        printf(
            "\nNo incident database found.\n"
        );

        return;
    }


    while (
        fread(
            &incident,
            sizeof(Incident),
            1,
            file
        ) == 1
    )
    {
        if (incident.incidentID == id)
        {
            printEmergencyReport(
                incident
            );

            found = 1;

            break;
        }
    }


    fclose(file);


    if (!found)
    {
        printf(
            "\nIncident FIRE-%d not found.\n",
            id
        );
    }
}


/* =========================================================
                  UPDATE INCIDENT STATUS
   ========================================================= */

void updateIncidentStatus(void)
{
    FILE *file;

    Incident incident;

    int id;

    int newStatus;

    int found = 0;


    printf(
        "\nEnter Incident ID: FIRE-"
    );

    scanf("%d", &id);


    file =
        fopen(
            INCIDENT_FILE,
            "rb+"
        );


    if (file == NULL)
    {
        printf(
            "\nIncident database not found.\n"
        );

        return;
    }


    while (
        fread(
            &incident,
            sizeof(Incident),
            1,
            file
        ) == 1
    )
    {
        if (incident.incidentID == id)
        {
            found = 1;


            printf("\nCurrent Status: %s\n",
                   getStatusName(
                       incident.status
                   ));


            printf("\nNEW STATUS\n");

            printf("1. Emergency Received\n");
            printf("2. Units Dispatched\n");
            printf("3. Units Arrived\n");
            printf("4. Rescue Started\n");
            printf("5. Fire Controlled\n");
            printf("6. Incident Closed\n");


            printf("Select: ");

            newStatus =
                getValidInteger(
                    1,
                    6
                );


            incident.status =
                newStatus;


            /*
               Move file pointer backwards
               to overwrite current record.
            */

            fseek(
                file,
                -(long)sizeof(Incident),
                SEEK_CUR
            );


            fwrite(
                &incident,
                sizeof(Incident),
                1,
                file
            );


            printf(
                "\nStatus updated successfully.\n"
            );

            printf(
                "New Status: %s\n",
                getStatusName(
                    incident.status
                )
            );


            break;
        }
    }


    fclose(file);


    if (!found)
    {
        printf(
            "\nIncident not found.\n"
        );
    }
}


/* =========================================================
                    SHOW FIRE STATIONS
   ========================================================= */

void showFireStations(void)
{
    int i;


    printf("\n");
    printf("====================================================\n");
    printf("                  FIRE STATIONS\n");
    printf("====================================================\n");


    for (i = 0;
         i < MAX_STATIONS;
         i++)
    {
        printf("\nStation ID: %d\n",
               stations[i].id);

        printf("Name      : %s\n",
               stations[i].name);

        printf("Location  : %s\n",
               locations[
                   stations[i].locationIndex
               ].name);

        printf(
            "Engines   : %d / %d available\n",
            stations[i].availableEngines,
            stations[i].totalEngines
        );

        printf(
            "Fire Crew : %d / %d available\n",
            stations[i].availableFirefighters,
            stations[i].totalFirefighters
        );

        printf("----------------------------------------\n");
    }
}


/* =========================================================
                      SHOW HOSPITALS
   ========================================================= */

void showHospitals(void)
{
    int i;


    printf("\n");
    printf("====================================================\n");
    printf("                     HOSPITALS\n");
    printf("====================================================\n");


    for (i = 0;
         i < MAX_HOSPITALS;
         i++)
    {
        printf("\nHospital ID: %d\n",
               hospitals[i].id);

        printf("Name       : %s\n",
               hospitals[i].name);

        printf("Location   : %s\n",
               locations[
                   hospitals[i].locationIndex
               ].name);

        printf(
            "Beds       : %d / %d available\n",
            hospitals[i].availableBeds,
            hospitals[i].totalBeds
        );

        printf("----------------------------------------\n");
    }
}


/* =========================================================
                     SHOW ROAD NETWORK
   ========================================================= */

void showRoadNetwork(void)
{
    int i;
    int j;


    printf("\n");
    printf("====================================================\n");
    printf("                  ROAD NETWORK\n");
    printf("====================================================\n");


    for (i = 0;
         i < MAX_LOCATIONS;
         i++)
    {
        for (j = i + 1;
             j < MAX_LOCATIONS;
             j++)
        {
            if (graph[i][j] > 0)
            {
                printf(
                    "%s <--> %s : %d km\n",
                    locations[i].name,
                    locations[j].name,
                    graph[i][j]
                );
            }
        }
    }
}


/* =========================================================
                    BLOCK / UNBLOCK ROAD
   ========================================================= */

void blockRoad(void)
{
    int first;
    int second;

    int choice;

    static int backup[
        MAX_LOCATIONS
    ][
        MAX_LOCATIONS
    ] = {0};


    displayLocations();


    printf(
        "Select first location: "
    );

    first =
        getValidInteger(
            1,
            MAX_LOCATIONS
        ) - 1;


    printf(
        "Select second location: "
    );

    second =
        getValidInteger(
            1,
            MAX_LOCATIONS
        ) - 1;


    if (first == second)
    {
        printf(
            "\nLocations cannot be the same.\n"
        );

        return;
    }


    printf("\n1. Block Road\n");
    printf("2. Unblock Road\n");

    printf("Select: ");

    choice =
        getValidInteger(
            1,
            2
        );


    if (choice == 1)
    {
        if (graph[first][second] == 0)
        {
            printf(
                "\nNo active direct road exists.\n"
            );

            return;
        }


        /*
           Save original distance.
        */

        backup[first][second] =
            graph[first][second];

        backup[second][first] =
            graph[second][first];


        graph[first][second] = 0;
        graph[second][first] = 0;


        printf(
            "\nROAD BLOCKED:\n%s <--> %s\n",
            locations[first].name,
            locations[second].name
        );
    }
    else
    {
        if (backup[first][second] == 0)
        {
            printf(
                "\nNo blocked road record found.\n"
            );

            return;
        }


        graph[first][second] =
            backup[first][second];

        graph[second][first] =
            backup[second][first];


        backup[first][second] = 0;
        backup[second][first] = 0;


        printf(
            "\nROAD REOPENED:\n%s <--> %s\n",
            locations[first].name,
            locations[second].name
        );
    }
}


/* =========================================================
                        STATISTICS
   ========================================================= */

void showStatistics(void)
{
    FILE *file;

    Incident incident;

    int total = 0;
    int critical = 0;
    int high = 0;
    int moderate = 0;
    int low = 0;

    int totalTrapped = 0;
    int totalInjured = 0;


    file =
        fopen(
            INCIDENT_FILE,
            "rb"
        );


    if (file == NULL)
    {
        printf(
            "\nNo incident data available.\n"
        );

        return;
    }


    while (
        fread(
            &incident,
            sizeof(Incident),
            1,
            file
        ) == 1
    )
    {
        total++;

        totalTrapped +=
            incident.peopleTrapped;

        totalInjured +=
            incident.injuredPeople;


        if (incident.riskScore >= 40)
        {
            critical++;
        }
        else if (incident.riskScore >= 30)
        {
            high++;
        }
        else if (incident.riskScore >= 20)
        {
            moderate++;
        }
        else
        {
            low++;
        }
    }


    fclose(file);


    printf("\n");
    printf("====================================================\n");
    printf("               INCIDENT STATISTICS\n");
    printf("====================================================\n");

    printf("Total Incidents    : %d\n",
           total);

    printf("Critical Incidents : %d\n",
           critical);

    printf("High Risk          : %d\n",
           high);

    printf("Moderate Risk      : %d\n",
           moderate);

    printf("Low Risk           : %d\n",
           low);

    printf("----------------------------------------\n");

    printf("Total People Trapped : %d\n",
           totalTrapped);

    printf("Total Injured        : %d\n",
           totalInjured);

    printf("====================================================\n");
}


/* =========================================================
                  GET BUILDING NAME
   ========================================================= */

const char *getBuildingName(
    int type
)
{
    switch (type)
    {
        case HOUSE:
            return "House";

        case APARTMENT:
            return "Apartment";

        case SCHOOL_COLLEGE:
            return "School / College";

        case HOSPITAL_BUILDING:
            return "Hospital";

        case FACTORY:
            return "Factory";

        case FOREST:
            return "Forest";

        case COMMERCIAL:
            return "Commercial Building";

        default:
            return "Unknown";
    }
}


/* =========================================================
                    GET FIRE TYPE NAME
   ========================================================= */

const char *getFireTypeName(
    int type
)
{
    switch (type)
    {
        case ELECTRICAL:
            return "Electrical Fire";

        case GAS_FIRE:
            return "Gas Fire";

        case CHEMICAL:
            return "Chemical Fire";

        case GENERAL_FIRE:
            return "General Fire";

        case FOREST_FIRE:
            return "Forest Fire";

        case VEHICLE_FIRE:
            return "Vehicle Fire";

        default:
            return "Unknown";
    }
}


/* =========================================================
                    GET STATUS NAME
   ========================================================= */

const char *getStatusName(
    int status
)
{
    switch (status)
    {
        case RECEIVED:
            return "EMERGENCY RECEIVED";

        case DISPATCHED:
            return "UNITS DISPATCHED";

        case ARRIVED:
            return "UNITS ARRIVED";

        case RESCUE_STARTED:
            return "RESCUE STARTED";

        case CONTROLLED:
            return "FIRE CONTROLLED";

        case CLOSED:
            return "INCIDENT CLOSED";

        default:
            return "UNKNOWN";
    }
}