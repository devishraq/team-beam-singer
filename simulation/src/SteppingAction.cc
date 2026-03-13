#include "SteppingAction.hh"

#include "DetectorConstruction.hh"
#include "EventAction.hh"

#include "G4LogicalVolume.hh"
#include "G4Step.hh"
#include "G4VPhysicalVolume.hh"
#include "G4RunManager.hh"
#include "RunAction.hh"

SteppingAction::SteppingAction(EventAction* eventAction, const DetectorConstruction* detector)
    : G4UserSteppingAction(),
      fEventAction(eventAction),
      fDetector(detector)
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    const double edep = step->GetTotalEnergyDeposit();
    if (edep <= 0.0) {
        return;
    }

    const auto* prePoint = step->GetPreStepPoint();
    const auto* volume = prePoint->GetTouchableHandle()->GetVolume();
    if (!volume) {
        return;
    }

    if (volume->GetLogicalVolume() != fDetector->GetTargetLogicalVolume()) {
        return;
    }

    fEventAction->AddStep(edep, prePoint->GetPosition(), fDetector->GetCoreRadius());
    
    // Also record the hit for Python visualization
    auto* runAction = const_cast<RunAction*>(static_cast<const RunAction*>(G4RunManager::GetRunManager()->GetUserRunAction()));
    if (runAction) {
        const auto pos = prePoint->GetPosition();
        runAction->RecordHit(edep, pos.x(), pos.y(), pos.z());
    }
}
