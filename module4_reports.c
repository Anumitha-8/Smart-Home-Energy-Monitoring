#include <stdio.h>
#include "project.h"

void generateReport(void)
{
    EnergyReport report = {0};
    int i;
    register int counter;

    report.budget = monthlyBudget;

    for (counter = 0; counter < readingCount; counter++) {
        report.totalUnits += readings[counter].unitsKWh;
    }

    report.totalCost = calculateEnergyCost(report.totalUnits);

    for (i = 0; i < applianceCount; i++) {
        if (appliances[i].powerW >= 1000.0f)
            report.highPowerCount++;
    }

    printf("\n========== ENERGY REPORT ==========\n");
    printf("Registered appliances : %d\n", applianceCount);
    printf("Consumption records   : %d\n", readingCount);
    printf("Total energy           : %.3f kWh\n", report.totalUnits);
    printf("Estimated cost         : Rs. %.2f\n", report.totalCost);
    printf("Monthly budget         : Rs. %.2f\n", report.budget);
    printf("High-power appliances  : %d\n", report.highPowerCount);

    /* Unique feature: budget warning and high-power appliance alert. */
    if (report.totalCost > report.budget)
        printf("BUDGET ALERT: Reduce usage to stay within your budget.\n");
    else
        printf("BUDGET STATUS: You are within your budget.\n");

    if (report.highPowerCount > 0) {
        printf("POWER ALERT: Check appliances rated at 1000 W or more.\n");
        for (i = 0; i < applianceCount; i++) {
            if (appliances[i].powerW >= 1000.0f)
                printf(" - %s (%.0f W)\n", appliances[i].name, appliances[i].powerW);
        }
    }
    printf("===================================\n");
}

void updateBudgetAndRate(void)
{
    auto float newBudget;
    auto float newRate;

    printf("Enter monthly budget (Rs.): ");
    scanf("%f", &newBudget);
    printf("Enter electricity rate per kWh (Rs.): ");
    scanf("%f", &newRate);

    if (newBudget <= 0 || newRate <= 0) {
        printf("Values must be greater than zero. Settings unchanged.\n");
        return;
    }

    monthlyBudget = newBudget;
    electricityRate = newRate;
    printf("Budget and electricity rate updated.\n");
}

void reportMenu(void)
{
    int choice;

    do {
        printf("\n--- REPORT AND ALERT MODULE ---\n");
        printf("1. Generate energy report\n");
        printf("2. Update budget and electricity rate\n");
        printf("3. Back to main menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: generateReport(); break;
            case 2: updateBudgetAndRate(); break;
            case 3: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
}
