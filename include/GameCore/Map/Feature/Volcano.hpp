#pragma once

#include "GameCore/Map/Feature/Manager.hpp"

namespace Simulation::MapTurn {

struct StoreVolcanoPlot {
    std::vector<Id>& plots;
    void operator()(const GameCore::Map::IInstance::Plot*) const;
};

struct NamedVolcano {
    Id type;
    bool operator()(const GameCore::Map::Feature::Volcano&) const;
};

// Full map feature component. Turn-only callers can use its FeatureManager
// interface without constructing the terrain and climate services.
struct VolcanoManager : GameCore::Map::Feature::Manager {
    VolcanoManager(GameCore::Map::Terrain::Builder&, World::RandomEvents&, Simulation::RandomEvents::Manager&, const GameCore::Map::River::Manager&);
    GameCore::Map::Terrain::Builder& terrain;
    World::RandomEvents& world;
    Simulation::RandomEvents::Manager& events;
    const GameCore::Map::River::Manager& rivers;
    const GameCore::Map::IInstance* parent = nullptr;
    std::vector<std::vector<Id>> plot_data{};

    void Initialize(const GameCore::Map::IInstance*);
    void Uninitialize();
    void Reset();
    void RebuildVolcanoMap();
    [[nodiscard]] Id GetVolcanoType(Id plot) const;
    [[nodiscard]] bool CanSufferEruption(Id plot) const;
    [[nodiscard]] bool IsActive(Id plot) const;
    [[nodiscard]] bool IsErupting(Id plot, Id turn, Id* severity = nullptr, Id* remaining = nullptr) const;
    [[nodiscard]] bool IsAffectedByEruption(Id plot, Id turn, Id* severity = nullptr,
                                            Id* remaining = nullptr) const;
    [[nodiscard]] bool IsTileEruptionSusceptible(Id plot) const;
};

} // namespace Simulation::MapTurn
