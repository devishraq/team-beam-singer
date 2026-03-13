#include "EventAction.hh"

#include "RunAction.hh"

#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

#include <cmath>

EventAction::EventAction(RunAction* runAction)
    : G4UserEventAction(),
      fRunAction(runAction),
      fEdepTotal(0.0),
      fEdepCore(0.0),
      fWeightedR2(0.0)
{
}

void EventAction::BeginOfEventAction(const G4Event*)
{
    fEdepTotal = 0.0;
    fEdepCore = 0.0;
    fWeightedR2 = 0.0;
}

void EventAction::AddStep(double edep, const G4ThreeVector& pos, double coreRadius)
{
    if (edep <= 0.0) {
        return;
    }

    const double r2 = pos.x() * pos.x() + pos.y() * pos.y();
    fEdepTotal += edep;
    fWeightedR2 += edep * r2;

    if (r2 <= coreRadius * coreRadius) {
        fEdepCore += edep;
    }
}

void EventAction::EndOfEventAction(const G4Event* event)
{
    const double radialRMS = (fEdepTotal > 0.0) ? std::sqrt(fWeightedR2 / fEdepTotal) : 0.0;
    fRunAction->RecordEvent(event->GetEventID(), fEdepTotal, fEdepCore, radialRMS);
}
