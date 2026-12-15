#pragma once

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace Simulation { struct UnitTraining; }
namespace Simulation::ReligiousActions { struct Rules; }

namespace Simulation::MeleeOperations {

using RangedOperations::Actor;
using RangedOperations::Hash;
using RangedOperations::District;
using RangedOperations::Id;

using RangedOperations::Unit;

[[nodiscard]] bool IsBetterReligiousDefenderThan(const Unit*, const Unit*, const Unit* attacker);
[[nodiscard]] bool IsEnemyDefensibleDistrict(const GameCore::Rules::Players::Shared::Instance&, PlotCoord, Id player);
[[nodiscard]] Hash GetDefenderCount(const GameCore::Rules::Players::Shared::Instance&, PlotCoord, Id player,
                                    bool religious, std::span<const Id> layers);

// Live city, pressure and relic managers shared with religious unit actions.
struct ReligiousCombat {
    ReligiousActions::Rules& actions;
    struct Site {
        Id type;
        const GameCore::City::Religion& city;
        Id faith_including_buildings;
    };
    // District types with AllowsHolyCity in definition order.
    std::vector<Id> holy_city_districts{};
    std::function<std::optional<Site>(PlotCoord)> district{};
    std::function<Id(Id)> religion_index{};

    [[nodiscard]] Id GetReligiousTerrainBonus(const GameCore::Rules::Players::Shared::Instance&, const GameCore::Map::IInstance::Plot*,
                                              std::span<const Id> layers) const;
    [[nodiscard]] Id GetTerritoryBonus(const Actor&, const GameCore::Map::IInstance::Plot*, RangedOperations::Type) const;
    [[nodiscard]] Id GetPlayerReligionSpecificReligionCombatBonus(const Unit&, RangedOperations::Type) const;
    void spread(const Actor& victor, const Actor& loser, PlotCoord) const;
};

[[nodiscard]] Id GetReligiousSupportBonus(const GameCore::Rules::Players::Shared::Instance&, const Actor&);
[[nodiscard]] Id GetReligiousFlankingBonus(const GameCore::Rules::Players::Shared::Instance&, const Actor&, const GameCore::Map::IInstance::Plot*);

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
    using City = GameCore::City::Instance;
    CityTransfer::World& transfers;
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

    void KillCaptureGarrisonUnits(const GameCore::Combat::Manager&, District&, Id owner, Actor*, std::optional<WorkerCityID>, Id layer) const;
    void KillCaptureGarrisonUnits(const GameCore::Combat::Manager&, District&, Id owner, Actor*, std::optional<WorkerCityID>) const;
    void RemoveDefensiveBuildings(City&, const District&) const;
    void DestroyBuildingsOnCapture(City&, const District&) const;
    District* Capture(const GameCore::Combat::Manager&, District&, Id owner, Actor*) const;
};

// Bind the same diplomacy state as the city ranged attack manager.
struct War {
    std::function<CityRangeAttack::Weariness(Id, Id)> weariness;
    Id era_warmonger_points = 0;

    void ApplyWarWeariness(const GameCore::Combat::Results&, const GameCore::Rules::Players::Shared::Instance&,
                           const Initialization::Initializer* game = nullptr) const;
};

} // namespace Simulation::MeleeOperations
