#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"
#include "PhysicsList.hh"

#include "G4ios.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"

int main(int argc, char** argv)
{
    if (argc < 2) {
        G4cerr << "Usage: ./beam_sim <macro_file>" << G4endl;
        return 1;
    }

    auto* runManager = new G4RunManager();

    auto* detector = new DetectorConstruction();
    runManager->SetUserInitialization(detector);
    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new ActionInitialization(detector));

    runManager->Initialize();

    auto* uiManager = G4UImanager::GetUIpointer();

    G4String command = "/control/execute ";
    G4String macroFile = argv[1];
    uiManager->ApplyCommand(command + macroFile);

    delete runManager;
    return 0;
}
