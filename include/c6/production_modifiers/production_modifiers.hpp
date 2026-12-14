#pragma once

#include "c6/production.hpp"

namespace c6::city_transfer { struct CityRules; }
namespace c6::production_commands { struct Player; }
namespace c6::found_city { struct Player; }

namespace c6::production_modifiers {

using Index = std::int32_t;

// Resolved argument processor results. Scalar Amount and the Amount list are raw Q8.
struct Arguments {
    Index amount_q8 = 0;
    bool not_specialty = false;
    std::optional<bool> is_wonder{};
    Index district = -1, project = -1, feature = -1;
    std::span<const Index> buildings{}, districts{}, units{}, amounts_q8{};
    Index start_era = -1, end_era = -1, era = -1;
    std::string promotion_class = "XXX_NO_PROMOTION_CLASS_GIVEN_XXX";
    std::string domain{}, unit_domain{}, unit_promotion_class{};
    Index unit = -1, building = -1;
    std::string tag{};
    bool ignore_prereqs = true, include_wonder = true;
    std::optional<Index> yield{}; // Completion effects default to 0, other effects to -1.
    Index unit_production_percent_q8 = 0, building_production_percent_q8 = 0;
    Index civic = -1, tech = -1, improvement = -1;
    bool keep_overflow = true, ban_district_buildings = false;
    bool yield_based_on_appeal = false, must_replace_improvement = false;
    Index unit_promotion_class_index = -1, unit_ability = -1;
};

struct UnitTarget {
    // A present city interface with a null instance still takes priority.
    std::optional<CityBuildQueue*> city{};
    const UnitTraining* player = nullptr;
};

[[nodiscard]] Index GetEra(const TrainingDefinition*, const initialization::Configuration&,
    bool has_context = true);

struct AdjustAllDistrictProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustRiverWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustWonderProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustAllUnitProductionModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustAdjacentCityRiverBuildingProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustAdjacentCityRiverDistrictProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustCityStrategicResourceRequirementModifier {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustAllBuildingProductionModifier {
    Index amount = 0;
    bool is_wonder = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustCityProductionBuilding {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

};

struct AdjustCityProductionDistrict {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

};

struct AdjustCityProductionUnit {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityYields* city) const;
    bool Remove(CityYields* city) const;

};

struct AdjustDistrictAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustWonderAdjacentNaturalWonderProduction {
    Index feature = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustDistrictBuildingProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustAllProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustSpaceRaceProjectsProduction {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustProjectProduction {
    Index project = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustDistrictProduction {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue);
    bool Remove(CityBuildQueue& queue);

};

struct AdjustAllDistrictsProduction {
    Index amount = 0;
    bool not_specialty = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustBuildingProduction {
    Index amount = 0;
    std::vector<Index> buildings{}, districts{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustWonderEraProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    bool is_wonder = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

};

struct AdjustCityAllMilitaryUnitsProduction {
    Index amount = 0, start_era = -1, end_era = -1;
    std::string promotion_class{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

};

struct AdjustUnitDomainProduction {
    std::string domain{};
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustCityCorpsArmyProduction {
    Index amount = 0;
    std::string unit_domain{};
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustUnitTagEraProduction {
    std::string unit_promotion_class{};
    Index era = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const initialization::Configuration& config) const;
    bool Remove(CityBuildQueue& queue, const initialization::Configuration& config) const;

};

struct AdjustUnitProduction {
    std::vector<Index> units{}, amounts{};
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

};

struct AdjustExtraUnitCopy {
    Index unit = -1, amount = 0;
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

};

struct AdjustExtraUnitCopyTag {
    std::string tag{};
    Index amount = 0;
    bool Initialize(const Arguments& args);
    void AttachModifier(Index);
    void DetachModifier(Index);
    void BeforeUpdate(Index);
    void AfterUpdate(Index);
    [[nodiscard]] bool SupportsRemove() const;
    bool Apply(UnitTarget target) const;
    bool Apply(CityBuildQueue& queue) const;
    bool Apply(const UnitTraining& training) const;
    bool Remove(UnitTarget target) const;
    bool Remove(CityBuildQueue& queue) const;
    bool Remove(const UnitTraining& training) const;

};

struct GrantCityYieldUnitCreated {
    Index yield = 0, percent = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CompletionYields& city) const;
    bool Remove(CompletionYields& city) const;

};

struct GrantCityYieldBuildingCreated {
    Index yield = 0, percent = 0;
    bool include_wonder = true;
    bool Initialize(const Arguments& args);
    bool Apply(CompletionYields& city, wonders::Construction& wonders) const;
    bool Remove(CompletionYields& city, wonders::Construction& wonders) const;

};

struct GrantFreeBuilding {
    Index building = -1;
    bool ignore_prereqs = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantFreeBuildingIgnore {
    Index building = -1;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantFreeCheapestBuilding {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    [[nodiscard]] static bool MatchesCivic(std::uint32_t candidate, std::uint32_t hash);
    [[nodiscard]] static bool MatchesTech(std::uint32_t candidate, std::uint32_t hash);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustCityExtraDistricts {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(DistrictProduction& city) const;
    bool Remove(DistrictProduction& city) const;

};

struct AdjustPlayerUnitProjectPercent {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(production_commands::Player& player) const;
    bool Remove(production_commands::Player& player) const;

};

struct AdjustPlayerUnitWonderPercent {
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(production_commands::Player& player) const;
    bool Remove(production_commands::Player& player) const;

};

struct AdjustValidFeaturesDistricts {
    Index district = -1, feature = -1;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue) const;
    bool Remove(CityBuildQueue& queue) const;

};

struct AdjustDistrictPrereq {
    Index district = -1, civic = -1, tech = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player) const;
    bool Remove(PlayerDistrictProduction& player) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct PlayerAdjustEnvoysNonSpecialty {
    Index amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

};

struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed {
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

};

struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept {
    Index district = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

};

struct PlayerAdjustSpecificDistrictGrantEnvoys {
    Index district = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

};

struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass {
    Index district = -1, promotion_class = -1, ability = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

};

struct PlayerDistrictCreateUnit {
    Index district = -1, unit = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player);
    bool Remove(PlayerDistrictProduction& player) const;

};

struct PlayerDistrictCreateYield {
    Index yield = -1, district = -1, amount = 0, improvement = -1;
    bool per_appeal = false, require_improvement = false;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerDistrictProduction& player) const;
    bool Remove(PlayerDistrictProduction& player) const;

};

struct PlayerUnitBuildDisabled {
    Index unit = -1;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerUnitProduction& player) const;
    bool Remove(PlayerUnitProduction& player) const;

};

struct AdjustPlayerBuffUnitProductionYield {
    PurchaseYield yield = PurchaseYield::none;
    Index amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(PlayerUnitProduction& player) const;
    bool Remove(PlayerUnitProduction& player) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerBanCityProduction {
    Index building = -1, district = -1, project = -1;
    bool ban_district_buildings = false;
    bool Initialize(const Arguments& args);
    bool Apply(city_transfer::CityRules& rules, found_city::Player& cities) const;
    bool Remove(city_transfer::CityRules& rules, found_city::Player& cities) const;

};

struct GrantProductionInCity {
    Index amount = 0;
    bool keep_overflow = true;
    bool Initialize(const Arguments& args);
    bool Apply(CityBuildQueue& queue, const ProductionRules& rules) const;
    bool Remove(CityBuildQueue& queue) const;
    [[nodiscard]] bool SupportsRemove() const;

};

} // namespace c6::production_modifiers
