#pragma once

#include "c6/city_turn.hpp"
#include "c6/village/village.hpp"

#include <memory>
#include <string>

namespace c6::city_transfer { struct CityRules; }
namespace c6::found_city { struct Player; }
namespace c6::modifiers { struct ModifierObject; }
namespace c6::wonders { struct World; }

namespace c6::growth_effects {

using Id = std::int32_t;
using found_city::Record;
using village::AdjustCityPopulation;

// Numeric values come from the argument processor in signed Q8. Definition
// arguments are resolved indices, with -1 for an absent definition.

struct AdjustAddAmenityPerAdjacentLuxury {
    bool add = false;
    bool Initialize(bool add_amenity = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustBuildingHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCitiesFreshWaterBonus {
    bool bonus = false;
    bool Initialize(bool has_bonus = false);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

};

struct AdjustCityAmenitiesFromCityStates {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityAmenitiesFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityAmenitiesFromReligion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityEntertainmentFromWonderAdjacentNextToLake {
    Id building = -1;
    bool Initialize(Id building_type = -1);
    bool Apply(Record& city, const wonders::World& world) const;
    bool Remove(Record&) const;
    bool SupportsRemove() const;

};

struct AdjustCityGrowth {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityHappinessYield {
    Happiness happiness = Happiness::None;
    Id yield = -1, amount = 0;
    bool Initialize(Happiness level = Happiness::None, Id yield_type = -1, Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityHousingFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityHousingFromGreatWorks {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustDistrictAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

};

struct AdjustDistrictExtraEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

};

struct AdjustDistrictExtraRegionalEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

};

struct AdjustDistrictExtraRegionalRange {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

};

struct AdjustDistrictHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

};

struct AdjustImprovementHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustNoFreshWaterHousing {
    bool no_housing = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustPolicyAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustPolicyHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

[[nodiscard]] Record* EditCity(const builder::World&, Id owner, std::uint32_t id);
[[nodiscard]] Record* EditCity(const builder::World&, NotificationTarget city);

struct AdjustPopulationFromPlot {
    Id amount = 0;
    std::shared_ptr<modifiers::ModifierObject> owner{};
    bool Initialize(Id amount_q8 = 0, std::shared_ptr<modifiers::ModifierObject> object = {});
    // A missing location represents a missing plot interface.
    bool Apply(const builder::World& world, std::optional<PlotCoord> location,
               const std::function<const PopulationEffects*(Record&)>& effects = {}) const;
    bool Remove() const;
    bool SupportsRemove() const;

};

struct AdjustWaterHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityHousingPerDistrict {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCitySettlerConsumePop {
    bool enabled = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustExtraStartingPopulationOffHomeContinent {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

};

struct AdjustImprovementAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustTraitAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

};

[[nodiscard]] Id NameToFreePowerSourceType(std::uint32_t hash);

// An unbound city models a failed city query. The plot interface is optional.
struct PowerTarget {
    Record* city = nullptr;
    std::optional<PlotCoord> location{};
};

struct AdjustCityFreePower {
    Id amount = 0, source = -1;
    bool Initialize(Id amount_q8 = 0, const std::string& source_type = {});
    bool Apply(const PowerTarget& target, const PowerRules& rules) const;
    bool Remove(const PowerTarget& target, const PowerRules& rules) const;

};

struct AdjustCityPopulationCreateUnit {
    Id amount = 0, unit = -1;
    bool Initialize(Id amount_q8 = 0, Id unit_type = -1);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

struct AdjustCityRequiredPower {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;

};

struct AdjustModifiedFreePowerInCity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;
    bool SupportsRemove() const;

};

struct AdjustNaturalWonderAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

};

struct AdjustPopulationAfterConquest {
    Id percent = 0;
    bool Initialize(Id percent_q8 = 0);
    bool Apply(city_transfer::CityRules& rules) const;
    bool Remove(city_transfer::CityRules& rules) const;

};

struct AdjustReligionAmenitiesForMinimumFollowers {
    Id amenities = 0, followers = 0;
    bool Initialize(Id amenities_q8 = 0, Id followers_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

};

} // namespace c6::growth_effects
