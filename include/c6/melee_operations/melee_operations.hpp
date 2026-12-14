#pragma once

#include "c6/city_combat/city_range_attack.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"

namespace c6::religious_actions { struct Rules; }

namespace c6::melee_operations {

using ranged_operations::Actor;
using ranged_operations::Hash;
using ranged_operations::District;
using ranged_operations::Id;
using ranged_operations::Results;
using ranged_operations::Unit;
using ranged_operations::World;

[[nodiscard]] bool IsBetterReligiousDefenderThan(const Unit*, const Unit*, const Unit* attacker);
[[nodiscard]] bool IsEnemyDefensibleDistrict(const movement::Placement&, PlotCoord, Id player);
[[nodiscard]] Hash GetDefenderCount(const movement::Placement&, PlotCoord, Id player,
                                    bool religious, std::span<const Id> layers);

// Live city, pressure and relic managers shared with religious unit actions.
struct ReligiousCombat {
    religious_actions::Rules& actions;
    struct Site {
        Id type;
        const religion::CityReligion& city;
        Id faith_including_buildings;
    };
    // District types with AllowsHolyCity in definition order.
    std::vector<Id> holy_city_districts{};
    std::function<std::optional<Site>(PlotCoord)> district{};
    std::function<Id(Id)> religion_index{};

    [[nodiscard]] Id GetReligiousTerrainBonus(const movement::Placement&, const Map::Plot*,
                                              std::span<const Id> layers) const;
    [[nodiscard]] Id GetTerritoryBonus(const Actor&, const Map::Plot*, ranged_operations::Type) const;
    [[nodiscard]] Id GetPlayerReligionSpecificReligionCombatBonus(const Unit&, ranged_operations::Type) const;
    void spread(const Actor& victor, const Actor& loser, PlotCoord) const;
};

[[nodiscard]] Id GetReligiousSupportBonus(const movement::Placement&, const Actor&);
[[nodiscard]] Id GetReligiousFlankingBonus(const movement::Placement&, const Actor&, const Map::Plot*);

struct Building {
    Id outer_hp = 0, cost = 0;
    bool capital = false, wonder = false, pillage = true;
};

struct ConquestFormation {
    Id upgrades = 0;
    const UnitTraining* training = nullptr;
    std::function<Id(const Actor&)> air_slots{};
    void ChangeUpgradeMilitaryFormationOnCityConquestCount(Id change);
    [[nodiscard]] bool IsUpgradeMilitaryFormationOnCityConquest() const;
};

[[nodiscard]] Id GetMilitaryFormation(const Actor&);

struct Conquest {
    using City = found_city::Record;
    city_transfer::World& transfers;
    std::vector<Building> buildings{};
    bool keep_all = false;
    // Bind live city districts in iteration order and refresh placement after a transfer.
    std::function<std::vector<District*>(City&)> districts{};
    std::function<void(District&)> pillage{};
    std::function<void(City&, Id)> remove_building{};
    std::function<Id(Actor&, Actor*, PlotCoord, std::optional<WorkerCityID>)> try_capture{};
    std::function<void(Actor&, Actor*, PlotCoord)> death_notice{};
    std::function<void(Id, Id, PlotCoord)> religious_death{};
    std::function<void(Id, City&, Actor*)> before_transfer{};
    std::function<void(Id, City&)> after_transfer{};
    std::map<Id, ConquestFormation> formations{};
    std::function<void(City&, Actor&)> assign_defender{};
    std::function<District*(City&)> center_district{};
    // Return an externally chosen Destroy directive or leave the decision pending.
    std::function<std::optional<Id>(City&)> disposition{};

    void KillCaptureGarrisonUnits(const World&, District&, Id owner, Actor*, std::optional<WorkerCityID>, Id layer) const;
    void KillCaptureGarrisonUnits(const World&, District&, Id owner, Actor*, std::optional<WorkerCityID>) const;
    void RemoveDefensiveBuildings(City&, const District&) const;
    void DestroyBuildingsOnCapture(City&, const District&) const;
    District* Capture(const World&, District&, Id owner, Actor*) const;
};

// Bind the same diplomacy state as the city ranged attack manager.
struct War {
    std::function<city_range_attack::Weariness(Id, Id)> weariness;
    Id era_warmonger_points = 0;

    void ApplyWarWeariness(const Results&, const movement::Placement&,
                           const initialization::Initializer* game = nullptr) const;
};

} // namespace c6::melee_operations
