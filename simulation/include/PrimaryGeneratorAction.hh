#pragma once

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4String.hh"

class G4Event;
class G4ParticleGun;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
  public:
    PrimaryGeneratorAction();
    ~PrimaryGeneratorAction() override;

    void GeneratePrimaries(G4Event* event) override;

    int GetPrimaryPDG() const;
    double GetPrimaryEnergyGeV() const;
    G4String GetPrimaryName() const;

  private:
    G4ParticleGun* fParticleGun;
};
