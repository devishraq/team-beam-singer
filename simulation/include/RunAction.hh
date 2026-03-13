#pragma once

#include "G4UserRunAction.hh"

#include <string>
#include <fstream>

class G4Run;
class PrimaryGeneratorAction;
class TFile;
class TTree;

class RunAction : public G4UserRunAction
{
  public:
    explicit RunAction(const PrimaryGeneratorAction* primary);
    ~RunAction() override;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;

    void RecordEvent(int eventID, double edepTotal, double edepCore, double radialRms);
    void RecordHit(double edep, double x, double y, double z);

  private:
    static double SafeDB20(double valueOverRef);
    std::string ParticleTag() const;

    const PrimaryGeneratorAction* fPrimary;
    TFile* fOutput;
    TTree* fTree;
    std::ofstream fCsvSummary;
    std::ofstream fCsvHits;

    int fEventID;
    int fPDG;
    double fBeamEnergyGeV;
    double fEdepTotalMeV;
    double fEdepCoreMeV;
    double fRadialRmsMM;
    double fPressurePa;
    double fPressureRMSPa;
    double fSplDB;
    double fOutputVRMSSignal;
    double fOutputVRMSMeas;
    double fOutputDBVSignal;
    double fOutputDBV;
    double fSNREst;

    long long fCount;
    double fPressureSum;
    double fSplSum;
    double fDBVSum;

    const double fGamma;
    const double fCoreVolumeM3;
    const double fSensorSensitivityVPerPa;
    const double fCspGain;
    const double fOutputNoiseVRMS;
    const double fPressureRefPa;
};
