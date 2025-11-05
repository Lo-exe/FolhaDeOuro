#include "MyActionInitialization.hh"

#include "/home/lorenzo/Scientific/geant4/ProjetoIntegrador/FolhaDeOuro/source/MyPrimaryGenerator/MyPrimaryGenerator.hh"
void MyActionInitialization::Build() const {
    SetUserAction( new MyPrimaryGenerator );
};