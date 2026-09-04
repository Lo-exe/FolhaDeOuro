#pragma once

#include "G4UserRunAction.hh"

class G4Run;

// Ao fim da run, escreve trajetorias.json a partir do TrajectoryRecorder.
class MyRunAction : public G4UserRunAction {
public:
    MyRunAction() = default;
    ~MyRunAction() override = default;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;
};
