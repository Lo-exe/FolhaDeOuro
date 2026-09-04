#pragma once

#include "G4UserSteppingAction.hh"

class G4Step;

// A cada passo de cada particula, registra a posicao no TrajectoryRecorder
// (substitui a antiga exportacao via ROOT/uproot).
class MySteppingAction : public G4UserSteppingAction {
public:
    MySteppingAction() = default;
    ~MySteppingAction() override = default;

    void UserSteppingAction(const G4Step* step) override;
};
