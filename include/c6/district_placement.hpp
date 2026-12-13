#pragma once

#include "c6/map_turn.hpp"
#include "c6/wonders.hpp"

namespace c6::harvest { struct World; }
namespace c6::builder { struct Routes; }
namespace c6::great_people { struct GreatPeople; }
namespace c6::unit_pillage { struct World; }

namespace c6::district_placement {

using builder::Id;
using builder::Hash;
using Plot = Map::Plot;
using CityRecord = found_city::Record;

[[nodiscard]] bool IsDefensible(const DistrictWork& district);

struct Permissions {
    bool potential = false, remove_feature = false, harvest = false, valid_feature = false;
};

// Stable map nodes back the district pointers held by production and plot yields.
struct Placed {
    plot_yield::DistrictState state;
    DistrictWork work;
    DistrictYields yields;
    plot_yield::PropertyMap properties{};
    DistrictCombat defenses{};
    TurnDistrict damage{UINT32_MAX, defenses.damage, defenses.outer_damage};
    Placed(const plot_yield::Rules&, const Plot&, std::size_t person_classes);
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
    std::function<void(Id owner, DistrictWork&)> register_district{}, unregister_district{};
    std::function<void(DistrictWork&, bool complete, bool)> set_complete{}; // Creation observer.
    std::function<void(Id owner, Id type, Hash city)> player_completed{};
    std::function<void(DistrictWork&, bool)> game_completed{};
    builder::Routes* routes = nullptr;
    std::function<CityDefenses(const CityRecord&)> city_defenses{};
    great_people::GreatPeople* people = nullptr;
    std::span<const Hash> person_unit_hashes{}; // Class definition order.
    std::function<void(Id owner, Id person_class)> award_person{};
    std::function<void(CityRecord&, Id type, PlotCoord)> create_unit{};
    // Optional per-owner, per-district EASTL hash traversal order for multiple awards.
    std::function<std::span<const Hash>(Id owner, Hash district)> grant_order{};
    [[nodiscard]] Id GreatPersonClassTypeForUnitHash(Hash unit) const;
    void SetComplete(DistrictWork*, bool complete, bool notify);
    [[nodiscard]] bool IsAdjacentToCanalWonder(PlotCoord, bool complete) const;
    [[nodiscard]] DistrictWork* EditDistrict(NotificationTarget) const;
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
    void Bind(DistrictProduction&);
    DistrictWork* Create(PlotCoord, Id district, bool complete, bool notify);
    DistrictWork* Create(Id x, Id y, Id district, bool complete, bool notify);
    [[nodiscard]] Permissions permissions(const Plot*, Id district) const;
    [[nodiscard]] bool Allows(Id district, Id plot, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] DistrictPlacement Probe(Id district, Id plot, bool admission = false) const;
};

} // namespace c6::district_placement

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2be2c10
// DWARF Rules_Districts.cpp:30; GameCore::Rules::Districts::Get()
GameCore::Rules::Districts::Instance & GameCore::Rules::Districts::Get();
#endif // XP2 scaffold: outside stock declarations
