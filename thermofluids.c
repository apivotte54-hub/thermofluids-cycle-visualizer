/*
 * Name: Aiden Pivotte
 * Purpose: Thermofluids Cycle visualizer
 */
 
#include <stdio.h>
#include <math.h>

void draw_bar(double percent);


int main(void)
{
    /* BRAYTON CYCLE (gas turbine) */
    double inlet_temp;          // air coming in (K)
    double compressor_temp;     // air after squeezing (K)
    double max_temp;            // air after heating (K)
    double exhaust_temp;        // air after the turbine (K)
    double pressure_ratio;      // pressure after / pressure before
    double brayton_efficiency;  

    printf("Starting air temperature in K: ");
    scanf("%lf", &inlet_temp);

    printf("Hottest temperature in K: ");
    scanf("%lf", &max_temp);

    printf("Pressure ratio: ");
    scanf("%lf", &pressure_ratio);

    // squeezing heats the air, expanding cools it 
    compressor_temp = inlet_temp * pow(pressure_ratio, (1.4 - 1) / 1.4);
    exhaust_temp = max_temp / pow(pressure_ratio, (1.4 - 1) / 1.4);

    // efficiency = 1 - (heat wasted / heat added)
    brayton_efficiency = 1 - (exhaust_temp - inlet_temp) / (max_temp - compressor_temp);

    printf("After compressor: %.1f K\n", compressor_temp);
    printf("After turbine: %.1f K\n", exhaust_temp);
    printf("Efficiency: %.1f%%\n", brayton_efficiency * 100);

    /* ---------- RANKINE CYCLE (steam power plant) ---------- */
    // steam table values, energy in kJ/kg
    double boiler_pressure[3] = {2000, 6000, 10000};        // kPa
    double boiler_energy[3]   = {2798.3, 2784.6, 2725.5};   // steam leaving boiler
    double turbine_energy[3]  = {2007.5, 1863.5, 1776.0};   // steam leaving turbine
    double water_energy = 191.8;                            // water before the pump

    printf("\nRankine efficiency vs boiler pressure (kPa)\n");
    for (int i = 0; i < 3; i++) {
        double turbine_work = boiler_energy[i] - turbine_energy[i];  // what we get
        double heat_added = boiler_energy[i] - water_energy;         // what we pay

        printf("%5.0f | ", boiler_pressure[i]);
        draw_bar(turbine_work / heat_added * 100);
    }
    
     /*SAVE RESULTS TO A FILE*/

    // create results.csv
    FILE *outfile = fopen("results.csv", "w");

    // stop the program if the file couldn't be made
    if (outfile == NULL) {
        printf("Could not create results.csv\n");
        return 1;
    }

    // Brayton table: column headings first
    fprintf(outfile, "Pressure ratio,Brayton efficiency\n");

    // try ratios 4, 8, 12, 16 and 20
    for (int ratio = 4; ratio <= 20; ratio += 4) {
      
        double efficiency = 1 - 1 / pow(ratio, (1.4 - 1) / 1.4);

        // write one row, the comma separates the columns
        fprintf(outfile, "%d,%.1f\n", ratio, efficiency * 100);
    }

    // Rankine table: blank line, then headings
    fprintf(outfile, "\nBoiler kPa,Rankine efficiency\n");

    // one row for each of the three boiler pressures
    for (int i = 0; i < 3; i++) {
        // turbine work divided by boiler heat
        double efficiency = (boiler_energy[i] - turbine_energy[i])
                          / (boiler_energy[i] - water_energy);

        fprintf(outfile, "%.0f,%.1f\n", boiler_pressure[i], efficiency * 100);
    }

    // close the file so everything is saved
    fclose(outfile);
    printf("\nSaved results.csv\n");

    return 0;
}

void draw_bar(double percent)
{
    int symbolCount;
    for(symbolCount = 0; symbolCount < percent; symbolCount++)
    {
        printf("#");
        
    }
    printf(" %.1f%%\n", percent);
}