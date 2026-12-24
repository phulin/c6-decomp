#pragma once

// FeatureGenerator.lua.

#include "Host/Scripting/Maps/Utilities.hpp"

namespace Host::Scripting::Maps {

class FeatureGenerator {
public:
    // The rainfall setting, or 2 if there is none.
    FeatureGenerator(Script& script, std::optional<int> rainfall);

    void AddFeatures(bool riversStartInland);
    void AddFeaturesFromContinents();

private:
    void AddIceToMap();
    // The chance to extend a run of marsh, jungle or forest onto a plot.
    bool Spreads(int plot, int feature);
    bool AddMarsh(int plot);
    bool AddJungle(int plot);
    void AddForest(int plot);
    void AddReef(int plot);
    // Fissures on a shuffled list of plots, up to the number wanted.
    void AddFissures(const std::vector<int>& plots, double wanted);

    Script& script_;
    Game& game_;
    const int equator_;
    double junglePercent_, forestPercent_, marshPercent_, oasisPercent_;
    int landPlots_ = 0, junglePlots_ = 0, reefPlots_ = 0;
    int marshes_ = 0, jungles_ = 0, forests_ = 0, reefs_ = 0, oases_ = 0, fissures_ = 0;
};

} // namespace Host::Scripting::Maps
