#include "io.h"
#include "waveform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// ============================================================
// Load the CSV file into the samples array
// ============================================================

int load_csv(char *filename, struct WaveformSample *samples) {

    printf("Loading file: %s\n", filename);

    // open the file for reading
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERROR: could not open file '%s'\n", filename);
        return -1;
    }

    // skip the header line (read it into a buffer and throw away)
    char header[500];
    if (fgets(header, 500, fp) == NULL) {
        printf("ERROR: file is empty\n");
        fclose(fp);
        return -1;
    }

    // now read the data rows one by one using fscanf
    // the format string has 8 %lf separated by commas
    int count = 0;
    while (count < MAX_SAMPLES) {
        int result = fscanf(fp, "%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
                            &samples[count].timestamp,
                            &samples[count].phase_A_voltage,
                            &samples[count].phase_B_voltage,
                            &samples[count].phase_C_voltage,
                            &samples[count].line_current,
                            &samples[count].frequency,
                            &samples[count].power_factor,
                            &samples[count].thd_percent);

        // fscanf returns the number of fields it read successfully
        // if it's 8 we got a whole row
        // if it's EOF we're done
        // anything else is a problem
        if (result == 8) {
            count = count + 1;
        } else if (result == EOF) {
            break;
        } else {
            printf("WARNING: bad row at line %d, skipping\n", count + 2);
            // read and throw away the rest of the line so we don't get stuck
            char junk[500];
            fgets(junk, 500, fp);
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("ERROR: no data rows were read\n");
        return -1;
    }

    printf("Loaded %d samples OK\n", count);
    return count;
}
