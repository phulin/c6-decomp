#pragma once

#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/DistrictYields.hpp"
#include "GameCore/District/Turn.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

namespace GameCore::ObjectPairing { struct Manager; }

namespace Simulation { struct ZoningDefinition; }
namespace Simulation::Harvest { struct World; }
namespace GameCore::Map::Route { struct Builder; }
namespace GameCore::Game { struct GreatPeople; }
namespace Simulation::UnitPillage { struct World; }

namespace Simulation::DistrictConstruction {

using Builder::Id;
using Builder::Hash;
using Plot = GameCore::Map::IInstance::Plot;
using CityRecord = GameCore::City::Instance;

[[nodiscard]] bool IsDefensible(const DistrictWork& district);

struct Permissions {
    bool potential = false, remove_feature = false, harvest = false, valid_feature = false;
};

// Stable map nodes back the district pointers held by production and plot yields.
struct Placed {
    PlotYield::DistrictState state;
    DistrictWork work;
    DistrictYields yields;
    GameCore::District::Instance instance;
    GameCore::District::Combat& defenses = instance.m_kCombat;
    TurnDistrict damage{UINT32_MAX, defenses.damage, defenses.outer_damage};
    Placed(const GameCore::Map::Improvement::Yields&, const Plot&, std::size_t person_classes, World* world = nullptr);
    ~Placed();
    Placed(const Placed&) = delete;
    Placed& operator=(const Placed&) = delete;
};

struct World {
    Wonders::World& terrain; // Shared removals, harvesting, climate and improvement rules.
    std::span<const ZoningDefinition> definitions;
    std::map<Id, GameCore::Player::Districts*> players{};
    std::set<Id> valid_district_placement{}, hill_terrains{};
    std::span<const Id> expansion_order{}; // XP2 rows resolved to district indices, -1 for missing.
    const GameCore::Map::River::Manager* rivers = nullptr;
    std::function<bool(Id plot, Id direction)> river_crossing{};
    Id population_per = 3;
    std::map<Id, Placed> placed{};
    std::function<void(Id player, Id district, Id improvement, Id plot)> award_create_yield{};

    Harvest::World* harvest = nullptr;
    UnitPillage::World* pillage = nullptr;
    std::function<bool(Id district_owner, Id unit_owner)> at_war{};
    std::function<bool(Id owner, Id type, Id plot)> allocate{};
    std::function<void(Id owner, DistrictWork&)> register_district{}, unregister_district{};
    std::function<void(DistrictWork&, bool complete, bool)> set_complete{}; // Creation observer.
    std::function<void(Id owner, Id type, Hash city)> player_completed{};
    std::function<void(DistrictWork&, bool)> game_completed{};
    GameCore::Map::Route::Builder* routes = nullptr;
    std::function<CityDefenses(const CityRecord&)> city_defenses{};
    GameCore::Game::GreatPeople* people = nullptr;
    std::span<const Hash> person_unit_hashes{}; // Class definition order.
    std::function<void(Id owner, Id person_class)> award_person{};
    std::function<void(CityRecord&, Id type, PlotCoord)> create_unit{};
    // Optional per-owner, per-district EASTL hash traversal order for multiple awards.
    std::function<std::span<const Hash>(Id owner, Hash district)> grant_order{};
    GameCore::ObjectPairing::Manager* pairing = nullptr;
    [[nodiscard]] Id GreatPersonClassTypeForUnitHash(Hash unit) const;
    void SetComplete(DistrictWork*, bool complete, bool notify);
    [[nodiscard]] bool IsAdjacentToCanalWonder(PlotCoord, bool complete) const;
    [[nodiscard]] DistrictWork* GetDefensibleDistrict(PlotCoord) const;
    [[nodiscard]] DistrictWork* EditDistrict(GameCore::Player::ComponentID) const;
    [[nodiscard]] DistrictWork* EditDistrict(Id owner, Hash id) const;
    [[nodiscard]] DistrictWork* EditDistrictAt(Hash index) const;
    [[nodiscard]] DistrictWork* EditDistrictAt(PlotCoord) const;
    [[nodiscard]] Id GetNumDistrictsOfType(Id player, Id district, bool pillaged, bool incomplete) const;
    [[nodiscard]] bool CanBeBuiltAdjacentToCity(Id district, Id player) const;
    [[nodiscard]] Id GetCanalDistrict() const;
    [[nodiscard]] bool CanHaveCanal(const Plot*, const Plot* connection, bool allow_district) const;
    [[nodiscard]] bool CanHaveDistrict(const Plot*, Id district, Id player, Permissions, const CityRecord*) const;
    [[nodiscard]] bool CanHaveDistrict(const Plot*, Id district, Id player, Hash city) const;
    void DestroyDistrict(PlotCoord location);
    void RemoveOnePerRiverDistrictFromCities(Id district, Id river, WorkerCityID except);
    bool SetDistrictType(const Plot*, Id district, Id player);
    bool SetDistrictType(Id x, Id y, Id district, Id player);
    [[nodiscard]] bool flooded(Id plot) const;
};

struct Construction {
    World& world;
    CityRecord& city;
    void Bind(GameCore::City::Districts&);
    DistrictWork* Create(PlotCoord, Id district, bool complete, bool notify);
    DistrictWork* Create(Id x, Id y, Id district, bool complete, bool notify);
    [[nodiscard]] Permissions permissions(const Plot*, Id district) const;
    [[nodiscard]] bool Allows(Id district, Id plot, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] DistrictPlacement Probe(Id district, Id plot, bool admission = false) const;
};

} // namespace Simulation::DistrictConstruction
