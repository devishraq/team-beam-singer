# Thermoacoustic Beam Simulation & Analysis

This project provides a high-fidelity Geant4 simulation and Python-based analysis suite for **Thermoacoustic Beam Diagnostics**. It investigates the acoustic frequency shift between electron and positron beams hitting a tungsten target.

## Project Overview

When high-energy beams strike a tungsten block, they deposit energy and generate localized heating, which in turn creates pressure waves (ultrasound). This simulation proves that:
- **Electrons (e-)**: Create a compact energy distribution (~9.3mm Molière radius), resulting in a characteristic peak frequency of **~89 kHz**.
- **Positrons (e+)**: Annihilation photons broaden the distribution, leading to a wider shower and a lower frequency peak of **~65 kHz**.

## 🛠 Prerequisites

- **Geant4 (11.x)**: For physics simulation.
- **Python (3.9+)**: For analysis and visualization.
- **CMake**: For building the C++ simulation.

## 🚀 Getting Started

### 1. Setup Environment
Initializes the Geant4 datasets (pointing to the vendored `geant4-data` folder).
```bash
cd simulation
. ./setup_env.sh
```

### 2. Build the Simulation
```bash
cmake -S . -B build -DGeant4_DIR="$GEANT4_DIR"
cmake --build build -j4
```

### 3. Run the Simulations
Run the pre-configured macros for electrons and positrons. This will generate `summary_e-.csv` and `hits_e-.csv` (and similarly for e+).
```bash
cd build
./beam_sim ../macros/run_electron.mac
./beam_sim ../macros/run_positron.mac
```

### 4. Analyze results (Python)
Generate the **wonderful** consolidated report (`geant4_comparison.png`) showing 3D shower profiles and spectral comparisons.
```bash
cd ..
python analyze_geant4.py
```

## 📊 Output Examples
The analysis script produces a premium "white mode" report featuring:
1. **3D Energy Deposition**: Side-by-side comparison of Monte Carlo particle hits.
2. **Frequency Spectra**: Overlay showing the clear spectral shift between species.
3. **Acoustic Waveforms**: Reconstructed bipolar pressure pulses.
4. **Statistical proof**: Radial RMS distributions showing shower broadening.

## 📁 Repository Structure
- `src/`, `include/`: Geant4 C++ source code with CSV export modifications.
- `macros/`: Geant4 runtime commands.
- `analyze_geant4.py`: Python analysis and visualization tool.
- `geant4-data/`: Vendored Geant4 datasets.
- `Geant4-.../`: Vendored Geant4 installation for local execution.
