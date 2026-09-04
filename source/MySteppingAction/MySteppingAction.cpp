#include "MySteppingAction.hh"

#include "../TrajectoryRecorder/TrajectoryRecorder.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4Track.hh"

void MySteppingAction::UserSteppingAction(const G4Step* step) {
    auto track = step->GetTrack();
    auto particleDef = track->GetParticleDefinition();

    int eventID = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
    int trackID = track->GetTrackID();
    std::string particleName = particleDef->GetParticleName();
    int charge = static_cast<int>(particleDef->GetPDGCharge());

    // No primeiro passo da trajetoria, registra tambem o vertice inicial
    // (o PreStepPoint), senao o ponto de partida da trajetoria se perde.
    if (track->GetCurrentStepNumber() == 1) {
        auto pre = step->GetPreStepPoint()->GetPosition();
        TrajectoryRecorder::Instance()->AddPoint(eventID, trackID, particleName,
                                                  charge, pre.x() / cm,
                                                  pre.y() / cm, pre.z() / cm);
    }

    auto post = step->GetPostStepPoint()->GetPosition();
    TrajectoryRecorder::Instance()->AddPoint(eventID, trackID, particleName,
                                              charge, post.x() / cm,
                                              post.y() / cm, post.z() / cm);
}
