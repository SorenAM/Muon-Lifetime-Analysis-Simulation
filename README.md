# Muon Lifetime: Theory, Experiment, and Geant4 Simulation

This repository contains the computational and experimental analysis code for my Cal Poly Spring 2026 senior project:

**Muon Lifetime: Theory, Experiment, and Simulation**

The project studies the muon lifetime through three connected approaches:

1. Leading-order weak-interaction theory
2. Experimental stopped-muon lifetime measurement using scintillator, PMT, TAC, and MCA timing electronics
3. Geant4 detector simulation and stopped-muon event selection

The main goal is to compare a theoretical lifetime prediction, a laboratory measurement, and an idealized detector simulation within a single reproducible analysis workflow.

## Repository structure

    .
    ├── docs/
    │   └── muon_lifetime_thesis.pdf
    ├── experimental_analysis/
    │   ├── README.md
    │   ├── data/
    │   ├── figures/
    │   └── notebooks/
    │       └── Muon_Lifetime_Analysis_FINAL.ipynb
    ├── paper/
    │   ├── README.md
    │   └── latex/
    └── simulation/
        └── geant4/
            ├── CMakeLists.txt
            ├── muLifetime.cc
            ├── include/
            ├── src/
            ├── macros/
            ├── muLifetimeAnal.ipynb
            ├── muon_lifetime_candidates_5380.csv
            ├── muon_lifetime_candidates.csv
            └── scintillator_scoring.csv

## Main tools

- C++
- Geant4 11.3.2
- CMake
- Python
- Jupyter Notebook
- Numerical optimization
- Binned Poisson maximum-likelihood fitting

## Project summary

The experimental portion measures the lifetime of stopped cosmic-ray muons using a plastic scintillator, photomultiplier tube, delay-line timing logic, time-to-amplitude converter, and multi-channel analyzer. The decay-time spectrum is modeled as an exponential signal plus constant background and fit using a binned Poisson maximum-likelihood method.

The simulation portion uses Geant4 to model the detector geometry and record truth-level stopped-muon decay candidates. These simulated candidates are then analyzed with a lifetime extraction workflow comparable to the experimental analysis.

The report connects these results to the leading-order weak-interaction calculation of the muon lifetime using Fermi theory.

## Results summary

The primary 15-day experimental run is used as the main measured result. A secondary 19-day run, taken after replacing the preamplifier, is treated as an electronics-sensitivity comparison because it shows different background behavior.

The Geant4 simulated sample recovers the accepted muon lifetime under idealized detector conditions, providing a computational cross-check of the event-selection and fitting pipeline.

## Directory overview

### `simulation/geant4/`

Contains the Geant4 detector simulation.

Important files:

- `muLifetime.cc` - main Geant4 application
- `include/` - header files
- `src/` - source files
- `macros/` - Geant4 macro files
- `muLifetimeAnal.ipynb` - simulation analysis notebook
- `muon_lifetime_candidates_5380.csv` - selected candidate event sample
- `muon_lifetime_candidates.csv` - candidate event data
- `scintillator_scoring.csv` - scintillator scoring output

### `experimental_analysis/`

Contains the experimental statistical analysis.

Important files:

- `notebooks/Muon_Lifetime_Analysis_FINAL.ipynb` - final experimental analysis notebook
- `data/MCA_Data_15_Days.csv` - primary 15-day acquisition run
- `data/MCA_DATA_19_Days.csv` - secondary run after preamplifier replacement
- `data/TPG_TAC_MCA_Calibration.csv` - TAC/MCA calibration data
- `figures/` - calibration and MCA output figures

### `paper/latex/`

Contains the LaTeX source and supporting assets for the senior project report.

### `docs/`

Contains the polished report PDF:

- `docs/muon_lifetime_thesis.pdf`

## Building the Geant4 simulation

From the Geant4 simulation directory:

```bash
    cd simulation/geant4
    mkdir -p build
    cd build
    cmake ..
    make -j$(nproc)
```

Example run:

```bash
    ./muLifetime ../macros/run.mac
```

## Running the experimental analysis

From the repository root:

```bash
    cd experimental_analysis/notebooks
    jupyter notebook Muon_Lifetime_Analysis_FINAL.ipynb
```

The notebook uses relative paths to load data from `../data/` and write figures to `../figures/`.

## Thesis report

The final senior project report is included at:

- `docs/muon_lifetime_thesis.pdf`

The report gives the full theoretical derivation, experimental measurement, statistical fitting procedure, and Geant4 simulation results.

## Status

This repository is part of an undergraduate senior thesis project in experimental and computational particle physics at California Polytechnic State University, San Luis Obispo.