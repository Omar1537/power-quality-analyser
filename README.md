# Power Quality Waveform Analyser

A C program that reads three-phase power quality data from a CSV log file,
computes per-phase metrics (RMS, peak-to-peak, DC offset, variance, clipping,
tolerance), and writes a structured plain-text report.

Coursework submission for **UGMFGT-15-1 Programming for Engineers**
(Electrical and Electronic Engineering, Year 1, 2025–26).

## Repository

GitHub: <https://github.com/Omar1537/power-quality-analyser>

## What it does

Given a CSV file with 1,000 rows of simultaneous three-phase voltage measurements,
the program:

1. Loads the file into a `WaveformSample` struct array (one row per sample,
   8 fields per row), allocated dynamically with `malloc`.
2. Computes for each phase: RMS voltage, peak-to-peak amplitude, DC offset
   (mean), variance and standard deviation, count of clipping events
   (samples where `|v| >= 324.9 V`), and tolerance compliance (`230 V ± 10%`).
3. Packs the per-phase health status into a single byte using bitwise flags
   (bit 0 = clipping, bit 1 = out of tolerance, bit 2 = DC offset).
4. Writes a human-readable report to `results.txt` with all metrics, the
   status byte in binary, the top-5 samples sorted by absolute voltage, and
   an overall verdict.

The program also supports a `--batch` mode that processes every `.csv` file
in a given directory, producing one report per file.

## Project structure

| File | Purpose |
|---|---|
| `main.c` | Entry point. Parses command-line arguments and orchestrates the load → analyse → write flow. Contains no analysis logic. |
| `waveform.h` / `waveform.c` | All numerical analysis: RMS, peak-to-peak, DC offset, variance, clipping count, tolerance check, status flag packing, bubble sort. Defines the `WaveformSample` struct and the project constants. |
| `io.h` / `io.c` | All file I/O: CSV loading with malformed-row recovery, full report writer, and the batch-directory processor. |
| `CMakeLists.txt` | CMake build configuration (C99, `-Wall -Wextra`, links `libm`). |

## Building

### With CLion

1. Open the project folder in CLion (`File → Open…` and select this folder).
2. CLion auto-detects `CMakeLists.txt` and configures the build.
3. Build with `Ctrl+F9` (or `Build → Build Project`).
4. Run with `Shift+F10` (or click the green run arrow). To pass arguments,
   edit the run configuration and add the CSV path under "Program arguments".

### From the command line (gcc / MinGW)

```bash
gcc -Wall -Wextra -std=c99 -o analyser main.c io.c waveform.c -lm
```

This produces an `analyser` executable (or `analyser.exe` on Windows).

### From the command line (CMake)

```bash
cmake -S . -B build
cmake --build build
```

The executable is produced at `build/analyser` (or `build/Debug/analyser.exe`
on Windows with MSVC).

## Usage

```bash
analyser <file.csv>             # analyse one file -> results.txt
analyser <file.csv> <out.txt>   # analyse one file -> custom output path
analyser --batch <folder>       # analyse every .csv in a folder
analyser --help                 # print usage
```

### Example

```bash
analyser power_quality_log.csv
```

Produces `results.txt` in the current directory. A typical run on the supplied
dataset shows RMS ≈ 229.81 V on each phase, 20 clipping events per phase
(60 total), and a verdict of `PROBLEM - the signal is clipping`.

## Error handling

The program handles the following error cases gracefully (exits with code 1
and prints a clear message):

- Missing or unreadable input file
- Empty file (no header or no data rows)
- Malformed CSV rows (warning printed, row skipped, processing continues)
- Memory allocation failure
- `--batch` invoked without a directory argument
- Output file cannot be written

## Author

Omar Alotaibi, Electrical and Electronic Engineering,
University of the West of England, 2025–26.
