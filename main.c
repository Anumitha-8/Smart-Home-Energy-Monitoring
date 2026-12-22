#include <stdio.h>
#include "project.h"

/* Shared arrays are defined once here and used by other source files. */
Appliance appliances[MAX_APPLIANCES];
int applianceCount = 0;

SensorReading readings[MAX_READINGS];
int readingCount = 0;

int main(void)
{
    int choice;

    loadData();

    do {
        printf("\n====================================\n");
        printf(" SMART HOME ENERGY MONITORING SYSTEM\n");
        printf("====================================\n");
        printf("1. Appliance Management\n");
        printf("2. Record Energy Consumption\n");
        printf("3. Electricity Bill\n");
        printf("4. Energy Report and Alerts\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                applianceMenu();
                break;
            case 2:
                consumptionMenu();
                break;
            case 3:
                billingMenu();
                break;
            case 4:
                reportMenu();
                break;
            case 5:
                saveAppliances();
                saveReadings();
                printf("Data saved. Thank you!\n");
                break;
            default:
                printf("Please select a valid option.\n");
        }
    } while (choice != 5);

    return 0;
}
