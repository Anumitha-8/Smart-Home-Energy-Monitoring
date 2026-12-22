# Smart Home Energy Monitoring System

## 1. Problem statement
Households use many electrical appliances, and it can be difficult to estimate their energy consumption and electricity cost. This C application stores appliance details, estimates daily energy usage, calculates the estimated bill, and provides alerts to encourage energy saving.

## 2. Features
- Add and display household appliances.
- Record estimated daily energy consumption.
- Store sample temperature or current readings using a union.
- Calculate estimated electricity cost.
- Set a monthly budget and electricity rate.
- Generate an energy report.
- Unique feature: budget warning and high-power appliance alert.
- Save appliance and reading information in text files so it is available the next time the program runs.

## 3. C concepts used
- Arrays: appliance and reading collections.
- Functions: separate functions for each operation.
- Pointers: structure pointers are used to add and process records.
- Structures: `Appliance`, `SensorReading`, and `EnergyReport`.
- Union: `SensorValue` stores either temperature or current in shared memory. `sensorType` identifies the active member.
- File handling: `FILE *`, `fopen()`, `fscanf()`, `fprintf()`, and `fclose()`.
- Storage classes: `auto` for local variables, `register` for loop counters, `static` for a record counter, and `extern` for shared settings.

## 4. Team module division
| Member | Files / module | Main work |
|---|---|---|
| Member 1 | `module1_appliances.c` | Add and display appliances |
| Member 2 | `module2_consumption.c` | Record and display consumption |
| Member 3 | `module3_billing.c` | Calculate electricity bill |
| Member 4 | `module4_reports.c` | Reports, budget settings and alerts |

`main.c`, `project.h`, and `config.c` connect the modules. Each member should understand, test, and upload their own contribution from their own GitHub account, as required by the assignment.

## 5. Files
- `main.c` - main menu and program entry point.
- `project.h` - structures, union, shared variables and function declarations.
- `config.c` - shared settings and file loading/saving.
- `module1_appliances.c` - appliance management.
- `module2_consumption.c` - consumption records.
- `module3_billing.c` - bill calculation.
- `module4_reports.c` - reports and alerts.
- `appliances.txt` and `readings.txt` - created automatically when data is saved.

## 6. Compile and run

### GCC (Windows, Linux or macOS)
Open a terminal in this project folder and run:

```bash
gcc main.c config.c module1_appliances.c module2_consumption.c module3_billing.c module4_reports.c -o smart_home
```

On Windows:

```bash
smart_home.exe
```

On Linux/macOS:

```bash
./smart_home
```

### Dev-C++
Create a console C project, add all six `.c` files and make sure `project.h` is in the same folder. Compile and run the project.

## 7. Energy calculation
Estimated daily energy consumption:

`Energy (kWh) = Power (W) x Usage hours per day / 1000`

Estimated electricity cost:

`Cost = Total energy (kWh) x Rate per kWh`

The program uses estimated appliance power and hours. It does not connect to physical smart meters or sensors. The temperature/current value is a sample input to demonstrate the union concept.

## 8. Test procedure
1. Run the program.
2. Select Appliance Management and add an appliance, for example `Fan`, power `75`, hours `8`.
3. Select Record Energy Consumption and enter that appliance ID, a day number, reading type `T` or `C`, and a sample value.
4. Open Electricity Bill to see estimated units and cost.
5. Open Energy Report and Alerts to view the budget and high-power warnings.
6. Exit. Reopen the program to check that saved records load from the text files.

## 9. GitHub Pages
GitHub Pages hosts static websites; it does not run a C console program in the browser. Publish this repository's README or add a separate `index.html` project information page for the GitHub Pages requirement. The C program should be demonstrated using GCC or Dev-C++.

## 10. Important academic note
This is a starter implementation. Your team should understand it, test it, and make changes based on your faculty's approval and your own design. Do not submit code you cannot explain. Add your own screenshots, team details, and presentation.
