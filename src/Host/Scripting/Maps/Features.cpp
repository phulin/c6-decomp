#include "Host/Scripting/Maps/Features.hpp"

#include <cmath>

namespace Host::Scripting::Maps {

namespace {

const char* const scoreRoll = "Resource Placement Score Adjust";

// Division by zero gives infinity or NaN, and neither is below the limit.
bool BelowShare(int count, int plots, double percent) {
    return std::ceil(count * 100.0 / plots) <= percent;
}

bool IsAdjacentToLand(const Script& script, int plot) {
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent != None && !script.game.Is(adjacent, Is::Water)) return true;
    }
    return false;
}

} // namespace

FeatureGenerator::FeatureGenerator(Script& script, std::optional<int> rainfall)
    : script_(script), game_(script.game), equator_((script.rules.height + 1) / 2) {
    int change;
    switch (rainfall.value_or(2)) {
    case 1: change = -4; break;
    case 2: change = 0; break;
    case 3: change = 4; break;
    default: change = script.Random(11, "Random Rainfall - Lua") - 5; break;
    }
    junglePercent_ = 40 + change;
    forestPercent_ = 18 + change;
    marshPercent_ = 3 + change / 2.0;
    oasisPercent_ = 1 + change / 4.0;
}

void FeatureGenerator::AddFeatures(bool riversStartInland) {
    game_.GenerateFloodplains(riversStartInland, 4, 10);
    AddIceToMap();
    for (int plot = 0; plot < script_.PlotCount(); ++plot) {
        if (game_.Is(plot, Is::Impassable) || game_.Get(plot, Value::Feature) != None) continue;
        if (game_.Is(plot, Is::Water)) {
            AddReef(plot);
            continue;
        }
        ++landPlots_;
        if (!AddMarsh(plot) && !AddJungle(plot)) AddForest(plot);
    }
}

void FeatureGenerator::AddFeaturesFromContinents() {
    const int fissure = script_.feature.geothermalFissure;
    const auto isOpen = [this](int plot) {
        return !game_.Is(plot, Is::Impassable) && game_.Get(plot, Value::Feature) == None;
    };

    std::vector<int> boundaryPlots;
    for (int plot = 0; plot < script_.PlotCount(); ++plot) {
        if (!isOpen(plot)) continue;
        if (game_.CanHaveFeature(plot, script_.feature.oasis, false)
            && BelowShare(oases_, landPlots_, oasisPercent_) && script_.Random(4, "Oasis Random") == 1) {
            game_.SetFeature(plot, script_.feature.oasis);
            ++oases_;
        }
        if (game_.CanHaveFeature(plot, fissure, false) && game_.FindSecondContinent(plot, 3))
            boundaryPlots.push_back(plot);
    }

    const double wanted = landPlots_ / 200.0;
    if (wanted > 0) AddFissures(boundaryPlots, wanted);
    if (wanted <= fissures_) return;

    std::vector<int> otherPlots;
    for (int plot = 0; plot < script_.PlotCount(); ++plot)
        if (isOpen(plot) && game_.CanHaveFeature(plot, fissure, false) && !game_.FindSecondContinent(plot, 3))
            otherPlots.push_back(plot);
    AddFissures(otherPlots, wanted);
}

void FeatureGenerator::AddFissures(const std::vector<int>& plots, double wanted) {
    for (const int plot : script_.Shuffled(plots)) {
        game_.SetFeature(plot, script_.feature.geothermalFissure);
        if (++fissures_ >= wanted) break;
    }
}

void FeatureGenerator::AddIceToMap() {
    const auto& phases = script_.rules.seaLevelEvents;
    if (phases.empty()) return;
    const int ice = script_.feature.ice;
    const int width = script_.rules.width;
    const int height = script_.rules.height;
    const double targetTiles = height * width * script_.rules.parameters.iceTilesPercent / 100.0;
    const double permanentTiles = targetTiles * (100 - phases.back().iceLoss) / 100;

    // Ice which never melts, on the two edge rows.
    const auto isOpenEdge = [&](int plot) {
        return game_.CanHaveFeature(plot, ice, false) && !IsAdjacentToLand(script_, plot);
    };
    int edgeTiles = 0;
    for (const int y : {0, height - 1})
        for (int x = 0; x < width; ++x)
            if (isOpenEdge(script_.Index(x, y))) ++edgeTiles;
    if (edgeTiles > 0) {
        const double percent = 100 * permanentTiles / edgeTiles;
        for (const int y : {0, height - 1}) {
            for (int x = 0; x < width; ++x) {
                const int plot = script_.Index(x, y);
                if (isOpenEdge(plot) && script_.Random(100, "Permanent Ice") <= percent) {
                    game_.SetFeature(plot, ice);
                    game_.AddIce(plot, None);
                }
            }
        }
    }

    // Then the ice each sea level rise melts, spreading from the last rise's
    // ice to the first's.
    if (phases.size() <= 1) return;
    struct Target {
        int plot;
        int adjacentIce;
        bool adjacentToLand;
    };
    for (std::size_t phase = phases.size(); phase-- > 0;) {
        const int loss = phases[phase].iceLoss - (phase == 0 ? 0 : phases[phase - 1].iceLoss);
        const double tiles = targetTiles * loss / 100;
        std::vector<Target> targets;
        for (int plot = 0; plot < script_.PlotCount(); ++plot) {
            const int adjacent = game_.AdjacentFeatureCount(plot, ice);
            if (adjacent > 0 && game_.CanHaveFeature(plot, ice, false))
                targets.push_back({plot, adjacent, IsAdjacentToLand(script_, plot)});
        }
        const double percent = 100 * tiles / double(targets.size());
        for (const Target& target : targets) {
            double chance = percent + 10 * target.adjacentIce;
            if (target.adjacentToLand) chance = chance / 5;
            if (script_.Random(100, "Permanent Ice") <= chance) {
                game_.SetFeature(target.plot, ice);
                game_.AddIce(target.plot, phases[phase].index);
            }
        }
    }
}

bool FeatureGenerator::Spreads(int plot, int feature) {
    int score = 300;
    switch (game_.AdjacentFeatureCount(plot, feature)) {
    case 0: break;
    case 1: score += 50; break;
    case 2:
    case 3: score += 150; break;
    case 4: score -= 50; break;
    default: score -= 200; break;
    }
    return script_.Random(450, scoreRoll) <= score;
}

bool FeatureGenerator::AddMarsh(int plot) {
    const int marsh = script_.feature.marsh;
    if (!game_.CanHaveFeature(plot, marsh, false) || !BelowShare(marshes_, landPlots_, marshPercent_)
        || !Spreads(plot, marsh))
        return false;
    game_.SetFeature(plot, marsh);
    ++marshes_;
    return true;
}

bool FeatureGenerator::AddJungle(int plot) {
    const int jungle = script_.feature.jungle;
    const double band = 20.0 * script_.rules.height / 180;
    const int y = script_.Y(plot);
    if (!game_.CanHaveFeature(plot, jungle, false) || y < equator_ - band || y > equator_ + band) return false;
    ++junglePlots_;
    if (!BelowShare(jungles_, junglePlots_, junglePercent_) || !Spreads(plot, jungle)) return false;
    game_.SetFeature(plot, jungle);
    const int terrain = game_.Get(plot, Value::Terrain);
    const bool hills = terrain == script_.terrain.plainsHills || terrain == script_.terrain.grassHills;
    game_.SetTerrain(plot, hills ? script_.terrain.plainsHills : script_.terrain.plains);
    ++jungles_;
    return true;
}

void FeatureGenerator::AddForest(int plot) {
    const int forest = script_.feature.forest;
    if (!game_.CanHaveFeature(plot, forest, false) || !BelowShare(forests_, landPlots_, forestPercent_)
        || !Spreads(plot, forest))
        return;
    game_.SetFeature(plot, forest);
    ++forests_;
}

void FeatureGenerator::AddReef(int plot) {
    const int reef = script_.feature.reef;
    const int y = script_.Y(plot);
    const double half = script_.rules.height / 2.0;
    if (!game_.CanHaveFeature(plot, reef, false) || std::abs(half - y) / half >= 0.78 * 0.9) return;
    ++reefPlots_;
    if (!BelowShare(reefs_, reefPlots_, 9)) return;

    int score = 3 * std::abs(y - equator_);
    switch (game_.AdjacentFeatureCount(plot, reef)) {
    case 0: score += 100; break;
    case 1: score += 125; break;
    case 2: score += 150; break;
    case 3:
    case 4: score += 175; break;
    default: score += 10000; break;
    }
    if (script_.Random(200, scoreRoll) >= score) {
        game_.SetFeature(plot, reef);
        ++reefs_;
    }
}

} // namespace Host::Scripting::Maps
