#include "TrajectoryRecorder.hh"

#include <fstream>

TrajectoryRecorder* TrajectoryRecorder::fInstance = nullptr;

TrajectoryRecorder* TrajectoryRecorder::Instance() {
    if (!fInstance) {
        fInstance = new TrajectoryRecorder();
    }
    return fInstance;
}

TrackRecord* TrajectoryRecorder::FindOrCreate(int eventID, int trackID,
                                               const std::string& particleName,
                                               int charge) {
    for (auto& t : fTracks) {
        if (t.event == eventID && t.track == trackID) {
            return &t;
        }
    }
    fTracks.push_back(TrackRecord{eventID, trackID, particleName, charge, {}});
    return &fTracks.back();
}

void TrajectoryRecorder::AddPoint(int eventID, int trackID,
                                   const std::string& particleName, int charge,
                                   double x_cm, double y_cm, double z_cm) {
    std::lock_guard<std::mutex> lock(fMutex);
    auto* t = FindOrCreate(eventID, trackID, particleName, charge);
    t->points.push_back({x_cm, y_cm, z_cm});
}

void TrajectoryRecorder::Clear() {
    std::lock_guard<std::mutex> lock(fMutex);
    fTracks.clear();
}

void TrajectoryRecorder::WriteJSON(const std::string& filename) const {
    std::lock_guard<std::mutex> lock(fMutex);
    std::ofstream out(filename);
    out << "{\"trajectories\": [";
    for (size_t i = 0; i < fTracks.size(); ++i) {
        const auto& t = fTracks[i];
        out << "{\"event\": " << t.event << ", \"track\": " << t.track
            << ", \"particle\": \"" << t.particle << "\""
            << ", \"charge\": " << t.charge << ", \"points\": [";
        for (size_t j = 0; j < t.points.size(); ++j) {
            const auto& p = t.points[j];
            out << "[" << p[0] << ", " << p[1] << ", " << p[2] << "]";
            if (j + 1 < t.points.size()) out << ", ";
        }
        out << "]}";
        if (i + 1 < fTracks.size()) out << ", ";
    }
    out << "]}";
}
