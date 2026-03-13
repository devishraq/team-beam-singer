#include "PhysicsList.hh"

#include "G4EmStandardPhysics.hh"
#include "G4SystemOfUnits.hh"

PhysicsList::PhysicsList()
{
    SetVerboseLevel(0);
    defaultCutValue = 0.1 * mm;

    RegisterPhysics(new G4EmStandardPhysics());
}

void PhysicsList::SetCuts()
{
    SetCutsWithDefault();
}
