
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Parcel weight limits */
#define MIN_WEIGHT 1
#define MAX_WEIGHT 30

/* Destination zones */
#define TOWN_ZONE 1
#define FAR_ZONE 3

/* Delivery options */
#define STANDARD 0
#define EXPRESS 1

int readWholeNumber(const char *prompt, int minimum,
                    int maximum, int *number)
{
    char line[80];
    char *end;
    long value;

    printf("%s", prompt);

    if (fgets(line, sizeof line, stdin) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL && !feof(stdin))
        return 0;

    errno = 0;
    value = strtol(line, &end, 10);

    if (end == line || errno == ERANGE ||
        value < minimum || value > maximum)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
        return 0;

    *number = (int)value;
    return 1;
}

int readParcelDetails(int *weight, int *zone, int *delivery)
{
    if (!readWholeNumber(
        "Enter parcel weight in kg (1-30): ",
        MIN_WEIGHT, MAX_WEIGHT, weight)) {

        printf("Invalid parcel weight.\n");
        return 0;
    }

    if (!readWholeNumber(
        "Enter destination zone (1 = town, 2 = nearby, 3 = far): ",
        TOWN_ZONE, FAR_ZONE, zone)) {

        printf("Invalid destination zone.\n");
        return 0;
    }

    if (!readWholeNumber(
        "Express delivery (1 = yes, 0 = no): ",
        STANDARD, EXPRESS, delivery)) {

        printf("Invalid delivery option.\n");
        return 0;
    }

    return 1;
}

int main(void)
{
    int weight, zone, delivery;

    printf("================================\n");
    printf("       PARCEL DELIVERY SYSTEM\n");
    printf("================================\n");

    if (readParcelDetails(&weight, &zone, &delivery)) {

        printf("\nParcel details successfully recorded!\n");

        printf("Weight: %d kg\n", weight);

        printf("Destination: ");

        switch (zone) {
            case 1:
                printf("Town\n");
                break;
            case 2:
                printf("Nearby\n");
                break;
            case 3:
                printf("Far\n");
                break;
        }

        printf("Delivery: %s\n",
               delivery == EXPRESS ? "Express" : "Standard");

    } else {
        printf("\nPlease restart and enter valid details.\n");
    }

    return 0;
}
