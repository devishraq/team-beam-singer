#include "ActionInitialization.hh"

#include "DetectorConstruction.hh"
#include "EventAction.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"

ActionInitialization::ActionInitialization(const DetectorConstruction* detector)
    : G4VUserActionInitialization(),
      fDetector(detector)
{
}

void ActionInitialization::BuildForMaster() const
{
    SetUserAction(new RunAction(nullptr));
}

void ActionInitialization::Build() const
{
    auto* primary = new PrimaryGeneratorAction();
    SetUserAction(primary);

    auto* runAction = new RunAction(primary);
    SetUserAction(runAction);

    auto* eventAction = new EventAction(runAction);
    SetUserAction(eventAction);

    SetUserAction(new SteppingAction(eventAction, fDetector));
}
