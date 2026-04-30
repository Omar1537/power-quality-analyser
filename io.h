#ifndef IO_H
#define IO_H

#include "waveform.h"

// Load samples from a CSV file into the array
// Returns the number of samples loaded, or -1 if something went wrong
int load_csv(char *filename, struct WaveformSample *samples);

// Write the analysis report to a text file
// Returns 0 if it worked, 1 if not
int write_report(char *filename, char *source, struct WaveformSample *samples, int n);

// Process all CSV files in a directory (Distinction extension)
int process_directory(char *dirname);

#endif
