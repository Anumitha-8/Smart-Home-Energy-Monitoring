#include <stdio.h>
#include "project.h"

void addAppliance(void)
{
    Appliance *ptr;
    int i;

    if (applianceCount >= MAX_APPLIANCES) {
        printf("Appliance list is full.\n");
        return;
    }

    ptr = &appliances[applianceCount];

    printf("Enter appliance ID: ");
    scanf("%d", &ptr->id);

    for (i = 0; i < applianceCount; i++) {
        if (appliances[i].id == ptr->id) {
            printf("This ID already exists.\n");
            return;
        }
    }

    printf("Enter appliance name (one word): ");
    scanf("%39s", ptr->name);
    printf("Enter power rating in watts: ");
    scanf("%f", &ptr->powerW);
    printf("Enter average usage hours per day: ");
    scanf("%d", &ptr->hoursPerDay);

    if (ptr->powerW <= 0 || ptr->hoursPerDay < 0 || ptr->hoursPerDay > 24) {
        printf("Invalid power or hours. Appliance was not added.\n");
        return;
    }

    ptr->active = 1;
    applianceCount++;
    saveAppliances();
    printf("Appliance added successfully.\n");
}

void displayAppliances(void)
{
    int i;

    if (applianceCount == 0) {
        printf("No appliances registered.\n");
        return;
    }

    printf("\nID   Name                 Power(W)   Hours/day   Status\n");
    printf("-------------------------------------------------------\n");

    for (i = 0; i < applianceCount; i++) {
        printf("%-4d %-20s %-10.2f %-11d %s\n",
               appliances[i].id, appliances[i].name,
               appliances[i].powerW, appliances[i].hoursPerDay,
               appliances[i].active ? "Active" : "Inactive");
    }
}

void applianceMenu(void)
{
    int choice;

    do {
        printf("\n--- APPLIANCE MANAGEMENT ---\n");
        printf("1. Add appliance\n");
        printf("2. Display appliances\n");
        printf("3. Back to main menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addAppliance(); break;
            case 2: displayAppliances(); break;
            case 3: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
}
