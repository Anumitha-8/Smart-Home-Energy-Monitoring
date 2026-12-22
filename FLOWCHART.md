# Algorithm / Flowchart

```text
START
  |
Load appliance and reading files
  |
Display main menu
  |
  +--> 1. Appliance Management
  |       Add appliance / Display appliances
  |
  +--> 2. Consumption Module
  |       Select appliance
  |       Enter day and sample sensor value
  |       Calculate kWh and save reading
  |
  +--> 3. Electricity Bill
  |       Add all recorded kWh
  |       Calculate cost = units x rate
  |       Compare cost with budget
  |
  +--> 4. Reports and Alerts
  |       Generate totals
  |       Check high-power appliances
  |       Show budget / power alerts
  |
  +--> 5. Exit
          Save all records
          |
         STOP
```

## Algorithm
1. Start the program.
2. Load saved appliance and consumption records from text files.
3. Display the main menu.
4. If appliance management is selected, add or display appliance details.
5. If consumption recording is selected, find the appliance, accept a day and sample sensor reading, calculate estimated kWh, and save the record.
6. If billing is selected, add recorded kWh values and multiply by the electricity rate.
7. If reports are selected, calculate totals and check the monthly budget and high-power appliances.
8. If exit is selected, save the records and stop.
