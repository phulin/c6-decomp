#pragma once

#include "c6/map_turn.hpp"
#include "c6/wonders.hpp"

namespace c6::harvest { struct World; }
namespace c6::unit_pillage { struct World; }

namespace c6::district_placement {

using builder::Id;
using builder::Hash;
using Plot = Map::Plot;
using CityRecord = found_city::Record;

struct Permissions {
    bool potential = false, remove_feature = false, harvest = false, valid_feature = false;
};

// Stable map nodes back the district pointers held by production and plot yields.
struct Placed {
    plot_yield::DistrictState state;
    DistrictWork work;
    Placed(Id type, Id plot) : state{type}, work{state, plot} {}
    Placed(const Placed&) = delete;
    Placed& operator=(const Placed&) = delete;
};

struct World {
    wonders::World& terrain; // Shared removals, harvesting, climate and improvement rules.
    std::span<const ZoningDefinition> definitions;
    std::map<Id, PlayerDistrictProduction*> players{};
    std::set<Id> valid_district_placement{}, hill_terrains{};
    std::span<const Id> expansion_order{}; // XP2 rows resolved to district indices, -1 for missing.
    const map_turn::RiverManager* rivers = nullptr;
    std::function<bool(Id plot, Id direction)> river_crossing{};
    Id population_per = 3;
    std::map<Id, Placed> placed{};
    std::function<void(Id player, Id district, Id improvement, Id plot)> award_create_yield{};

    harvest::World* harvest = nullptr;
    unit_pillage::World* pillage = nullptr;
    std::function<bool(Id district_owner, Id unit_owner)> at_war{};
    std::function<bool(Id owner, Id type, Id plot)> allocate{};
    std::function<void(DistrictWork&, bool complete, bool)> set_complete{};
    [[nodiscard]] bool IsAdjacentToCanalWonder(PlotCoord, bool complete) const;
    [[nodiscard]] DistrictWork* EditDistrictAt(PlotCoord) const;
    [[nodiscard]] Id GetNumDistrictsOfType(Id player, Id district, bool pillaged, bool incomplete) const;
    [[nodiscard]] bool CanBeBuiltAdjacentToCity(Id district, Id player) const;
    [[nodiscard]] Id GetCanalDistrict() const;
    [[nodiscard]] bool CanHaveCanal(const Plot*, const Plot* connection, bool allow_district) const;
    [[nodiscard]] bool CanHaveDistrict(const Plot*, Id district, Id player, Permissions, const CityRecord*) const;
    [[nodiscard]] bool CanHaveDistrict(const Plot*, Id district, Id player, Hash city) const;
    void DestroyDistrict(PlotCoord location);
    bool SetDistrictType(const Plot*, Id district, Id player);
    bool SetDistrictType(Id x, Id y, Id district, Id player);
    [[nodiscard]] bool flooded(Id plot) const;
};

struct Construction {
    World& world;
    CityRecord& city;
    void Bind(DistrictProduction&);
    DistrictWork* Create(PlotCoord, Id district, bool complete, bool notify);
    [[nodiscard]] Permissions permissions(const Plot*, Id district) const;
    [[nodiscard]] bool Allows(Id district, Id plot, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] DistrictPlacement Probe(Id district, Id plot, bool admission = false) const;
};

} // namespace c6::district_placement
