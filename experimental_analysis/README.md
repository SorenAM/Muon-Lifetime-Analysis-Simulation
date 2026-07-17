# Experimental Muon Lifetime Analysis

This directory contains the statistical analysis for the experimental portion of the senior project.

The measurement uses stopped cosmic-ray muons observed with a scintillator, photomultiplier tube, delay-line timing logic, TAC, and MCA. The decay-time spectrum is fit with an exponential signal plus constant background model using a binned Poisson maximum-likelihood approach.

## Contents

- `notebooks/Muon_Lifetime_Analysis_FINAL.ipynb` - final statistical analysis notebook
- `data/MCA_Data_15_Days.csv` - primary 15-day acquisition run
- `data/MCA_DATA_19_Days.csv` - secondary run after preamplifier replacement
- `data/TPG_TAC_MCA_Calibration.csv` - TAC/MCA calibration data
- `figures/` - calibration and MCA output figures

## Analysis summary

The primary 15-day dataset is used as the main experimental result. The 19-day dataset is treated as a secondary comparison run because it was taken after a preamplifier replacement and shows different background behavior.
