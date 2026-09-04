#include "MyPrimaryGenerator.hh"

#include "G4Alpha.hh"
#include "G4SPSAngDistribution.hh"
#include "G4SPSEneDistribution.hh"
#include "G4SPSPosDistribution.hh"
#include "G4SystemOfUnits.hh"

MyPrimaryGenerator::MyPrimaryGenerator() :
    G4VUserPrimaryGeneratorAction(),
    mparticleGun(new G4GeneralParticleSource()) {

    mparticleGun->SetParticleDefinition(G4Alpha::Definition());

    auto source = mparticleGun->GetCurrentSource();

    source->GetEneDist()->SetMonoEnergy(5 * MeV);

    source->GetPosDist()->SetPosDisType("Point");
    source->GetPosDist()->SetCentreCoords({10 * cm, 0, 0});

    source->GetAngDist()->SetAngDistType("planar");
    source->GetAngDist()->SetParticleMomentumDirection({-1, 0, 0});
};

MyPrimaryGenerator::~MyPrimaryGenerator() {
    delete mparticleGun;
};

void MyPrimaryGenerator::GeneratePrimaries(G4Event* anEvent) {

    mparticleGun->GeneratePrimaryVertex(anEvent);

    // Not the best way of doing it, but let's ask a few things from the Primary Generator
    std::cout << "Primary     " << mparticleGun->GetParticleDefinition()->GetParticleName() << std::endl;
    std::cout << "Enery (MeV) "
              << mparticleGun->GetCurrentSource()->GetEneDist()->GetMonoEnergy() / MeV
              << std::endl;
};
