#ifndef PROJECT_H
#define PROJECT_H

#define MAX_APPLIANCES 100
#define MAX_READINGS 500
#define NAME_LENGTH 40

typedef union {
    float temperature;   /* Active when sensorType is 'T' */
    float current;       /* Active when sensorType is 'C' */
} SensorValue;

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float powerW;
    int hoursPerDay;
    int active;
} Appliance;

typedef struct {
    int applianceId;
    int day;
    char sensorType;     /* T = temperature, C = current */
    SensorValue sensor;
    float unitsKWh;
} SensorReading;

typedef struct {
    float totalUnits;
    float totalCost;
    float budget;
    int highPowerCount;
} EnergyReport;

/* Shared data */
extern Appliance appliances[MAX_APPLIANCES];
extern int applianceCount;
extern SensorReading readings[MAX_READINGS];
extern int readingCount;

/* Shared settings: defined in config.c and accessed using extern */
extern float electricityRate;
extern float monthlyBudget;

/* File handling */
void loadData(void);
void saveAppliances(void);
void saveReadings(void);

/* Module 1: appliance management */
void applianceMenu(void);
void addAppliance(void);
void displayAppliances(void);

/* Module 2: consumption recording */
void consumptionMenu(void);
void recordConsumption(void);
void displayReadings(void);

/* Module 3: energy cost and billing */
void billingMenu(void);
float calculateEnergyCost(float units);

/* Module 4: reports and unique alerts */
void reportMenu(void);
void generateReport(void);
void updateBudgetAndRate(void);

#endif
