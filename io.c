#include "io.h"
#include "waveform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dirent.h>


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
// This function is a bit long because it has to do all three
// phases and then the summary. I thought about splitting it
// into sub-functions but it was easier to keep it together so
// I could see what the output was going to look like.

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

    unsigned char flags_A = get_status_flags(clips_A, tol_A, dc_A);
    unsigned char flags_B = get_status_flags(clips_B, tol_B, dc_B);
    unsigned char flags_C = get_status_flags(clips_C, tol_C, dc_C);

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
    // print status byte in binary (8 bits)
    fprintf(fp, "Status byte:        ");
    int b;
    for (b = 7; b >= 0; b = b - 1) {
        if ((flags_A >> b) & 1) {
            fprintf(fp, "1");
        } else {
            fprintf(fp, "0");
        }
    }
    fprintf(fp, " (0x%02X)\n", flags_A);
    if (flags_A & FLAG_CLIP) fprintf(fp, "  -> clipping detected\n");
    if (flags_A & FLAG_TOL)  fprintf(fp, "  -> out of tolerance\n");
    if (flags_A & FLAG_DC)   fprintf(fp, "  -> DC offset present\n");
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
    fprintf(fp, "Status byte:        ");
    for (b = 7; b >= 0; b = b - 1) {
        if ((flags_B >> b) & 1) fprintf(fp, "1");
        else fprintf(fp, "0");
    }
    fprintf(fp, " (0x%02X)\n", flags_B);
    if (flags_B & FLAG_CLIP) fprintf(fp, "  -> clipping detected\n");
    if (flags_B & FLAG_TOL)  fprintf(fp, "  -> out of tolerance\n");
    if (flags_B & FLAG_DC)   fprintf(fp, "  -> DC offset present\n");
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
    fprintf(fp, "Status byte:        ");
    for (b = 7; b >= 0; b = b - 1) {
        if ((flags_C >> b) & 1) fprintf(fp, "1");
        else fprintf(fp, "0");
    }
    fprintf(fp, " (0x%02X)\n", flags_C);
    if (flags_C & FLAG_CLIP) fprintf(fp, "  -> clipping detected\n");
    if (flags_C & FLAG_TOL)  fprintf(fp, "  -> out of tolerance\n");
    if (flags_C & FLAG_DC)   fprintf(fp, "  -> DC offset present\n");
    fprintf(fp, "\n");

    // ---- top 5 biggest samples (uses bubble sort) ----
    // Make a copy of phase A voltages into a plain double array
    // so we can sort them without messing up the main data
    double sorted[MAX_SAMPLES];
    int i;
    for (i = 0; i < n; i = i + 1) {
        sorted[i] = samples[i].phase_A_voltage;
    }
    bubble_sort_by_abs(sorted, n);

    fprintf(fp, "Top 5 Phase A samples by absolute value:\n");
    for (i = 0; i < 5 && i < n; i = i + 1) {
        fprintf(fp, "  %d. %.4f V\n", i + 1, sorted[i]);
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

    unsigned char all_flags = flags_A | flags_B | flags_C;
    fprintf(fp, "Combined status flags: 0x%02X\n", all_flags);

    fprintf(fp, "\nVerdict: ");
    if (all_flags == 0) {
        fprintf(fp, "OK, everything looks fine\n");
    } else if (all_flags & FLAG_CLIP) {
        fprintf(fp, "PROBLEM - the signal is clipping\n");
    } else if (all_flags & FLAG_TOL) {
        fprintf(fp, "PROBLEM - out of tolerance\n");
    } else {
        fprintf(fp, "Warning - some status flags are set\n");
    }

    fprintf(fp, "\n=================================================\n");

    fclose(fp);
    return 0;
}


// ============================================================
// Batch mode - process every CSV in a folder (Distinction)
// ============================================================

int process_directory(char *dirname) {

    DIR *d = opendir(dirname);
    if (d == NULL) {
        printf("ERROR: could not open directory '%s'\n", dirname);
        return 1;
    }

    // allocate one big buffer we'll reuse for each file
    struct WaveformSample *samples = malloc(MAX_SAMPLES * sizeof(struct WaveformSample));
    if (samples == NULL) {
        printf("ERROR: could not allocate memory\n");
        closedir(d);
        return 1;
    }

    int files_done = 0;
    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {

        // only process files that end in .csv
        int len = strlen(entry->d_name);
        if (len < 4) continue;
        if (strcmp(entry->d_name + len - 4, ".csv") != 0) continue;

        // build the input path like "dir/file.csv"
        char input_path[300];
        sprintf(input_path, "%s/%s", dirname, entry->d_name);

        // build the output path like "dir/file_results.txt"
        // we need to chop off the ".csv" and put "_results.txt"
        char output_path[300];
        char basename[200];
        strcpy(basename, entry->d_name);
        basename[len - 4] = '\0';  // chop the .csv off
        sprintf(output_path, "%s/%s_results.txt", dirname, basename);

        printf("\nProcessing: %s\n", input_path);
        int n = load_csv(input_path, samples);
        if (n > 0) {
            write_report(output_path, input_path, samples, n);
            printf("Wrote: %s\n", output_path);
            files_done = files_done + 1;
        }
    }

    free(samples);
    closedir(d);

    printf("\nDone. Processed %d file(s).\n", files_done);
    return 0;
}
