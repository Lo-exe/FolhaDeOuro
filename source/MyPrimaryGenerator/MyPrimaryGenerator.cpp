#include "MyPrimaryGenerator.hh"

#include "G4Alpha.hh"
#include "/home/lorenzo/Scientific/geant4/install/include/Geant4/CLHEP/Units/SystemOfUnits.h"
using namespace CLHEP;
MyPrimaryGenerator::MyPrimaryGenerator() :
    G4VUserPrimaryGeneratorAction(),
    mparticleGun(new G4ParticleGun( G4Alpha::Definition() )){
    mparticleGun->SetParticleEnergy(5* MeV);
    mparticleGun->SetParticlePosition({10*cm,0,0});
    mparticleGun->SetParticleMomentumDirection({-1,0,0});
};
MyPrimaryGenerator::~MyPrimaryGenerator(){
    delete mparticleGun;
};

void MyPrimaryGenerator::GeneratePrimaries(G4Event* anEvent){

    mparticleGun->GeneratePrimaryVertex(anEvent);

    // Not the best way of doing it, but let's ask a few things from the Primary Generator
    std::cout << "Primary     " << mparticleGun->GetParticleDefinition()->GetParticleName() << std::endl;
    std::cout << "Enery (MeV) " << mparticleGun->GetParticleEnergy() << std::endl;

};