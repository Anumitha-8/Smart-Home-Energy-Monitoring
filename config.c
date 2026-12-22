#include <stdio.h>
#include "project.h"

/* These settings are shared with other .c files through extern declarations. */
float electricityRate = 6.50f;  /* Example rate per kWh; edit for your area */
float monthlyBudget = 1000.00f;

void loadData(void)
{
    FILE *fp;
    Appliance item;
    SensorReading reading;

    fp = fopen("appliances.txt", "r");
    if (fp != NULL) {
        while (applianceCount < MAX_APPLIANCES &&
               fscanf(fp, "%d|%39[^|]|%f|%d|%d",
                      &item.id, item.name, &item.powerW,
                      &item.hoursPerDay, &item.active) == 5) {
            appliances[applianceCount++] = item;
        }
        fclose(fp);
    }

    fp = fopen("readings.txt", "r");
    if (fp != NULL) {
        while (readingCount < MAX_READINGS &&
               fscanf(fp, "%d|%d| %c|%f|%f",
                      &reading.applianceId, &reading.day,
                      &reading.sensorType,
                      &reading.sensor.temperature,
                      &reading.unitsKWh) == 5) {
            readings[readingCount++] = reading;
        }
        fclose(fp);
    }
}

void saveAppliances(void)
{
    FILE *fp = fopen("appliances.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Could not save appliance data.\n");
        return;
    }

    for (i = 0; i < applianceCount; i++) {
        fprintf(fp, "%d|%s|%.2f|%d|%d\n",
                appliances[i].id, appliances[i].name,
                appliances[i].powerW, appliances[i].hoursPerDay,
                appliances[i].active);
    }
    fclose(fp);
}

void saveReadings(void)
{
    FILE *fp = fopen("readings.txt", "w");
    int i;
    float sensorValue;

    if (fp == NULL) {
        printf("Could not save reading data.\n");
        return;
    }

    for (i = 0; i < readingCount; i++) {
        if (readings[i].sensorType == 'T')
            sensorValue = readings[i].sensor.temperature;
        else
            sensorValue = readings[i].sensor.current;

        fprintf(fp, "%d|%d|%c|%.2f|%.3f\n",
                readings[i].applianceId, readings[i].day,
                readings[i].sensorType, sensorValue,
                readings[i].unitsKWh);
    }
    fclose(fp);
}
