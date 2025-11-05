#pragma once

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"


class MyPrimaryGenerator : public G4VUserPrimaryGeneratorAction{
public:
    virtual void GeneratePrimaries(G4Event* anEvent) override;

    MyPrimaryGenerator();
    ~MyPrimaryGenerator();
private:
    G4ParticleGun *mparticleGun;

};
