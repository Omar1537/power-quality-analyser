#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "waveform.h"
#include "io.h"


int main(int argc, char *argv[]) {

    // Check we got at least one argument
    if (argc < 2) {
        printf("ERROR: you need to give a filename\n");
        printf("Usage: analyser <file.csv>\n");
        return 1;
    }

    char *input_file = argv[1];

    // Allocate memory for the samples array using malloc
    // We ask for MAX_SAMPLES slots of WaveformSample size
    struct WaveformSample *samples = malloc(MAX_SAMPLES * sizeof(struct WaveformSample));
    if (samples == NULL) {
        printf("ERROR: could not allocate memory\n");
        return 1;
    }

    // Load the CSV file
    int n = load_csv(input_file, samples);
    if (n < 0) {
        free(samples);
        return 1;
    }

    // Compute the metrics for each phase
    double rms_A = compute_rms_A(samples, n);
    double rms_B = compute_rms_B(samples, n);
    double rms_C = compute_rms_C(samples, n);

    double p2p_A = compute_p2p_A(samples, n);
    double p2p_B = compute_p2p_B(samples, n);
    double p2p_C = compute_p2p_C(samples, n);

    double dc_A = compute_dc_A(samples, n);
    double dc_B = compute_dc_B(samples, n);
    double dc_C = compute_dc_C(samples, n);

    int clips_A = count_clipping_A(samples, n);
    int clips_B = count_clipping_B(samples, n);
    int clips_C = count_clipping_C(samples, n);

    int tol_A = check_tolerance(rms_A);
    int tol_B = check_tolerance(rms_B);
    int tol_C = check_tolerance(rms_C);

    // Print results
    printf("\n----- PHASE A -----\n");
    printf("RMS voltage:        %.4f V\n", rms_A);
    printf("Peak to peak:       %.4f V\n", p2p_A);
    printf("DC offset (mean):   %.4f V\n", dc_A);
    printf("Clipping events:    %d\n", clips_A);
    printf("In tolerance:       %s\n", tol_A ? "YES" : "NO");

    printf("\n----- PHASE B -----\n");
    printf("RMS voltage:        %.4f V\n", rms_B);
    printf("Peak to peak:       %.4f V\n", p2p_B);
    printf("DC offset (mean):   %.4f V\n", dc_B);
    printf("Clipping events:    %d\n", clips_B);
    printf("In tolerance:       %s\n", tol_B ? "YES" : "NO");

    printf("\n----- PHASE C -----\n");
    printf("RMS voltage:        %.4f V\n", rms_C);
    printf("Peak to peak:       %.4f V\n", p2p_C);
    printf("DC offset (mean):   %.4f V\n", dc_C);
    printf("Clipping events:    %d\n", clips_C);
    printf("In tolerance:       %s\n", tol_C ? "YES" : "NO");

    // Don't forget to free the memory we got from malloc!
    free(samples);

    return 0;
}
