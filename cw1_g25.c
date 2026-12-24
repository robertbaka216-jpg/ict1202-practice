#include <stdio.h>

#include "parcel.h"

int main(void)
{
    int weight, zone, delivery;
    int weightCharge, zoneCharge, expressFee, total;
    const char *weightBand;
    const char *zoneName;
    const char *expressName;

    printf("BODA-BODA FARE CALCULATOR - PARCEL DELIVERY\n");
    printf("Client: The chairperson of a boda-boda stage\n");
    printf("Group: Day Group 25 (D-G25) | Case 5, Version E\n\n");

    if (!readParcelDetails(&weight, &zone, &delivery)) {
        return 1;
    }

    weightCharge = calculateWeightCharge(weight);
    zoneCharge = calculateZoneCharge(zone);
    expressFee = calculateExpressFee(delivery);
    total = weightCharge + zoneCharge + expressFee;

    if (weight <= MAX_LIGHT_WEIGHT) {
        weightBand = "Light (1-5 kg)";
    } else if (weight <= MAX_MEDIUM_WEIGHT) {
        weightBand = "Medium (6-15 kg)";
    } else {
        weightBand = "Heavy (16-30 kg)";
    }

    if (zone == TOWN_ZONE) {
        zoneName = "Within town";
    } else if (zone == NEARBY_ZONE) {
        zoneName = "Nearby";
    } else {
        zoneName = "Far";
    }

    expressName = delivery == EXPRESS ? "Yes" : "No";

    printf("\n----------------------------------------\n");
    printf("          PARCEL DELIVERY SLIP\n");
    printf("----------------------------------------\n");
    printf("%-18s %d kg\n", "Weight", weight);
    printf("%-18s %s\n", "Weight band", weightBand);
    printf("%-18s UGX %6d\n", "Weight charge", weightCharge);
    printf("%-18s %s\n", "Destination zone", zoneName);
    printf("%-18s UGX %6d\n", "Zone charge", zoneCharge);
    printf("%-18s %s\n", "Express delivery", expressName);
    printf("%-18s UGX %6d\n", "Express fee", expressFee);
    printf("----------------------------------------\n");
    printf("%-18s UGX %6d\n", "TOTAL FARE", total);
    printf("----------------------------------------\n");

    return 0;
}
