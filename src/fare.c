#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../include/metro.h"

Ticket ticketHistory[100];
int ticketCount = 0;

int calculateFare(int src, int dest) {
    Route route;
    findShortestRoute(src, dest, &route);
    float distance = route.totalDist;
    
    if (distance <= 3) return 10;
    else if (distance <= 6) return 20;
    else if (distance <= 12) return 30;
    else if (distance <= 21) return 40;
    else return 50;
}

int calculatePassFare(int days) {
    if (days == 1) return 110;
    else if (days == 3) return 280;
    else if (days == 7) return 600;
    else if (days == 30) return 2000;
    else if (days == 90) return 5500;
    return 0;
}

void displayFareChart() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                FARE CHART                                  ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    printf("\n💳 Distance-Based Fares:\n");
    printf("   0-3 km:    ₹10\n");
    printf("   3-6 km:    ₹20\n");
    printf("   6-12 km:   ₹30\n");
    printf("   12-21 km:  ₹40\n");
    printf("   21+ km:    ₹50\n");
    
    printf("\n🎫 Travel Passes:\n");
    printf("   1 Day:     ₹110\n");
    printf("   3 Days:    ₹280\n");
    printf("   Weekly:    ₹600\n");
    printf("   Monthly:   ₹2000\n");
    printf("   Quarterly: ₹5500\n");
    
    printf("\n🎟️  Concessions:\n");
    printf("   Senior (60+): 50%% off\n");
    printf("   Students:     25%% off\n");
    printf("   Disabled:     50%% off\n");
    printf("   Children:     Free\n");
}

void bookTicket(int src, int dest, const char *type) {
    Ticket t;
    strcpy(t.from, stations[src].name);
    strcpy(t.to, stations[dest].name);
    strcpy(t.type, type);
    t.fare = calculateFare(src, dest);
    
    if (strcmp(type, "Return") == 0) t.fare *= 2;
    
    time_t now = time(NULL);
    strftime(t.timestamp, 30, "%Y-%m-%d %H:%M:%S", localtime(&now));
    
    ticketHistory[ticketCount++] = t;
    
    printf("\n✅ Ticket Booked!\n");
    printf("   %s → %s\n", t.from, t.to);
    printf("   Fare: ₹%d | ID: #MT%05d\n", t.fare, ticketCount);
}

void displayTicketHistory() {
    printf("\n📋 Recent Tickets:\n");
    for (int i = ticketCount - 1; i >= 0 && i >= ticketCount - 5; i--) {
        printf("   #%d: %s → %s (₹%d)\n", i+1, 
               ticketHistory[i].from, ticketHistory[i].to, ticketHistory[i].fare);
    }
}