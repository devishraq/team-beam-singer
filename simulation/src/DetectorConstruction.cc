#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"

DetectorConstruction::DetectorConstruction()
    : fTargetLogical(nullptr),
      fCoreRadius(18.6 * mm)
{
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    auto* nist = G4NistManager::Instance();

    auto* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    auto* targetMat = nist->FindOrBuildMaterial("G4_W");

    auto* solidWorld = new G4Box("World", 20 * cm, 20 * cm, 20 * cm);
    auto* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "World");

    auto* physWorld = new G4PVPlacement(
        nullptr,
        {},
        logicWorld,
        "World",
        nullptr,
        false,
        0,
        true);

    auto* solidTarget = new G4Box("Target", 2.5 * cm, 2.5 * cm, 7.5 * cm);
    fTargetLogical = new G4LogicalVolume(solidTarget, targetMat, "Target");

    new G4PVPlacement(
        nullptr,
        {},
        fTargetLogical,
        "Target",
        logicWorld,
        false,
        0,
        true);

    return physWorld;
}
