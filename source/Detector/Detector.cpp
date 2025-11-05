#include "Detector.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SubtractionSolid.hh"
#include "/home/lorenzo/Scientific/geant4/install/include/Geant4/CLHEP/Units/SystemOfUnits.h"
using namespace CLHEP;

G4VPhysicalVolume* Detector::Construct(){
    auto rotacao = new G4RotationMatrix();
    rotacao->rotateX(90*deg);

    auto vacuo = G4NistManager::Instance()->FindOrBuildMaterial("G4_Galactic"); 
    auto plastico = G4NistManager::Instance()->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE"); 
    auto ouro = G4NistManager::Instance()->FindOrBuildMaterial("G4_Au");

    auto worldBox = new G4Box("worldBox", 10*cm, 10*cm, 10*cm);
    auto logicalWorld = new G4LogicalVolume(worldBox, vacuo, "LogicalWorld");
    auto physicalWorld = new G4PVPlacement(0, {0,0,0}, logicalWorld, "PhysicalWorld", 0, false, 0);

    auto folha = new G4Box ("FolhaDeOuro",0.0001*cm,2*cm,2*cm);
    auto logFolha = new G4LogicalVolume(folha,ouro, "LogFolha");
    auto phyFolha = new G4PVPlacement(0,{0,0,0},logFolha,"phyFolha",logicalWorld,false,0);

    auto detector = new G4Tubs("detector",9.999*cm,10*cm,5*cm,30*degree,300*degree);
    auto logDetector = new G4LogicalVolume(detector,plastico,"logDetector");
    auto phyDetector = new G4PVPlacement(rotacao,{0,0,0},logDetector,"phyDetector",logicalWorld,false,0);

    return physicalWorld;

};