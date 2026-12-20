#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"

#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Configuration/Player/SlotOrder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "GameCore/Player/DistrictCreateYield.hpp"
#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "GameCore/Player/DistrictUnlockTech.hpp"


#include <EASTL/vector.h>

#include <cstdint>
#include <deque>
#include "Types/Vector.hpp"
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

class AutoVariableString;
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::City { struct Instance; }

namespace Simulation {

struct ProductionDiagnostics;
namespace DistrictConstruction { struct World; }

struct ZoningDefinition {
    std::string type{};
    std::uint32_t hash = 0;
    std::int32_t cost = 0, model = -1, parameter = 0;
    bool requires_placement = true, internal = false, one_per_city = true;
    bool canal = false, one_per_river = false;
    std::int32_t technology = -1, civic = -1;
    bool requires_population = false;
    float max_per_player = -1;
    std::span<const std::int32_t> exclusive{};
    bool allows_holy_city = false;
    std::string military_domain{};
    bool coast = false, adjacent_land = false, no_adjacent_city = false, aqueduct = false;
    std::span<const std::int32_t> required_features{}, valid_terrains{};
    bool present = true;
    std::optional<std::int32_t> hit_points{};
    std::optional<std::uint32_t> replaces_hash{};
    bool city_center = false;
    // Building collection references, in definition order for the free-building grant.
    std::span<const std::int32_t> building_references{};
};

} // namespace Simulation

namespace GameCore { enum class UnitTypes : int; }
namespace GameCore::Player { struct Instance; }

namespace Simulation {

struct DistrictWork;

}

namespace GameCore::Player {

struct Districts {
    [[nodiscard]] static Districts Construct(Instance*);
    std::span<const Simulation::ZoningDefinition> definitions;

    Simulation::ProductionCosts scaling{};
    std::int32_t city_count = 0;
    std::optional<std::int32_t> era_rate{};
    std::function<std::int32_t(std::int32_t)> district_count{};
    std::function<std::int32_t()> average_constructable_q8{};
    // Empty replacement table means identity for valid definitions.
    std::span<const std::int32_t> build_districts{};
    std::function<bool(std::int32_t)> banned{};

    std::vector<std::int32_t> banned_districts{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    Districts(std::span<const Simulation::ZoningDefinition> definitions = {}, std::vector<int> costs = {},
              Instance* player = nullptr, Simulation::ArchiveSync* sync = nullptr);
    void Uninitialize();
    std::uint64_t archive_id = UINT32_MAX;
    FAutoArchiveClassContainer<Districts> m_syncArchive;
    ParentPtr<Instance> owner;
    // District placement owns the objects. The player indexes occupied slots.
    using List = std::map<std::uint32_t, Simulation::DistrictWork*, Simulation::Initialization::SlotOrder>;
    List districts{};
    std::deque<std::uint16_t> free_slots{};
    std::uint32_t slot_capacity = 0, peak_slot = 0, district_serial = 0;
    void AddBlock();
    void Reserve(std::uint32_t count);
    void Clear();
    [[nodiscard]] bool Add(Simulation::DistrictWork&);
    [[nodiscard]] const Simulation::DistrictWork* AddAt(std::uint32_t id, Simulation::DistrictWork&);
    [[nodiscard]] const Simulation::DistrictWork* CreateAt(std::uint32_t id, Simulation::DistrictWork&);
    [[nodiscard]] bool Remove(std::uint32_t id);
    Simulation::DistrictWork* Create(Simulation::DistrictConstruction::World&, std::int32_t x, std::int32_t y,
                         std::int32_t type, GameCore::City::Instance&);
    Simulation::DistrictWork* Create(Simulation::DistrictConstruction::World&, Simulation::PlotCoord, std::int32_t type, GameCore::City::Instance&);
    void Destroy(const Simulation::DistrictWork*);

    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();

    Simulation::DistrictConstruction::World* sites = nullptr;
    FAutoVariable<int, Districts> m_iFreeBuildingWhenSpecialtyDistrictConstructed{"m_iFreeBuildingWhenSpecialtyDistrictConstructed", m_syncArchive};
    FAutoVariable<int, Districts> m_iEnvoysNonSpecialty{"m_iEnvoysNonSpecialty", m_syncArchive};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_aCurrentDistrictCost{"m_aCurrentDistrictCost", m_syncArchive};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept{"m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept", m_syncArchive};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_aSpecificDistrictGrantEnvoys{"m_aSpecificDistrictGrantEnvoys", m_syncArchive};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_aDistrictCannotBeBuiltAdjacentToCity{"m_aDistrictCannotBeBuiltAdjacentToCity", m_syncArchive};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_aFeatureRequiredForSpecialtyDistricts{"m_aFeatureRequiredForSpecialtyDistricts", m_syncArchive};
    FAutoVariable<::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>, Districts> m_districtBuildMap{"m_districtBuildMap", m_syncArchive};
    FAutoVariable<eastl::vector<DistrictCreateYield>, Districts> m_aCreationYields{"m_aCreationYields", m_syncArchive};
    FAutoVariable<eastl::vector<DistrictCreateUnit>, Districts> m_aCreationUnits{"m_aCreationUnits", m_syncArchive};
    FAutoVariable<eastl::vector<DistrictAndBuildingsCreateUnitWithAbilityByClass>, Districts> m_aDistrictAndBuildingsCreationUnits{"m_aDistrictAndBuildingsCreationUnits", m_syncArchive};
    FAutoVariable<eastl::vector<DistrictUnlockTech>, Districts> m_aUnlockTechs{"m_aUnlockTechs", m_syncArchive};
    FAutoVariable<eastl::vector<DistrictUnlockCivic>, Districts> m_aUnlockCivics{"m_aUnlockCivics", m_syncArchive};

    int& free_buildings = m_iFreeBuildingWhenSpecialtyDistrictConstructed.m_value;
    int& non_specialty_envoys = m_iEnvoysNonSpecialty.m_value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& costs = m_aCurrentDistrictCost.m_value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& free_building_exceptions = m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.m_value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& district_envoys = m_aSpecificDistrictGrantEnvoys.m_value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& no_adjacent_city = m_aDistrictCannotBeBuiltAdjacentToCity.m_value;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& required_features = m_aFeatureRequiredForSpecialtyDistricts.m_value;
    ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>& replacements = m_districtBuildMap.m_value;

    [[nodiscard]] const eastl::vector<DistrictCreateYield>& CreationYields() const;
    [[nodiscard]] const eastl::vector<DistrictCreateUnit>& CreationUnits() const;
    [[nodiscard]] const eastl::vector<DistrictAndBuildingsCreateUnitWithAbilityByClass>& AbilityGrants() const;
    [[nodiscard]] const eastl::vector<DistrictUnlockTech>& UnlockTechs() const;
    [[nodiscard]] const eastl::vector<DistrictUnlockCivic>& UnlockCivics() const;

    template<class T>
    static T& StreamValue(FAutoVariable<T, Districts>& field) { return field.m_value; }

    void OnDistrictConstructed(Simulation::DistrictWork*, bool constructed);
    void OnBuildingConstructed(GameCore::City::Instance*, std::int32_t type, std::int32_t plot, bool constructed);
    void AddDistrictAndBuildingsCreateUnitWithAbilityByClass(UnitAbilityTypes ability, DistrictTypes type,
                                                           UnitPromotionClassTypes promotion_class);
    void RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(UnitAbilityTypes ability, DistrictTypes type,
                                                              UnitPromotionClassTypes promotion_class);
    void CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(DistrictTypes type, GameCore::City::Instance*);
    void AddFreeBuildingWhenSpecialtyDistrictConstructed();
    void RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    [[nodiscard]] bool GetFreeBuildingWhenSpecialtyDistrictConstructed() const;
    void ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(std::int32_t type, std::int32_t delta);
    [[nodiscard]] bool GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(std::int32_t type) const;
    void ChangeEnvoysNonSpecialty(std::int32_t delta);
    [[nodiscard]] std::int32_t GetEnvoysNonSpecialty() const;
    void ChangeSpecificDistrictGrantEnvoys(std::int32_t type, std::int32_t delta);
    [[nodiscard]] std::int32_t GetSpecificDistrictGrantEnvoys(std::int32_t type) const;

    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::const_iterator begin() const;
    [[nodiscard]] List::const_iterator end() const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    [[nodiscard]] std::uint32_t FindCityConstructing(std::int32_t type);
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] std::uint32_t GetCount() const;
    void SetDistrictUnlockTech(DistrictTypes district, TechTypes tech);
    void SetDistrictUnlockCivic(DistrictTypes district, CivicTypes civic);
    [[nodiscard]] CivicTypes FindDistrictUnlockModifiedCivic(DistrictTypes district) const;
    [[nodiscard]] TechTypes FindDistrictUnlockModifiedTech(DistrictTypes district) const;
    [[nodiscard]] bool HasDistrictUnlockModifiedTech(DistrictTypes district) const;
    [[nodiscard]] bool HasDistrictUnlockModifiedCivic(DistrictTypes district) const;
    void AddDistrictCreateUnit(DistrictTypes district, UnitTypes unit);
    void RemoveDistrictCreateUnit(DistrictTypes district);
    [[nodiscard]] std::int32_t ResolveCreationUnit(std::uint32_t unit) const;
    void AddDistrictCreateYield(YieldTypes yield, DistrictTypes district, std::int32_t amount,
        bool per_appeal, bool require_improvement, ImprovementTypes improvement);
    void RemoveDistrictCreateYield(YieldTypes yield, DistrictTypes district);
    [[nodiscard]] int GetDistrictCreationYield(YieldTypes& yield, DistrictTypes district, const Map::Plot::Instance* plot) const;
    void AwardDistrictCreateYield(std::int32_t district, std::int32_t improvement,
        const GameCore::Map::IInstance::Plot&, const GameCore::Map::Improvement::Yields&) const;
    [[nodiscard]] bool IsCityProductionBanned(std::int32_t district) const;
    void AddDistrictCannotBeBuiltAdjacentToCity(std::int32_t district);
    void RemoveDistrictCannotBeBuiltAdjacentToCity(std::int32_t district);
    [[nodiscard]] bool GetDistrictCannotBeBuiltAdjacentToCity(std::int32_t district) const;
    void AddFeatureRequiredForSpecialtyDistricts(std::int32_t feature);
    void RemoveFeatureRequiredForSpecialtyDistricts(std::int32_t feature);
    [[nodiscard]] bool HasAnyRequiredFeatures() const;
    [[nodiscard]] bool HasThisRequiredFeatureForSpecialtyDistrict(std::int32_t feature, std::int32_t district) const;
    [[nodiscard]] std::int32_t GetBuildDistrict(std::int32_t type) const;
    [[nodiscard]] bool CanEverZone(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetMilitaryDomainDistrict(std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetDistrictIndex(std::int32_t type) const;
    [[nodiscard]] bool HaveTechToZone(std::int32_t index, std::int32_t* missing = nullptr) const;
    [[nodiscard]] bool HaveCivicToZone(std::int32_t index, std::int32_t* missing = nullptr) const;
    [[nodiscard]] bool HaveTechAndCivicToZone(std::int32_t index, Simulation::ProductionDiagnostics* = nullptr) const;

    [[nodiscard]] std::int32_t GetCost(std::int32_t index) const;
    std::int32_t RecomputeCost(std::int32_t index);
    [[nodiscard]] UnitTypes GetDistrictCreationUnit(DistrictTypes district) const;

public:
    // XP2 declaration 0x2ae08f0
    ~Districts();
    // XP2 declaration 0x2ae21f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
