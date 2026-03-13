#include "PrimaryGeneratorAction.hh"

#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
    : fParticleGun(new G4ParticleGun(1))
{
    auto* particleTable = G4ParticleTable::GetParticleTable();
    auto* particle = particleTable->FindParticle("e-");

    fParticleGun->SetParticleDefinition(particle);
    fParticleGun->SetParticleEnergy(2.0 * GeV);
    fParticleGun->SetParticlePosition({0., 0., -9.0 * cm});
    fParticleGun->SetParticleMomentumDirection({0., 0., 1.});
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    fParticleGun->GeneratePrimaryVertex(event);
}

int PrimaryGeneratorAction::GetPrimaryPDG() const
{
    return fParticleGun->GetParticleDefinition()->GetPDGEncoding();
}

double PrimaryGeneratorAction::GetPrimaryEnergyGeV() const
{
    return fParticleGun->GetParticleEnergy() / GeV;
}

G4String PrimaryGeneratorAction::GetPrimaryName() const
{
    return fParticleGun->GetParticleDefinition()->GetParticleName();
}
