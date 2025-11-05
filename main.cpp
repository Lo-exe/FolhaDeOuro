#include <iostream>
//Gerenciador
#include "G4RunManager.hh"

//Lista de Fisica
#include "G4VUserPhysicsList.hh"
#include "G4PhysListFactory.hh"

#include "/home/lorenzo/Scientific/geant4/ProjetoIntegrador/FolhaDeOuro/source/MyActionInitialization/MyActionInitialization.hh"

#include "/home/lorenzo/Scientific/geant4/ProjetoIntegrador/FolhaDeOuro/source/Detector/Detector.hh"

//Interface UI
#include "G4UIExecutive.hh"
#include "G4UImanager.hh"
#include "G4String.hh"

//Motor de Visualização
#define G4VIS_USE_OPENGQT
#include "G4VisExecutive.hh"
#include "G4VisManager.hh"

int main(int argc,char** argv){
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

    auto visManager = new G4VisExecutive();
    visManager->Initialise();

    auto uiExecutive = new G4UIExecutive(argc,argv,"Qt");

    if(argc ==1){
    uiExecutive->SessionStart();
    }else{
    auto uiManager = G4UImanager::GetUIpointer();
    uiManager->ApplyCommand("/control/execute " + G4String(argv[1]));
    uiExecutive->SessionStart();
    }
    
    delete runManager; 
    delete uiExecutive;
    delete visManager;

};
//home/lorenzo/Scientific/geant4/install/include/Geant4
//unset GTK_PATH
//export QT_OPENGL=desktop