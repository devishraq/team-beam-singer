#include "RunAction.hh"

#include "PrimaryGeneratorAction.hh"

#include "G4Run.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4ios.hh"

#include "TFile.h"
#include "TTree.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

namespace {
constexpr double kMeVToJ = 1.602176634e-13;
constexpr double kPi = 3.14159265358979323846;
constexpr double kCoreRadiusM = 18.6e-3;
constexpr double kTargetLengthM = 0.15;
constexpr double kCoreVolumeM3 = kPi * kCoreRadiusM * kCoreRadiusM * kTargetLengthM;

double ReadEnvDouble(const char* name, double fallback)
{
    const char* raw = std::getenv(name);
    if (!raw || !raw[0]) {
        return fallback;
    }
    char* end = nullptr;
    const double parsed = std::strtod(raw, &end);
    if (end == raw) {
        return fallback;
    }
    return parsed;
}
}

RunAction::RunAction(const PrimaryGeneratorAction* primary)
    : G4UserRunAction(),
      fPrimary(primary),
      fOutput(nullptr),
      fTree(nullptr),
      fEventID(0),
      fPDG(0),
      fBeamEnergyGeV(0.0),
      fEdepTotalMeV(0.0),
      fEdepCoreMeV(0.0),
      fRadialRmsMM(0.0),
      fPressurePa(0.0),
    fPressureRMSPa(0.0),
      fSplDB(-240.0),
    fOutputVRMSSignal(0.0),
    fOutputVRMSMeas(0.0),
    fOutputDBVSignal(-240.0),
      fOutputDBV(-240.0),
    fSNREst(0.0),
      fCount(0),
      fPressureSum(0.0),
      fSplSum(0.0),
      fDBVSum(0.0),
    fGamma(ReadEnvDouble("BEAM_GAMMA", 1.67)),
    fCoreVolumeM3(ReadEnvDouble("BEAM_CORE_VOLUME_M3", kCoreVolumeM3)),
    fSensorSensitivityVPerPa(ReadEnvDouble("BEAM_SENSOR_SENSITIVITY_V_PER_PA", 1.0e-2)),
    fCspGain(ReadEnvDouble("BEAM_CSP_GAIN", 1000.0)),
    fOutputNoiseVRMS(ReadEnvDouble("BEAM_NOISE_V_RMS", 5.0e-6)),
      fPressureRefPa(20.0e-6)
{
}

RunAction::~RunAction()
{
    if (fOutput) {
        fOutput->Close();
        delete fOutput;
        fOutput = nullptr;
    }
}

double RunAction::SafeDB20(double valueOverRef)
{
    const double clamped = std::max(valueOverRef, 1e-12);
    return 20.0 * std::log10(clamped);
}

std::string RunAction::ParticleTag() const
{
    if (!fPrimary) {
        return "unknown";
    }
    const auto name = fPrimary->GetPrimaryName();
    if (name == "e-") {
        return "electron";
    }
    if (name == "e+") {
        return "positron";
    }
    return std::string(name);
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    fCount = 0;
    fPressureSum = 0.0;
    fSplSum = 0.0;
    fDBVSum = 0.0;

    std::ostringstream fileName;
    fileName << "beam_" << ParticleTag() << "_";
    if (fPrimary) {
        fileName << std::fixed << std::setprecision(1) << fPrimary->GetPrimaryEnergyGeV();
    } else {
        fileName << "0.0";
    }
    fileName << "GeV.root";

    fOutput = TFile::Open(fileName.str().c_str(), "RECREATE");
    G4cout << "[RunAction] Writing ROOT output to " << fileName.str() << G4endl;

    fCsvSummary.open("summary.csv", std::ios::trunc);
    fCsvSummary << "event_id,pdg,energy_gev,edep_total_mev,edep_core_mev,radial_rms_mm,pressure_pa,spl_db,output_dbv_signal,output_dbv\n";

    fCsvHits.open("hits.csv", std::ios::trunc);
    fCsvHits << "edep_mev,x_mm,y_mm,z_mm\n";
}

void RunAction::RecordEvent(int eventID, double edepTotal, double edepCore, double radialRms)
{
    fEventID = eventID;
    fPDG = fPrimary ? fPrimary->GetPrimaryPDG() : 0;
    fBeamEnergyGeV = fPrimary ? fPrimary->GetPrimaryEnergyGeV() : 0.0;

    fEdepTotalMeV = edepTotal / MeV;
    fEdepCoreMeV = edepCore / MeV;
    fRadialRmsMM = radialRms / mm;

    const double edepCoreJ = fEdepCoreMeV * kMeVToJ;
    fPressurePa = fGamma * (edepCoreJ / fCoreVolumeM3);

    fPressureRMSPa = fPressurePa / std::sqrt(2.0);
    fSplDB = SafeDB20(fPressureRMSPa / fPressureRefPa);

    fOutputVRMSSignal = fSensorSensitivityVPerPa * fPressureRMSPa * fCspGain;
    fOutputDBVSignal = SafeDB20(std::abs(fOutputVRMSSignal));

    fOutputVRMSMeas = std::hypot(fOutputVRMSSignal, fOutputNoiseVRMS);
    fOutputDBV = SafeDB20(std::abs(fOutputVRMSMeas));
    fSNREst = (fOutputNoiseVRMS > 0.0) ? (std::abs(fOutputVRMSSignal) / fOutputNoiseVRMS) : 0.0;

    if (fTree) {
        fTree->Fill();
    }

    if (fCsvSummary.is_open()) {
        fCsvSummary << fEventID << "," << fPDG << "," << fBeamEnergyGeV << "," 
                    << fEdepTotalMeV << "," << fEdepCoreMeV << "," << fRadialRmsMM << "," 
                    << fPressurePa << "," << fSplDB << "," << fOutputDBVSignal << "," << fOutputDBV << "\n";
    }

    fCount += 1;
    fPressureSum += fPressurePa;
    fSplSum += fSplDB;
    fDBVSum += fOutputDBV;
}

void RunAction::RecordHit(double edep, double x, double y, double z)
{
    if (fCsvHits.is_open()) {
        fCsvHits << edep / MeV << "," << x / mm << "," << y / mm << "," << z / mm << "\n";
    }
}

void RunAction::EndOfRunAction(const G4Run*)
{
    if (!fOutput || !fTree) {
        return;
    }

    fOutput->cd();
    fTree->Write();
    if (fCsvSummary.is_open()) fCsvSummary.close();
    if (fCsvHits.is_open()) fCsvHits.close();

    const double invN = (fCount > 0) ? (1.0 / static_cast<double>(fCount)) : 0.0;
    G4cout << "[RunAction] Events: " << fCount << G4endl;
    G4cout << "[RunAction] Mean pressure: " << fPressureSum * invN << " Pa" << G4endl;
    G4cout << "[RunAction] Mean SPL: " << fSplSum * invN << " dB re 20 uPa" << G4endl;
    G4cout << "[RunAction] Mean output: " << fDBVSum * invN << " dBV" << G4endl;

    delete fOutput;
    fOutput = nullptr;
    fTree = nullptr;
}
