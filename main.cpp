#include <iostream>
#include <ctime>
#include <unistd.h>
//Gerenciador
#include "G4RunManager.hh"
#include "Randomize.hh"

//Lista de Fisica
#include "G4VUserPhysicsList.hh"
#include "G4PhysListFactory.hh"

#include "source/MyActionInitialization/MyActionInitialization.hh"
#include "source/Detector/Detector.hh"

//Interface UI
#include "G4UIExecutive.hh"
#include "G4UImanager.hh"
#include "G4String.hh"

//Motor de Visualização
#define G4VIS_USE_OPENGQT
#include "G4VisExecutive.hh"
#include "G4VisManager.hh"

int main(int argc,char** argv){
    // Semente do gerador de numeros aleatorios: sem isso, o Geant4 usa
    // sempre a semente padrao (fixa), entao toda execucao do "programa"
    // (um processo novo por simulacao, disparado pelo backend) reproduz
    // exatamente a mesma sequencia de eventos -- as posicoes finais das
    // particulas saem identicas de uma simulacao pra outra, mesmo sendo
    // Monte Carlo "de verdade" internamente. Combina horario + PID pra
    // duas execucoes disparadas no mesmo segundo (ex.: requisicoes quase
    // simultaneas ao backend) ainda saírem com sementes diferentes.
    G4long seed = static_cast<G4long>(time(nullptr)) ^ (static_cast<G4long>(getpid()) << 16);
    G4Random::setTheSeed(seed);

    //Instancia o Gerenciador
    auto *runManager = new G4RunManager();
    //Cria a Lista de Fisica
    auto *factory = new G4PhysListFactory();
    auto *physicsList = factory->GetReferencePhysList("Shielding");

    //Ações Do Gerenciador
    runManager->SetUserInitialization(new Detector());
    runManager->SetUserInitialization(physicsList);
    runManager->SetUserInitialization(new MyActionInitialization());
    runManager->Initialize();

    auto uiManager = G4UImanager::GetUIpointer();

    if(argc == 1){
        // Modo interativo (uso local, com display): abre a UI Qt normalmente.
        auto visManager = new G4VisExecutive();
        visManager->Initialise();

        auto uiExecutive = new G4UIExecutive(argc, argv, "Qt");
        uiExecutive->SessionStart();

        delete uiExecutive;
        delete visManager;
    } else {
        // Modo batch (servidor headless, ex.: backend web): so executa a
        // macro passada em argv[1] e retorna. NAO abre G4UIExecutive/Qt --
        // num servidor sem display isso travava o processo para sempre.
        uiManager->ApplyCommand("/control/execute " + G4String(argv[1]));
    }

    delete runManager;
    return 0;
};
//home/lorenzo/Scientific/geant4/install/include/Geant4
//unset GTK_PATH
//export QT_OPENGL=desktop
