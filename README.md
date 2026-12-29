# thermofluids-cycle-visualizer
What it does: Calculates the efficiency of an ideal Brayton cycle (gas turbine) and Rankine cycle (steam power plant), shows bar charts for the Rankine results and saves both trends to results.csv.

How to run it: gcc main.c -o cycles -lm, then ./cycles

What I found: Brayton efficiency rises from 32.7% to 57.5% as the pressure ratio goes from 4 to 20. Rankine efficiency rises from 30.3% to 37.5% as boiler pressure goes from 2000 to 10000 kPa, with smaller gains at higher pressure.

What it leaves out: Friction, heat losses and pump work, so real plants are less efficient.
