#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include "../include/metro.h"

Station stations[MAX_STATIONS];
int stationCount = 0;

void initializeMetroNetwork() {
    const char *blueLine[] = {
        "Versova", "DN Nagar", "Azad Nagar", "Andheri", "Western Express Highway",
        "Chakala", "Airport Road", "Marol Naka", "Saki Naka", "Ghatkopar"
    };
    
    const char *yellowLine[] = {
        "Dahisar East", "Dahanukarwadi", "Vanrai", "Mandpeshwar", "Kandivali West",
        "Poisar Elesar", "Borivali West", "Lower Dahisar", "Pahadi Goregaon",
        "Goregaon West", "Aasilish", "Lower Oshiwara", "Andheri West"
    };
    
    const char *redLine[] = {
        "Dahisar E", "Anand Nagar", "Rani Laxmi Bai", "Devipada", "Magathane",
        "Poisar", "Akurli", "Kurar", "Omkalit", "Aarey", "Harigoam E",
        "Sagardeep E", "Mogra", "Gundavali"
    };
    
    for (int i = 0; i < 10; i++) {
        stations[stationCount].id = stationCount;
        strcpy(stations[stationCount].name, blueLine[i]);
        stations[stationCount].line = 1;
        stations[stationCount].isAccessible = (i % 2 == 0);
        stations[stationCount].hasParking = (i % 3 == 0);
        stations[stationCount].hasElevator = (i % 2 == 0);
        stationCount++;
    }
    
    for (int i = 0; i < 13; i++) {
        if (strcmp(yellowLine[i], "Andheri West") == 0) continue;
        stations[stationCount].id = stationCount;
        strcpy(stations[stationCount].name, yellowLine[i]);
        stations[stationCount].line = 2;
        stations[stationCount].isAccessible = (i % 2 == 1);
        stations[stationCount].hasParking = (i % 4 == 0);
        stations[stationCount].hasElevator = (i % 2 == 1);
        stationCount++;
    }
    
    for (int i = 0; i < 14; i++) {
        stations[stationCount].id = stationCount;
        strcpy(stations[stationCount].name, redLine[i]);
        stations[stationCount].line = 3;
        stations[stationCount].isAccessible = (i % 3 == 0);
        stations[stationCount].hasParking = (i % 5 == 0);
        stations[stationCount].hasElevator = (i % 3 == 0);
        stationCount++;
    }
}

void displayAllStations() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║           MUMBAI METRO STATION DIRECTORY                  ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    printf("\n🔵 BLUE LINE (Versova ↔ Ghatkopar):\n");
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].line == 1) {
            printf("   %2d. %-30s", stations[i].id + 1, stations[i].name);
            if (stations[i].isAccessible) printf("♿ ");
            if (stations[i].hasParking) printf("🅿️ ");
            printf("\n");
        }
    }
    
    printf("\n🟡 YELLOW LINE (Dahisar East ↔ Andheri West):\n");
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].line == 2) {
            printf("   %2d. %-30s", stations[i].id + 1, stations[i].name);
            if (stations[i].isAccessible) printf("♿ ");
            if (stations[i].hasParking) printf("🅿️ ");
            printf("\n");
        }
    }
    
    printf("\n🔴 RED LINE (Dahisar E ↔ Gundavali):\n");
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].line == 3) {
            printf("   %2d. %-30s", stations[i].id + 1, stations[i].name);
            if (stations[i].isAccessible) printf("♿ ");
            if (stations[i].hasParking) printf("🅿️ ");
            printf("\n");
        }
    }
}

int findStationByName(const char *name) {
    for (int i = 0; i < stationCount; i++) {
        if (strcasecmp(stations[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void searchStation(const char *query) {
    printf("\n🔍 Search Results:\n");
    for (int i = 0; i < stationCount; i++) {
        if (strstr(stations[i].name, query) != NULL) {
            printf("   %d. %s\n", i+1, stations[i].name);
        }
    }
}

void displayStationInfo(int stationId) {
    Station s = stations[stationId];
    printf("\n📍 Station: %s\n", s.name);
    printf("   Accessible: %s\n", s.isAccessible ? "Yes" : "No");
    printf("   Parking: %s\n", s.hasParking ? "Yes" : "No");
    printf("   Elevator: %s\n", s.hasElevator ? "Yes" : "No");
}

void displayNearbyStations(int stationId) {
    printf("\n📍 Nearby Stations:\n");
    for (int i = 0; i < stationCount; i++) {
        if (abs(i - stationId) <= 2 && i != stationId) {
            printf("   • %s\n", stations[i].name);
        }
    }}
    