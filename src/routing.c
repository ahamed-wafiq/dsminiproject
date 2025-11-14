#include <stdio.h>
#include <string.h>
#include "../include/metro.h"

Edge edges[MAX_STATIONS * MAX_STATIONS];
int edgeCount = 0;

void initializeEdges() {
    for (int i = 0; i < 9; i++) {
        edges[edgeCount].from = i;
        edges[edgeCount].to = i + 1;
        edges[edgeCount].distance = 1.8 + (i % 3) * 0.5;
        edges[edgeCount].time = 3 + (i % 2);
        edgeCount++;
    }
    
    int yellowStart = 10;
    for (int i = 0; i < 11; i++) {
        edges[edgeCount].from = yellowStart + i;
        edges[edgeCount].to = yellowStart + i + 1;
        edges[edgeCount].distance = 2.0;
        edges[edgeCount].time = 3;
        edgeCount++;
    }
    
    edges[edgeCount++] = (Edge){3, yellowStart + 11, 0.3, 5};
    
    int redStart = yellowStart + 12;
    for (int i = 0; i < 13; i++) {
        edges[edgeCount].from = redStart + i;
        edges[edgeCount].to = redStart + i + 1;
        edges[edgeCount].distance = 2.2;
        edges[edgeCount].time = 4;
        edgeCount++;
    }
    
    edges[edgeCount++] = (Edge){0, redStart + 13, 0.2, 4};
    
    int origCount = edgeCount;
    for (int i = 0; i < origCount; i++) {
        edges[edgeCount++] = (Edge){edges[i].to, edges[i].from, edges[i].distance, edges[i].time};
    }
}

void findShortestRoute(int src, int dest, Route *result) {
    float dist[MAX_STATIONS];
    int prev[MAX_STATIONS];
    int visited[MAX_STATIONS] = {0};
    int time[MAX_STATIONS];
    
    for (int i = 0; i < stationCount; i++) {
        dist[i] = INF;
        time[i] = INF;
        prev[i] = -1;
    }
    
    dist[src] = 0;
    time[src] = 0;
    
    for (int count = 0; count < stationCount - 1; count++) {
        float minDist = INF;
        int u = -1;
        
        for (int v = 0; v < stationCount; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }
        
        if (u == -1) break;
        visited[u] = 1;
        
        for (int i = 0; i < edgeCount; i++) {
            if (edges[i].from == u) {
                int v = edges[i].to;
                float alt = dist[u] + edges[i].distance;
                
                if (alt < dist[v]) {
                    dist[v] = alt;
                    time[v] = time[u] + edges[i].time;
                    prev[v] = u;
                }
            }
        }
    }
    
    result->pathLen = 0;
    result->totalDist = dist[dest];
    result->totalTime = time[dest];
    
    if (prev[dest] == -1) return;
    
    int path[MAX_STATIONS], pathIdx = 0;
    for (int v = dest; v != -1; v = prev[v]) {
        path[pathIdx++] = v;
    }
    
    for (int i = pathIdx - 1; i >= 0; i--) {
        result->path[result->pathLen++] = path[i];
    }
    
    result->lineChanges = 0;
    for (int i = 1; i < result->pathLen; i++) {
        if (stations[result->path[i]].line != stations[result->path[i-1]].line) {
            result->lineChanges++;
        }
    }
}

void getDirection(int line, int from, int to, char *direction) {
    if (line == 1) {
        strcpy(direction, from < to ? "→ Ghatkopar" : "← Versova");
    } else if (line == 2) {
        strcpy(direction, from < to ? "→ Andheri West" : "← Dahisar East");
    } else {
        strcpy(direction, from < to ? "→ Gundavali" : "← Dahisar E");
    }
}

void displayRoute(Route *route) {
    if (route->pathLen == 0) {
        printf("\n❌ No route found!\n");
        return;
    }
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║              ROUTE DETAILS                                 ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    printf("\n📍 %s → %s\n", stations[route->path[0]].name, 
           stations[route->path[route->pathLen-1]].name);
    printf("\n📊 Distance: %.2f km | Time: %d min | Fare: ₹%d\n", 
           route->totalDist, route->totalTime, route->fare);
    
    printf("\n🚇 Route:\n");
    int currentLine = stations[route->path[0]].line;
    
    for (int i = 0; i < route->pathLen; i++) {
        int sid = route->path[i];
        
        if (stations[sid].line != currentLine) {
            printf("   🔄 CHANGE LINE\n");
            currentLine = stations[sid].line;
        }
        
        char line[20];
        if (stations[sid].line == 1) strcpy(line, "🔵");
        else if (stations[sid].line == 2) strcpy(line, "🟡");
        else strcpy(line, "🔴");
        
        printf("   %s %s", line, stations[sid].name);
        if (i == 0) printf(" [START]");
        if (i == route->pathLen - 1) printf(" [END]");
        printf("\n");
    }
}

void displayLiveStatus() {
    printf("\n🔵 Blue Line: ✅ Normal (Next: 3 min)\n");
    printf("🟡 Yellow Line: ✅ Normal (Next: 5 min)\n");
    printf("🔴 Red Line: ✅ Normal (Next: 4 min)\n");
}