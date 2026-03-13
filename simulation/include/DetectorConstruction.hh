#pragma once

#include "G4VUserDetectorConstruction.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction() override = default;

    G4VPhysicalVolume* Construct() override;

    G4LogicalVolume* GetTargetLogicalVolume() const { return fTargetLogical; }
    double GetCoreRadius() const { return fCoreRadius; }

  private:
    G4LogicalVolume* fTargetLogical;
    double fCoreRadius;
};
