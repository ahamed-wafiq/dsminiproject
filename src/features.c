#include <stdio.h>
#include "../include/metro.h"

void displayPeakHours() {
    printf("\n⏰ Peak Hours:\n");
    printf("   Morning: 08:00-10:30 AM\n");
    printf("   Evening: 05:30-08:30 PM\n");
    printf("\n✨ Off-Peak: Less crowded, better experience!\n");
}

void displayFirstLastTrain() {
    printf("\n🚇 First & Last Trains:\n");
    printf("   All Lines:\n");
    printf("   First: 05:30 AM\n");
    printf("   Last:  11:30 PM\n");
    printf("\n⏱️  Frequency: 5-10 minutes (peak), 10-15 minutes (off-peak)\n");
}

void displayAccessibilityInfo() {
    printf("\n♿ Accessibility Features:\n");
    printf("   ✅ Wheelchair ramps\n");
    printf("   ✅ Elevators at major stations\n");
    printf("   ✅ Tactile flooring\n");
    printf("   ✅ Priority seating\n");
    printf("   ✅ Audio announcements\n");
}

void displayParkingInfo() {
    printf("\n🅿️  Parking Information:\n");
    printf("   Available at:\n");
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].hasParking) {
            printf("   • %s\n", stations[i].name);
        }
    }
    printf("\n💰 Charges: ₹20/day (Two-wheelers), ₹50/day (Four-wheelers)\n");
}

void displayEmergencyContacts() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║           EMERGENCY CONTACTS                               ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n🚨 Emergency Services:\n");
    printf("   Police:         100\n");
    printf("   Ambulance:      108\n");
    printf("   Fire:           101\n");
    printf("\n📞 Mumbai Metro Helpline:\n");
    printf("   Customer Care:  1800-266-8766\n");
    printf("   Security:       022-26531111\n");
    printf("   Lost & Found:   022-26584054\n");
}

void displayMetroRules() {
    printf("\n📜 Metro Rules & Regulations:\n");
    printf("   ✅ Keep your ticket till exit\n");
    printf("   ✅ Stand on the right on escalators\n");
    printf("   ✅ Priority seating for elderly/disabled\n");
    printf("   ✅ No smoking inside premises\n");
    printf("   ❌ No eatables/drinks allowed\n");
    printf("   ❌ No pets (except guide dogs)\n");
    printf("   ❌ No photography without permission\n");
    printf("   ❌ No luggage over 25kg\n");
}