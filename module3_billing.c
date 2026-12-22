#include <stdio.h>
#include "project.h"

/* Uses the shared electricityRate variable declared as extern in project.h. */
float calculateEnergyCost(float units)
{
    return units * electricityRate;
}

void billingMenu(void)
{
    float totalUnits = 0.0f;
    float bill;
    register int counter;

    for (counter = 0; counter < readingCount; counter++) {
        totalUnits += readings[counter].unitsKWh;
    }

    bill = calculateEnergyCost(totalUnits);

    printf("\n--- ELECTRICITY BILL ---\n");
    printf("Total recorded energy : %.3f kWh\n", totalUnits);
    printf("Rate per unit         : Rs. %.2f\n", electricityRate);
    printf("Estimated bill        : Rs. %.2f\n", bill);
    printf("Monthly budget        : Rs. %.2f\n", monthlyBudget);

    if (bill > monthlyBudget)
        printf("Alert: Estimated bill is above the budget.\n");
    else
        printf("Good: Estimated bill is within the budget.\n");
}
