#include "MyRunAction.hh"

#include "../TrajectoryRecorder/TrajectoryRecorder.hh"

#include "G4GDMLParser.hh"
#include "G4Run.hh"
#include "G4TransportationManager.hh"
#include "G4VPhysicalVolume.hh"

#include <iostream>

void MyRunAction::BeginOfRunAction(const G4Run*) {
    TrajectoryRecorder::Instance()->Clear();

    // Exporta a geometria em GDML (consumida pelo backend/frontend para
    // renderizar em Three.js). Nao existe comando de macro nativo para isso
    // (/persistency/gdml/write NAO existe no Geant4 puro) -- precisa ser
    // feito programaticamente via G4GDMLParser.
    auto worldVolume = G4TransportationManager::GetTransportationManager()
                            ->GetNavigatorForTracking()
                            ->GetWorldVolume();
    if (worldVolume) {
        G4GDMLParser parser;
        parser.Write("geometria.gdml", worldVolume);
    }
}

void MyRunAction::EndOfRunAction(const G4Run* run) {
    TrajectoryRecorder::Instance()->WriteJSON("trajetorias.json");
    std::cout << "[MyRunAction] " << run->GetNumberOfEvent()
              << " eventos processados. Trajetorias escritas em trajetorias.json"
              << std::endl;
}
