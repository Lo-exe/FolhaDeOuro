#pragma once

#include <array>
#include <mutex>
#include <string>
#include <vector>

// Registra as trajetorias (pontos por passo) de todas as particulas de uma
// run e exporta em JSON ao final (substitui o antigo pipeline ROOT/uproot).
// Singleton simples: preenchido por MySteppingAction, escrito por
// MyRunAction::EndOfRunAction.

struct TrackRecord {
    int event = 0;
    int track = 0;
    std::string particle;
    int charge = 0;
    std::vector<std::array<double, 3>> points;  // x,y,z em cm
};

class TrajectoryRecorder {
public:
    static TrajectoryRecorder* Instance();

    void AddPoint(int eventID, int trackID, const std::string& particleName,
                  int charge, double x_cm, double y_cm, double z_cm);
    void Clear();
    void WriteJSON(const std::string& filename) const;

private:
    TrajectoryRecorder() = default;
    static TrajectoryRecorder* fInstance;

    TrackRecord* FindOrCreate(int eventID, int trackID,
                              const std::string& particleName, int charge);

    std::vector<TrackRecord> fTracks;
    mutable std::mutex fMutex;
};
