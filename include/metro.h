#ifndef METRO_H
#define METRO_H

#define MAX_STATIONS 100
#define MAX_NAME 50
#define INF 999999

typedef struct {
    int id;
    char name[MAX_NAME];
    int line;
    int isAccessible;
    int hasParking;
    int hasElevator;
} Station;

typedef struct {
    int from;
    int to;
    float distance;
    int time;
} Edge;

typedef struct {
    int path[MAX_STATIONS];
    int pathLen;
    float totalDist;
    int totalTime;
    int fare;
    int lineChanges;
} Route;

typedef struct {
    char from[MAX_NAME];
    char to[MAX_NAME];
    int fare;
    char type[20];
    char timestamp[30];
} Ticket;

extern Station stations[MAX_STATIONS];
extern Edge edges[MAX_STATIONS * MAX_STATIONS];
extern int stationCount;
extern int edgeCount;

// station.c functions
void initializeMetroNetwork();
void displayAllStations();
int findStationByName(const char *name);
void searchStation(const char *query);
void displayStationInfo(int stationId);
void displayNearbyStations(int stationId);

// routing.c functions
void initializeEdges();
void findShortestRoute(int src, int dest, Route *result);
void displayRoute(Route *route);
void getDirection(int line, int from, int to, char *direction);
void displayLiveStatus();

// fare.c functions
int calculateFare(int src, int dest);
int calculatePassFare(int days);
void displayFareChart();
void bookTicket(int src, int dest, const char *type);
void displayTicketHistory();

// features.c functions
void displayPeakHours();
void displayFirstLastTrain();
void displayAccessibilityInfo();
void displayParkingInfo();
void displayEmergencyContacts();
void displayMetroRules();

#endif
