#include <stdio.h>
#include "project.h"

/* static variable retains its value between calls to recordConsumption(). */
static int totalRecordsAdded = 0;

void recordConsumption(void)
{
    int id, day, i, found = 0;
    char type;
    float sensorInput;
    Appliance *appliancePtr = NULL;
    SensorReading *readingPtr;

    if (readingCount >= MAX_READINGS) {
        printf("Reading storage is full.\n");
        return;
    }

    printf("Enter appliance ID: ");
    scanf("%d", &id);

    for (i = 0; i < applianceCount; i++) {
        if (appliances[i].id == id && appliances[i].active == 1) {
            appliancePtr = &appliances[i];
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Active appliance not found. Add it first.\n");
        return;
    }

    printf("Enter day number (1-31): ");
    scanf("%d", &day);
    if (day < 1 || day > 31) {
        printf("Invalid day.\n");
        return;
    }

    printf("Choose sample reading type (T = temperature, C = current): ");
    scanf(" %c", &type);
    if (type != 'T' && type != 't' && type != 'C' && type != 'c') {
        printf("Invalid reading type.\n");
        return;
    }

    printf("Enter sample value (temperature in C or current in A): ");
    scanf("%f", &sensorInput);

    readingPtr = &readings[readingCount];
    readingPtr->applianceId = id;
    readingPtr->day = day;

    if (type == 'T' || type == 't') {
        readingPtr->sensorType = 'T';
        readingPtr->sensor.temperature = sensorInput;
    } else {
        readingPtr->sensorType = 'C';
        readingPtr->sensor.current = sensorInput;
    }

    /* Estimated daily energy = power (W) x hours / 1000. */
    readingPtr->unitsKWh = (appliancePtr->powerW * appliancePtr->hoursPerDay) / 1000.0f;

    readingCount++;
    totalRecordsAdded++;
    saveReadings();

    printf("Consumption recorded: %.3f kWh\n", readingPtr->unitsKWh);
    printf("Records added during this run: %d\n", totalRecordsAdded);
}

void displayReadings(void)
{
    int i;

    if (readingCount == 0) {
        printf("No consumption readings available.\n");
        return;
    }

    printf("\nAppliance ID  Day  Type  Sensor value  Energy(kWh)\n");
    printf("---------------------------------------------------\n");

    for (i = 0; i < readingCount; i++) {
        if (readings[i].sensorType == 'T') {
            printf("%-13d %-4d T     %-13.2f %.3f\n",
                   readings[i].applianceId, readings[i].day,
                   readings[i].sensor.temperature, readings[i].unitsKWh);
        } else {
            printf("%-13d %-4d C     %-13.2f %.3f\n",
                   readings[i].applianceId, readings[i].day,
                   readings[i].sensor.current, readings[i].unitsKWh);
        }
    }
}

void consumptionMenu(void)
{
    int choice;

    do {
        printf("\n--- CONSUMPTION MODULE ---\n");
        printf("1. Record consumption\n");
        printf("2. View all readings\n");
        printf("3. Back to main menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: recordConsumption(); break;
            case 2: displayReadings(); break;
            case 3: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
}
