#!/bin/sh

# Source this file to configure Geant4 dataset environment variables.
#
# Usage (recommended):
#   cd simulation
#   . ./setup_env.sh
#
# This repo vendors the required datasets under ./geant4-data.

if [ ! -d "geant4-data" ]; then
  echo "[setup_env] ERROR: 'geant4-data' not found in current directory." 1>&2
  echo "[setup_env] Run: cd simulation && . ./setup_env.sh" 1>&2
  return 1 2>/dev/null || exit 1
fi

DATA_DIR="$PWD/geant4-data"

export G4LEDATA="$DATA_DIR/G4EMLOW8.8"
export G4ENSDFSTATEDATA="$DATA_DIR/G4ENSDFSTATE3.0"
export G4LEVELGAMMADATA="$DATA_DIR/PhotonEvaporation6.1.2"
export G4RADIOACTIVEDATA="$DATA_DIR/RadioactiveDecay6.1.2"
export G4PARTICLEXSDATA="$DATA_DIR/G4PARTICLEXS4.2"

echo "[setup_env] Geant4 datasets configured from: $DATA_DIR"