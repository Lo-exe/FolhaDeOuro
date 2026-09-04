#pragma once

#include "G4GeneralParticleSource.hh"
#include "G4VUserPrimaryGeneratorAction.hh"

// Migrado de G4ParticleGun para G4GeneralParticleSource: permite controlar
// particula/energia/posicao/direcao via comandos /gps/... na macro, sem
// precisar recompilar. Os valores default no construtor reproduzem o
// comportamento original (alpha, 5 MeV, x=10cm, direcao -x).
class MyPrimaryGenerator : public G4VUserPrimaryGeneratorAction {
public:
    virtual void GeneratePrimaries(G4Event* anEvent) override;

    MyPrimaryGenerator();
    ~MyPrimaryGenerator();

private:
    G4GeneralParticleSource* mparticleGun;
};
