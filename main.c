#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "waveform.h"
#include "io.h"


// Print usage message when the user gets the command wrong
void print_usage() {
    printf("\n");
    printf("Usage:\n");
    printf("  analyser <file.csv>             analyse one file -> results.txt\n");
    printf("  analyser <file.csv> <out.txt>   analyse one file -> out.txt\n");
    printf("  analyser --batch <folder>       analyse every .csv in folder\n");
    printf("\n");
}


int main(int argc, char *argv[]) {

    // Check we got at least one argument
    if (argc < 2) {
        printf("ERROR: you need to give a filename\n");
        print_usage();
        return 1;
    }

    // --- help flag ---
    if (strcmp(argv[1], "--help") == 0) {
        print_usage();
        return 0;
    }

    // --- batch mode ---
    if (strcmp(argv[1], "--batch") == 0) {
        if (argc < 3) {
            printf("ERROR: --batch needs a folder name\n");
            print_usage();
            return 1;
        }
        return process_directory(argv[2]);
    }

    // --- single file mode ---
    char *input_file = argv[1];
    char *output_file;
    if (argc >= 3) {
        output_file = argv[2];
    } else {
        output_file = "results.txt";
    }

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
        // loading failed, free the memory and exit
        free(samples);
        return 1;
    }

    // Write out the report
    int result = write_report(output_file, input_file, samples, n);

    // Don't forget to free the memory we got from malloc!
    free(samples);

    if (result == 0) {
        printf("Report written to: %s\n", output_file);
    }

    return result;
}
