#include <stdio.h>
#include <string.h>
#include "../include/metro.h"
#ifdef _WIN32
#include <windows.h>
static void init_console() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            mode |= ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, mode);
        }
    }
}
#else
static void init_console() {}
#endif

int main() {
    init_console();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║        MUMBAI METRO ROUTE PLANNER 🚇                      ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    initializeMetroNetwork();
    initializeEdges();
    
    int choice;
    Route result;
    
    while (1) {
        printf("\n┌─────────────────────────────────────┐\n");
        printf("│         MAIN MENU                   │\n");
        printf("├─────────────────────────────────────┤\n");
        printf("│ 1.  Plan Journey                   │\n");
        printf("│ 2.  View All Stations              │\n");
        printf("│ 3.  Check Fare                     │\n");
        printf("│ 4.  Book Ticket                    │\n");
        printf("│ 5.  View Fare Chart                │\n");
        printf("│ 6.  Station Information            │\n");
        printf("│ 7.  Live Metro Status              │\n");
        printf("│ 8.  Peak Hours Info                │\n");
        printf("│ 9.  First/Last Train Times         │\n");
        printf("│ 10. Accessibility Info             │\n");
        printf("│ 11. Parking Information            │\n");
        printf("│ 12. Emergency Contacts             │\n");
        printf("│ 13. Metro Rules                    │\n");
        printf("│ 14. Ticket History                 │\n");
        printf("│ 15. Exit                           │\n");
        printf("└─────────────────────────────────────┘\n");
        printf("\nChoice: ");
        scanf("%d", &choice);
        getchar();
        
        if (choice == 1) {
            char srcName[MAX_NAME], destName[MAX_NAME];
            
            printf("\n📍 Source: ");
            fgets(srcName, MAX_NAME, stdin);
            srcName[strcspn(srcName, "\n")] = 0;
            
            printf("📍 Destination: ");
            fgets(destName, MAX_NAME, stdin);
            destName[strcspn(destName, "\n")] = 0;
            
            int src = findStationByName(srcName);
            int dest = findStationByName(destName);
            
            if (src == -1 || dest == -1) {
                printf("\n❌ Invalid station!\n");
                continue;
            }
            
            findShortestRoute(src, dest, &result);
            result.fare = calculateFare(src, dest);
            displayRoute(&result);
            
        } else if (choice == 2) {
            displayAllStations();
            
        } else if (choice == 3) {
            char srcName[MAX_NAME], destName[MAX_NAME];
            
            printf("\n📍 From: ");
            fgets(srcName, MAX_NAME, stdin);
            srcName[strcspn(srcName, "\n")] = 0;
            
            printf("📍 To: ");
            fgets(destName, MAX_NAME, stdin);
            destName[strcspn(destName, "\n")] = 0;
            
            int src = findStationByName(srcName);
            int dest = findStationByName(destName);
            
            if (src == -1 || dest == -1) {
                printf("\n❌ Invalid station!\n");
                continue;
            }
            
            int fare = calculateFare(src, dest);
            printf("\n💰 Fare: ₹%d\n", fare);
            
        } else if (choice == 4) {
            char srcName[MAX_NAME], destName[MAX_NAME], type[20];
            
            printf("\n📍 From: ");
            fgets(srcName, MAX_NAME, stdin);
            srcName[strcspn(srcName, "\n")] = 0;
            
            printf("📍 To: ");
            fgets(destName, MAX_NAME, stdin);
            destName[strcspn(destName, "\n")] = 0;
            
            printf("🎫 Type (Single/Return): ");
            fgets(type, 20, stdin);
            type[strcspn(type, "\n")] = 0;
            
            int src = findStationByName(srcName);
            int dest = findStationByName(destName);
            
            if (src == -1 || dest == -1) {
                printf("\n❌ Invalid station!\n");
                continue;
            }
            
            bookTicket(src, dest, type);
            
        } else if (choice == 5) {
            displayFareChart();
            
        } else if (choice == 6) {
            char name[MAX_NAME];
            printf("\n📍 Station name: ");
            fgets(name, MAX_NAME, stdin);
            name[strcspn(name, "\n")] = 0;
            
            int id = findStationByName(name);
            if (id != -1) {
                displayStationInfo(id);
                displayNearbyStations(id);
            } else {
                printf("\n❌ Station not found!\n");
            }
            
        } else if (choice == 7) {
            displayLiveStatus();
            
        } else if (choice == 8) {
            displayPeakHours();
            
        } else if (choice == 9) {
            displayFirstLastTrain();
            
        } else if (choice == 10) {
            displayAccessibilityInfo();
            
        } else if (choice == 11) {
            displayParkingInfo();
            
        } else if (choice == 12) {
            displayEmergencyContacts();
            
        } else if (choice == 13) {
            displayMetroRules();
            
        } else if (choice == 14) {
            displayTicketHistory();
            
        } else if (choice == 15) {
            printf("\n🙏 Safe Journey!\n\n");
            break;
            
        } else {
            printf("\n❌ Invalid choice!\n");
        }
    }
    
    return 0;
}