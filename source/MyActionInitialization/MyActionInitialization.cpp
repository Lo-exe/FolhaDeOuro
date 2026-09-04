#include "MyActionInitialization.hh"

#include "../MyPrimaryGenerator/MyPrimaryGenerator.hh"
#include "../MyRunAction/MyRunAction.hh"
#include "../MySteppingAction/MySteppingAction.hh"

void MyActionInitialization::Build() const {
    SetUserAction( new MyPrimaryGenerator );
    SetUserAction( new MySteppingAction );
    SetUserAction( new MyRunAction );
};
