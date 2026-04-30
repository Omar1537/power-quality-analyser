#include "io.h"
#include "waveform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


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


// ============================================================
// Write the report to a file
// ============================================================
// This function does all three phases and then a summary.

int write_report(char *filename, char *source, struct WaveformSample *samples, int n) {

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("ERROR: could not open output file\n");
        return 1;
    }

    // compute everything first so we can print it neatly
    double rms_A = compute_rms_A(samples, n);
    double rms_B = compute_rms_B(samples, n);
    double rms_C = compute_rms_C(samples, n);

    double p2p_A = compute_p2p_A(samples, n);
    double p2p_B = compute_p2p_B(samples, n);
    double p2p_C = compute_p2p_C(samples, n);

    double dc_A = compute_dc_A(samples, n);
    double dc_B = compute_dc_B(samples, n);
    double dc_C = compute_dc_C(samples, n);

    double var_A = compute_variance_A(samples, n);
    double var_B = compute_variance_B(samples, n);
    double var_C = compute_variance_C(samples, n);

    int clips_A = count_clipping_A(samples, n);
    int clips_B = count_clipping_B(samples, n);
    int clips_C = count_clipping_C(samples, n);

    int tol_A = check_tolerance(rms_A);
    int tol_B = check_tolerance(rms_B);
    int tol_C = check_tolerance(rms_C);

    // ---- header ----
    fprintf(fp, "=================================================\n");
    fprintf(fp, "   POWER QUALITY ANALYSIS REPORT\n");
    fprintf(fp, "=================================================\n");
    fprintf(fp, "\n");
    fprintf(fp, "Source file: %s\n", source);
    fprintf(fp, "Number of samples: %d\n", n);
    fprintf(fp, "\n");

    // ---- phase A ----
    fprintf(fp, "----- PHASE A -----\n");
    fprintf(fp, "RMS voltage:        %.4f V\n", rms_A);
    fprintf(fp, "Peak to peak:       %.4f V\n", p2p_A);
    fprintf(fp, "DC offset (mean):   %.4f V\n", dc_A);
    fprintf(fp, "Variance:           %.4f V^2\n", var_A);
    fprintf(fp, "Std deviation:      %.4f V\n", sqrt(var_A));
    fprintf(fp, "Clipping events:    %d\n", clips_A);
    if (tol_A == 1) {
        fprintf(fp, "In tolerance:       YES\n");
    } else {
        fprintf(fp, "In tolerance:       NO\n");
    }
    fprintf(fp, "\n");

    // ---- phase B ----
    fprintf(fp, "----- PHASE B -----\n");
    fprintf(fp, "RMS voltage:        %.4f V\n", rms_B);
    fprintf(fp, "Peak to peak:       %.4f V\n", p2p_B);
    fprintf(fp, "DC offset (mean):   %.4f V\n", dc_B);
    fprintf(fp, "Variance:           %.4f V^2\n", var_B);
    fprintf(fp, "Std deviation:      %.4f V\n", sqrt(var_B));
    fprintf(fp, "Clipping events:    %d\n", clips_B);
    if (tol_B == 1) {
        fprintf(fp, "In tolerance:       YES\n");
    } else {
        fprintf(fp, "In tolerance:       NO\n");
    }
    fprintf(fp, "\n");

    // ---- phase C ----
    fprintf(fp, "----- PHASE C -----\n");
    fprintf(fp, "RMS voltage:        %.4f V\n", rms_C);
    fprintf(fp, "Peak to peak:       %.4f V\n", p2p_C);
    fprintf(fp, "DC offset (mean):   %.4f V\n", dc_C);
    fprintf(fp, "Variance:           %.4f V^2\n", var_C);
    fprintf(fp, "Std deviation:      %.4f V\n", sqrt(var_C));
    fprintf(fp, "Clipping events:    %d\n", clips_C);
    if (tol_C == 1) {
        fprintf(fp, "In tolerance:       YES\n");
    } else {
        fprintf(fp, "In tolerance:       NO\n");
    }
    fprintf(fp, "\n");

    // ---- summary ----
    fprintf(fp, "----- SUMMARY -----\n");
    int total_clips = clips_A + clips_B + clips_C;
    fprintf(fp, "Total clipping events: %d\n", total_clips);

    if (tol_A && tol_B && tol_C) {
        fprintf(fp, "All phases in tolerance: YES\n");
    } else {
        fprintf(fp, "All phases in tolerance: NO\n");
    }

    fprintf(fp, "\n=================================================\n");

    fclose(fp);
    return 0;
}
