# Mini-project-in-C
# 🔥 FireGuard
## Fire Emergency Response & Rescue Management System Using C

![Language](https://img.shields.io/badge/Language-C-blue)
![Project](https://img.shields.io/badge/Project-FireGuard-red)
![Algorithm](https://img.shields.io/badge/Algorithm-Dijkstra-orange)
![Type](https://img.shields.io/badge/Type-Console%20Application-green)

---

## 📌 Project Overview

**FireGuard** is a console-based **Fire Emergency Response and Rescue Management System** developed entirely using the **C programming language**.

The purpose of the project is to simulate how a fire department can process an emergency call and make important response decisions.

When a fire emergency is reported, the operator enters information such as:

- Fire location
- Type of building/location
- Type of fire
- Fire severity level
- Number of people trapped
- Number of injured people

The program then automatically:

1. Calculates the emergency risk score.
2. Determines the severity of the incident.
3. Calculates the required emergency resources.
4. Finds the nearest suitable fire station.
5. Checks whether the station has enough fire engines and firefighters.
6. Uses **Dijkstra's Shortest Path Algorithm** for routing.
7. Calculates the estimated arrival time.
8. Finds nearby hospitals.
9. Checks available hospital beds.
10. Allocates injured people to hospitals.
11. Stores the incident permanently using file handling.
12. Allows the incident status to be updated.
13. Generates incident statistics.

The project demonstrates how **data structures, algorithms and C programming concepts** can be combined to solve a practical emergency-response problem.

> **Note:** FireGuard is an academic simulation. Resource calculations, response rules, hospital capacities, distances and other emergency decisions used in this project are simulated values and should not be considered real emergency-service protocols.

---

# 🎯 Project Objective

The main objective of FireGuard is to design a system that can assist in managing a simulated fire emergency.

Instead of simply storing fire reports, FireGuard performs decision-making using predefined rules and algorithms.

The system answers questions such as:

- How serious is the fire?
- How many fire engines are required?
- How many firefighters should be dispatched?
- How many ambulances may be required?
- Which fire station is closest?
- Does that station have enough resources?
- What is the shortest available route?
- What is the estimated arrival time?
- Which hospital is closest?
- Does the hospital have enough available beds?
- Where should injured people be transported?

---

# 🚨 Problem Statement

During a fire emergency, multiple decisions need to be made quickly.

A basic emergency management system should be capable of processing information about the incident and identifying suitable emergency resources.

FireGuard models this problem using:

- **Structures** for storing data
- **Graphs** for representing roads
- **Dijkstra's Algorithm** for shortest-path calculation
- **Conditional logic** for emergency analysis
- **File handling** for permanent incident records

---

# ⚙️ System Workflow

The overall working of FireGuard is:

```text
                  FIRE EMERGENCY REPORTED
                           |
                           v
                  Enter Fire Location
                           |
                           v
                Enter Building Type
                           |
                           v
                  Enter Fire Type
                           |
                           v
                 Enter Fire Level
                           |
                           v
              Enter People Trapped
                           |
                           v
               Enter Injured People
                           |
                           v
                 Calculate Risk Score
                           |
                           v
              Classify Emergency Level
                           |
                           v
            Calculate Required Resources
                           |
                           v
                 Run Dijkstra Algorithm
                           |
                 +---------+---------+
                 |                   |
                 v                   v
          Find Fire Station      Find Hospital
                 |                   |
                 v                   v
        Check Fire Engines      Check Bed Capacity
        & Firefighters                 |
                 |                     |
                 v                     v
          Select Suitable        Allocate Patients
             Station                   |
                 |                     |
                 +----------+----------+
                            |
                            v
                     Calculate ETA
                            |
                            v
                    Dispatch Resources
                            |
                            v
                    Generate Report
                            |
                            v
                    Save Incident
                            |
                            v
                    Update Status
                            |
                            v
                    INCIDENT CLOSED
```

---

# 🧭 Detailed Flowchart

```mermaid
flowchart TD

    A([Start]) --> B[Display Main Menu]

    B --> C{User Choice}

    C -->|New Emergency| D[Select Fire Location]
    C -->|History| H1[Read Incident File]
    C -->|Search| H2[Search Incident ID]
    C -->|Update| H3[Update Incident Status]
    C -->|Stations| H4[Display Fire Stations]
    C -->|Hospitals| H5[Display Hospitals]
    C -->|Roads| H6[Display Road Network]
    C -->|Statistics| H7[Calculate Statistics]
    C -->|Exit| Z([End])

    D --> E[Enter Building Type]
    E --> F[Enter Fire Type]
    F --> G[Enter Fire Level]
    G --> H[Enter People Trapped]
    H --> I[Enter Injured People]

    I --> J[Calculate Risk Score]
    J --> K[Calculate Required Resources]

    K --> L[Run Dijkstra Algorithm]

    L --> M[Find Nearest Suitable Fire Station]

    M --> N{Enough Resources?}

    N -->|Yes| O[Select Station]
    N -->|No| P[Check Another Station]

    P --> M

    O --> Q[Calculate Fire Engine ETA]

    Q --> R[Find Hospitals]

    R --> S{Beds Available?}

    S -->|Yes| T[Allocate Injured Patients]
    S -->|No| U[Check Next Hospital]

    U --> R

    T --> V[Calculate Ambulance ETA]

    V --> W[Generate Emergency Report]

    W --> X[Save Incident to File]

    X --> B
```

GitHub supports Mermaid diagrams, so this flowchart can render directly inside the README.

---

# 🖥️ Main Menu

When the program starts, the operator receives the following menu:

```text
====================================================
                 FIREGUARD SYSTEM
     Fire Emergency Response & Rescue System
====================================================

1. Report New Fire Emergency
2. View Incident History
3. Search Incident
4. Update Incident Status
5. View Fire Stations
6. View Hospitals
7. View Road Network
8. Block / Unblock Road
9. View Statistics
0. Exit

====================================================
```

---

# 📥 Emergency Inputs

When an emergency is reported, FireGuard collects several inputs.

## 1. Fire Location

The operator selects the location where the emergency occurred.

Example:

```text
AVAILABLE LOCATIONS

1. Central Area
2. North Zone
3. South Zone
4. East Zone
5. West Zone
6. Industrial Area
7. University Area
8. Residential Area

Select fire location: 7
```

---

## 2. Building / Location Type

```text
1. House
2. Apartment
3. School / College
4. Hospital
5. Factory
6. Forest
7. Commercial Building
```

Building type is important because some locations may require higher emergency priority.

For example:

- Hospitals may contain patients who cannot evacuate easily.
- Schools and colleges may contain large numbers of people.
- Factories may contain dangerous materials.

---

# 🔥 Fire Types

The program supports different simulated fire categories:

```text
1. Electrical Fire
2. Gas Fire
3. Chemical Fire
4. General Fire
5. Forest Fire
6. Vehicle Fire
```

Different fire types contribute differently to the calculated risk score.

---

# 🚨 Fire Levels

The operator selects the observed fire severity:

| Level | Classification |
|---|---|
| 1 | Low |
| 2 | Moderate |
| 3 | High |
| 4 | Critical |

The selected level directly affects the required emergency resources.

---

# 👥 People Trapped and Injured

FireGuard also records:

```text
Number of people trapped: 23
Estimated injured people: 11
```

These values influence:

- Risk score
- Firefighter requirement
- Fire-engine requirement
- Ambulance requirement
- Hospital allocation

---

# 🧠 Risk Calculation Algorithm

FireGuard uses a **rule-based risk calculation system**.

This is **not Artificial Intelligence**.

The program uses normal C conditions and arithmetic calculations.

The risk score considers:

```text
Fire Level
     +
People Trapped
     +
Building Type
     +
Fire Type
     =
Final Risk Score
```

---

## Fire Level Score

```c
score += fireLevel * 5;
```

Therefore:

| Fire Level | Points |
|---:|---:|
| 1 | 5 |
| 2 | 10 |
| 3 | 15 |
| 4 | 20 |

---

## People Trapped Score

Example logic:

```c
if (people == 0)
    score += 0;
else if (people <= 5)
    score += 3;
else if (people <= 10)
    score += 6;
else if (people <= 20)
    score += 8;
else
    score += 10;
```

Therefore, emergencies involving more trapped people receive a higher score.

---

# 📊 Risk Classification

After calculating the score:

```text
0 - 19  → LOW
20 - 29 → MODERATE
30 - 39 → HIGH
40 - 50 → CRITICAL
```

Example:

```text
Risk Score    : 42 / 50
Classification: CRITICAL
```

---

# 🚒 Resource Calculation

FireGuard automatically calculates emergency resources.

Basic simulation rules:

| Fire Level | Engines | Firefighters | Water Tankers |
|---:|---:|---:|---:|
| 1 | 1 | 4 | 1 |
| 2 | 2 | 8 | 1 |
| 3 | 3 | 12 | 2 |
| 4 | 4 | 16 | 2 |

Additional resources may be added depending on the incident.

For example:

```c
if (incident->peopleTrapped > 20)
{
    incident->enginesRequired++;
    incident->firefightersRequired += 4;
}
```

Chemical and gas fires can also increase the simulated response requirement.

---

# 🚑 Ambulance Calculation

The project assumes approximately three injured people per ambulance for simulation purposes.

```c
ambulancesRequired =
    (injuredPeople + 2) / 3;
```

Example:

```text
Injured People = 11

Ambulances Required:

(11 + 2) / 3
= 13 / 3
= 4
```

Therefore:

```text
Ambulances Required: 4
```

---

# 🗺️ Road Network

The city is represented using a **weighted graph**.

In graph terminology:

```text
Location = Vertex / Node
Road     = Edge
Distance = Edge Weight
```

Example:

```text
Central Area ----4 km---- North Zone
     |
    6 km
     |
South Zone ----2 km---- East Zone
```

---

# 🧮 Adjacency Matrix

The road network is stored using a **2D array**.

Example:

```c
int graph[MAX_LOCATIONS][MAX_LOCATIONS] =
{
    {0,4,6,0,7,0,0,0},
    {4,0,3,5,0,0,0,0},
    {6,3,0,2,0,6,0,0},
    {0,5,2,0,4,0,5,0},
    {7,0,0,4,0,3,0,6},
    {0,0,6,0,3,0,4,0},
    {0,0,0,5,0,4,0,3},
    {0,0,0,0,6,0,3,0}
};
```

For example:

```c
graph[0][1] = 4;
```

means that the distance between location `0` and location `1` is:

```text
4 km
```

A value of:

```text
0
```

means there is no direct road between those locations.

---

# 🧭 Routing Algorithm

FireGuard uses:

## Dijkstra's Shortest Path Algorithm

Dijkstra's algorithm calculates the shortest distance from one location to all other reachable locations.

For FireGuard:

```text
SOURCE = Fire Location
```

The algorithm calculates distances to:

- Fire stations
- Hospitals
- Other city locations

---

# 🔍 How Dijkstra Works

Suppose the fire occurs at:

```text
University Area
```

Initially:

```text
University Area = 0 km

All other locations = ∞
```

The algorithm then:

1. Selects the nearest unvisited node.
2. Marks it as visited.
3. Checks its neighbouring locations.
4. Updates distances if a shorter route is found.
5. Repeats until all reachable locations are processed.

Pseudo-code:

```text
Set all distances to infinity

distance[source] = 0

Repeat:

    Find unvisited node with
    minimum distance

    Mark node visited

    For every neighbour:

        newDistance =
            currentDistance + roadDistance

        If newDistance < oldDistance

            update distance

Until all nodes are processed
```

---

# 💻 Dijkstra Implementation in C

```c
void dijkstra(int source, int distances[MAX_LOCATIONS])
{
    int visited[MAX_LOCATIONS];

    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        distances[i] = INF;
        visited[i] = 0;
    }

    distances[source] = 0;

    for (int count = 0;
         count < MAX_LOCATIONS - 1;
         count++)
    {
        int min = INF;
        int u = -1;

        for (int i = 0; i < MAX_LOCATIONS; i++)
        {
            if (!visited[i] && distances[i] < min)
            {
                min = distances[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < MAX_LOCATIONS; v++)
        {
            if (!visited[v] &&
                graph[u][v] > 0 &&
                distances[u] != INF &&
                distances[u] + graph[u][v] < distances[v])
            {
                distances[v] =
                    distances[u] + graph[u][v];
            }
        }
    }
}
```

---

# 🚒 Fire Station Selection Algorithm

Finding the shortest distance is not enough.

FireGuard also checks whether the station has enough:

- Fire engines
- Firefighters

The condition is:

```c
if (stations[i].availableEngines >= enginesNeeded &&
    stations[i].availableFirefighters >= firefightersNeeded)
```

Therefore, the nearest station is selected only when it has sufficient resources.

---

## Example

Suppose the fire requires:

```text
Fire Engines : 3
Firefighters : 12
```

Available stations:

| Station | Distance | Engines | Firefighters |
|---|---:|---:|---:|
| Station A | 4 km | 2 | 10 |
| Station B | 7 km | 4 | 20 |
| Station C | 10 km | 5 | 25 |

Station A is geographically closest.

However:

```text
Required engines = 3
Available engines = 2
```

Therefore:

```text
Station A = REJECTED
```

Station B has sufficient resources.

Therefore:

```text
SELECTED FIRE STATION:

Station B

Distance: 7 km
```

This means FireGuard selects the **nearest suitable station**, not simply the nearest station.

---

# 🏥 Hospital Selection

The same shortest-path information is used to locate hospitals.

However, FireGuard also checks:

```text
Available Hospital Beds
```

Example:

| Hospital | Distance | Available Beds |
|---|---:|---:|
| Hospital A | 3 km | 0 |
| Hospital B | 5 km | 10 |
| Hospital C | 8 km | 20 |

Although Hospital A is closest:

```text
Beds = 0
```

Therefore it cannot accept patients.

FireGuard selects:

```text
Hospital B
Distance: 5 km
Beds Available: 10
```

---

# 🏥 Multiple Hospital Allocation

If one hospital cannot accommodate all injured people, FireGuard can distribute them.

Example:

```text
Injured People = 15
```

Hospital A:

```text
Available Beds = 5
```

Hospital B:

```text
Available Beds = 20
```

Allocation:

```text
Hospital A → 5 patients
Hospital B → 10 patients
```

After allocation:

```text
Hospital A remaining beds = 0
Hospital B remaining beds = 10
```

---

# 🚧 Blocked Road Simulation

FireGuard also allows the operator to simulate a blocked road.

For example:

```text
East Zone <--> University Area
```

can be marked as blocked.

Internally:

```c
graph[first][second] = 0;
graph[second][first] = 0;
```

Dijkstra's algorithm can no longer use that connection.

Therefore, it automatically calculates another available route.

Conceptually:

```text
NORMAL ROUTE

Station
   |
   v
Area A
   |
   v
Area B
   |
   v
FIRE

Distance = 6 km
```

If a road becomes blocked:

```text
Station
   |
   X   BLOCKED
```

the algorithm searches for:

```text
ALTERNATIVE ROUTE

Station
   |
   v
Area C
   |
   v
Area D
   |
   v
Fire

Distance = 9 km
```

---

# ⏱️ ETA Calculation

After calculating distance, FireGuard estimates response time.

Formula:

```text
Time = Distance / Speed
```

Because the result is initially in hours:

```text
ETA in minutes =
(Distance / Speed) × 60
```

C implementation:

```c
float calculateETA(float distance, float speed)
{
    float hours = distance / speed;

    return hours * 60;
}
```

Example:

```text
Distance = 8 km
Average simulated speed = 40 km/h

ETA = (8 / 40) × 60

ETA = 12 minutes
```

---

# 📤 Example Terminal Output

After processing an emergency, FireGuard may generate:

```text
====================================================
               EMERGENCY REPORT
====================================================

Incident ID      : FIRE-183421
Location         : University Area
Building Type    : School / College
Fire Type        : Electrical Fire
Fire Level       : 4
People Trapped   : 23
Injured People   : 11

---------------- RISK ------------------

Risk Score       : 42 / 50
Risk Category    : CRITICAL

------------- RESOURCES ----------------

Fire Engines     : 5
Firefighters     : 20
Ambulances       : 4
Water Tankers    : 2

------------ FIRE STATION --------------

Selected Station : Industrial Fire Station
Distance         : 4.00 km
Estimated ETA    : 6.00 minutes

--------------- HOSPITAL ---------------

Primary Hospital : University Medical Centre
Distance         : 0.00 km
Ambulance ETA    : 0.00 minutes

----------------------------------------

Current Status   : UNITS DISPATCHED

====================================================
```

---

# 💾 File Handling

FireGuard stores incident records using binary file handling.

File:

```text
fire_incidents.dat
```

The incident is saved using:

```c
FILE *file;

file = fopen("fire_incidents.dat", "ab");

fwrite(
    &incident,
    sizeof(Incident),
    1,
    file
);

fclose(file);
```

Because incidents are stored in a file, they remain available even after the program is closed.

---

# 🔎 Incident Search

The operator can search for a previous incident using its ID.

Example:

```text
Enter Incident ID:

FIRE-183421
```

The program searches through:

```text
fire_incidents.dat
```

until the matching record is found.

---

# 🔄 Incident Status

Each incident has a status.

Possible states:

```text
1. Emergency Received
2. Units Dispatched
3. Units Arrived
4. Rescue Started
5. Fire Controlled
6. Incident Closed
```

This is implemented using an enumeration:

```c
typedef enum
{
    RECEIVED = 1,
    DISPATCHED,
    ARRIVED,
    RESCUE_STARTED,
    CONTROLLED,
    CLOSED
} IncidentStatus;
```

---

# 📊 Statistics

FireGuard can analyze stored incidents and display:

```text
Total Incidents
Critical Incidents
High Risk Incidents
Moderate Risk Incidents
Low Risk Incidents
Total People Trapped
Total Injured People
```

Example:

```text
====================================================
               INCIDENT STATISTICS
====================================================

Total Incidents      : 15
Critical Incidents   : 4
High Risk            : 5
Moderate Risk        : 4
Low Risk             : 2

----------------------------------------

Total People Trapped : 107
Total Injured        : 43

====================================================
```

---

# 🧱 Data Structures Used

FireGuard uses multiple C structures.

## Incident Structure

```c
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
```

---

## Fire Station Structure

```c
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
```

---

## Hospital Structure

```c
typedef struct
{
    int id;

    char name[60];

    int locationIndex;

    int totalBeds;
    int availableBeds;

} Hospital;
```

---

# 🧑‍💻 C Programming Concepts Used

This project demonstrates several important concepts of C programming.

| Concept | Usage |
|---|---|
| Variables | Emergency information |
| `if/else` | Risk and resource decisions |
| `switch` | Menus and fire levels |
| Loops | Searching and graph traversal |
| Arrays | Locations and resources |
| 2D Arrays | Road graph |
| Strings | Names and locations |
| Functions | Modular program design |
| Structures | Incident, station and hospital data |
| Pointers | Passing structures to functions |
| Enums | Fire/building/status categories |
| File Handling | Saving incident history |
| Searching | Incident lookup |
| Graphs | Road network |
| Dijkstra | Shortest-path calculation |

---

# 🧩 Important Functions

The project is divided into separate functions.

```c
reportEmergency();
calculateRisk();
calculateResources();

dijkstra();

findNearestFireStation();
findNearestHospital();

dispatchResources();
allocateHospitalBeds();

calculateETA();

printEmergencyReport();

saveIncident();
viewIncidentHistory();
searchIncident();
updateIncidentStatus();

showFireStations();
showHospitals();
showRoadNetwork();

blockRoad();

showStatistics();
```

This makes the project modular and easier to understand, debug and maintain.

---

# 🗂️ Suggested Project Structure

A simple GitHub repository can be:

```text
FireGuard/
│
├── fireguard.c
│
├── README.md
│
├── LICENSE
│
├── screenshots/
│   ├── main-menu.png
│   ├── emergency-input.png
│   ├── emergency-report.png
│   └── statistics.png
│
└── docs/
    ├── FireGuard-Presentation.pptx
    └── Project-Report.pdf
```

The `.dat` file generated while running the program does not necessarily need to be committed.

---

# ▶️ How to Compile

Using GCC:

```bash
gcc fireguard.c -o fireguard
```

Run on Linux/macOS:

```bash
./fireguard
```

On Windows:

```bash
fireguard.exe
```

---

# 🧪 Sample Test Case

### Input

```text
Location:
University Area

Building:
School / College

Fire Type:
Electrical

Fire Level:
4

People Trapped:
23

Injured:
11
```

### Processing

```text
Calculate Risk
        ↓
Calculate Resources
        ↓
Run Dijkstra
        ↓
Check Fire Stations
        ↓
Select Suitable Station
        ↓
Find Hospitals
        ↓
Check Beds
        ↓
Calculate ETA
```

### Expected Result

```text
Emergency Classification:
CRITICAL

Fire Engines:
5

Firefighters:
20

Ambulances:
4

Water Tankers:
2

Nearest Suitable Fire Station:
Industrial Fire Station

Hospital:
University Medical Centre

Status:
UNITS DISPATCHED
```

---

# ⏱️ Algorithm Complexity

The current Dijkstra implementation uses an adjacency matrix.

For `V` locations:

```text
Time Complexity:
O(V²)
```

Memory required for the adjacency matrix:

```text
Space Complexity:
O(V²)
```

Since FireGuard currently uses a small simulated city network, this implementation is suitable for the project.

---

# 🚀 Future Improvements

The project can be extended with:

- Actual shortest-route path display
- Multiple fire-station resource allocation
- Fire-truck return system
- Dynamic firefighter availability
- Dynamic hospital capacity
- More city locations
- Priority-based hospital selection
- Rescue-unit management
- Emergency vehicle tracking simulation
- Multiple simultaneous emergencies
- Separate admin/operator login
- Text-based map visualization
- Better incident ID generation
- Date and time recording
- CSV report generation

These improvements can still be implemented using C without requiring AI.

---

# ⚠️ Limitations

FireGuard is a simulation and currently uses:

- Predefined locations
- Predefined road distances
- Simulated emergency rules
- Simulated resource capacities
- Assumed average vehicle speeds

It does not connect to:

- Google Maps
- GPS
- Real hospitals
- Real fire stations
- Emergency-service databases
- Live traffic systems

Therefore, it should **not be used for real emergency response**.

---

# 🏁 Conclusion

FireGuard demonstrates how the C programming language can be used to build a practical algorithm-based emergency management simulation.

The project combines fundamental C programming with more advanced concepts such as:

```text
Structures
+
File Handling
+
Graphs
+
Dijkstra's Algorithm
+
Resource Allocation
+
Searching
+
Emergency Decision Logic
```

The result is a system capable of receiving a simulated fire emergency, evaluating its severity, calculating required resources, selecting suitable fire stations and hospitals, estimating response time and maintaining permanent incident records.

---

# 🔥 FireGuard

### Fire Emergency Response & Rescue Management System

**Developed using C Programming Language**

> From emergency input to shortest-path routing, resource allocation and incident management — implemented using C.
