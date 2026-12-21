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
#include "G4UImanager.hh"
#include "G4String.hh"

//Motor de Visualizacao -- so existe/compila quando o Geant4 foi buildado
// com suporte a UI/Vis (WITH_GEANT4_UIVIS=ON no CMake, o padrao pro uso
// local). Numa imagem Docker headless (WITH_GEANT4_UIVIS=OFF), essas
// bibliotecas nem existem no build do Geant4, entao nem incluimos os
// headers -- ver CMakeLists.txt.
#ifdef G4VIS_ENABLED
#include "G4UIExecutive.hh"
#define G4VIS_USE_OPENGQT
#include "G4VisExecutive.hh"
#include "G4VisManager.hh"
#endif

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

#ifdef G4VIS_ENABLED
    if(argc == 1){
        // Modo interativo (uso local, com display): abre a UI Qt normalmente.
        auto visManager = new G4VisExecutive();
        visManager->Initialise();

        auto uiExecutive = new G4UIExecutive(argc, argv, "Qt");
        uiExecutive->SessionStart();

        delete uiExecutive;
        delete visManager;
    } else
#else
    if(argc == 1){
        // Build headless (sem UI/Vis) chamado sem macro -- nao tem como
        // abrir modo interativo, so avisa e sai.
        std::cerr << "Uso: " << argv[0] << " <macro.mac>  "
                  << "(build headless, sem suporte a UI interativa)" << std::endl;
        delete runManager;
        return 1;
    } else
#endif
    {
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
