#pragma once

#include "G4UserEventAction.hh"
#include "G4ThreeVector.hh"

class G4Event;
class RunAction;

class EventAction : public G4UserEventAction
{
  public:
    explicit EventAction(RunAction* runAction);
    ~EventAction() override = default;

    void BeginOfEventAction(const G4Event* event) override;
    void EndOfEventAction(const G4Event* event) override;

    void AddStep(double edep, const G4ThreeVector& pos, double coreRadius);

  private:
    RunAction* fRunAction;
    double fEdepTotal;
    double fEdepCore;
    double fWeightedR2;
};
