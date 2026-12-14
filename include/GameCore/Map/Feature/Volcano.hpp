#pragma once

#include "GameCore/Map/Feature/Manager.hpp"

namespace c6::map_turn {

struct StoreVolcanoPlot {
    std::vector<Id>& plots;
    void operator()(const Map::Plot*) const;
};

struct NamedVolcano {
    Id type;
    bool operator()(const world::Volcano&) const;
};

// Full map feature component. Turn-only callers can use its FeatureManager
// interface without constructing the terrain and climate services.
struct VolcanoManager : FeatureManager {
    VolcanoManager(terrain::Builder&, world::RandomEvents&, random_events::Manager&, const RiverManager&);
    terrain::Builder& terrain;
    world::RandomEvents& world;
    random_events::Manager& events;
    const RiverManager& rivers;
    const Map* parent = nullptr;
    std::vector<std::vector<Id>> plot_data{};

    void Initialize(const Map*);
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

} // namespace c6::map_turn
