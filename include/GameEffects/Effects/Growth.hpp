#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Turn.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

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

// Linux XP2 RVA 0x2430f90
struct AdjustAddAmenityPerAdjacentLuxury {
    bool add = false;
    bool Initialize(bool add_amenity = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246c5b0
    static void Construct();
};

// Linux XP2 RVA 0x2431030
struct AdjustBuildingHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246e090
    static void Construct();
};

// Linux XP2 RVA 0x2431100
struct AdjustCitiesFreshWaterBonus {
    bool bonus = false;
    bool Initialize(bool has_bonus = false);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246fc40
    static void Construct();
};

// Linux XP2 RVA 0x2431190
struct AdjustCityAmenitiesFromCityStates {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2470c80
    static void Construct();
};

// Linux XP2 RVA 0x24311b0
struct AdjustCityAmenitiesFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24711e0
    static void Construct();
};

// Linux XP2 RVA 0x24311d0
struct AdjustCityAmenitiesFromReligion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2471740
    static void Construct();
};

// Linux XP2 RVA 0x2431260
struct AdjustCityEntertainmentFromWonderAdjacentNextToLake {
    Id building = -1;
    bool Initialize(Id building_type = -1);
    bool Apply(Record& city, const wonders::World& world) const;
    bool Remove(Record&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2472790
    static void Construct();
};

// Linux XP2 RVA 0x24312c0
struct AdjustCityGrowth {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24737b0
    static void Construct();
};

// Linux XP2 RVA 0x2431300
struct AdjustCityHappinessYield {
    Happiness happiness = Happiness::None;
    Id yield = -1, amount = 0;
    bool Initialize(Happiness level = Happiness::None, Id yield_type = -1, Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24742a0
    static void Construct();
};

// Linux XP2 RVA 0x2431320
struct AdjustCityHousingFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2474800
    static void Construct();
};

// Linux XP2 RVA 0x2431340
struct AdjustCityHousingFromGreatWorks {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2474d60
    static void Construct();
};

// Linux XP2 RVA 0x2431880
struct AdjustDistrictAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24813b0
    static void Construct();
};

// Linux XP2 RVA 0x24318c0
struct AdjustDistrictExtraEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2481e70
    static void Construct();
};

// Linux XP2 RVA 0x24318e0
struct AdjustDistrictExtraRegionalEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24823d0
    static void Construct();
};

// Linux XP2 RVA 0x2431900
struct AdjustDistrictExtraRegionalRange {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2482930
    static void Construct();
};

// Linux XP2 RVA 0x2431940
struct AdjustDistrictHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24833f0
    static void Construct();
};

// Linux XP2 RVA 0x2431ec0
struct AdjustImprovementHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2490620
    static void Construct();
};

// Linux XP2 RVA 0x2431f40
struct AdjustNoFreshWaterHousing {
    bool no_housing = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2491be0
    static void Construct();
};

// Linux XP2 RVA 0x24327f0
struct AdjustPolicyAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a7960
    static void Construct();
};

// Linux XP2 RVA 0x2432810
struct AdjustPolicyHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a7ec0
    static void Construct();
};

[[nodiscard]] Record* EditCity(const builder::World&, Id owner, std::uint32_t id);
[[nodiscard]] Record* EditCity(const builder::World&, NotificationTarget city);

// Linux XP2 RVA 0x2432830 0x2432860
struct AdjustPopulationFromPlot {
    Id amount = 0;
    std::shared_ptr<modifiers::ModifierObject> owner{};
    bool Initialize(Id amount_q8 = 0, std::shared_ptr<modifiers::ModifierObject> object = {});
    // A missing location represents a missing plot interface.
    bool Apply(const builder::World& world, std::optional<PlotCoord> location,
               const std::function<const PopulationEffects*(Record&)>& effects = {}) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a8420
    static void Construct();
};

// Linux XP2 RVA 0x24338a0
struct AdjustWaterHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cd100
    static void Construct();
};

// Linux XP2 RVA 0x2435ad0
struct AdjustCityHousingPerDistrict {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257a250
    static void Construct();
};

// Linux XP2 RVA 0x2435c50
struct AdjustCitySettlerConsumePop {
    bool enabled = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257e310
    static void Construct();
};

// Linux XP2 RVA 0x2435e70
struct AdjustExtraStartingPopulationOffHomeContinent {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2582f70
    static void Construct();
};

// Linux XP2 RVA 0x2435eb0
struct AdjustImprovementAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2583a70
    static void Construct();
};

// Linux XP2 RVA 0x2436490
struct AdjustTraitAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2593840
    static void Construct();
};

// Linux XP2 RVA 0x2437590
struct AdjustCityEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e8f60
    static void Construct();
};

[[nodiscard]] Id NameToFreePowerSourceType(std::uint32_t hash);

// An unbound city models a failed city query. The plot interface is optional.
struct PowerTarget {
    Record* city = nullptr;
    std::optional<PlotCoord> location{};
};

// Linux XP2 RVA 0x2437630
struct AdjustCityFreePower {
    Id amount = 0, source = -1;
    bool Initialize(Id amount_q8 = 0, const std::string& source_type = {});
    bool Apply(const PowerTarget& target, const PowerRules& rules) const;
    bool Remove(const PowerTarget& target, const PowerRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eaa40
    static void Construct();
};

// Linux XP2 RVA 0x24376d0
struct AdjustCityPopulationCreateUnit {
    Id amount = 0, unit = -1;
    bool Initialize(Id amount_q8 = 0, Id unit_type = -1);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ec520
    static void Construct();
};

// Linux XP2 RVA 0x2437730
struct AdjustCityRequiredPower {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ed500
    static void Construct();
};

// Linux XP2 RVA 0x2437b60
struct AdjustModifiedFreePowerInCity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f83f0
    static void Construct();
};

// Linux XP2 RVA 0x2437ba0
struct AdjustNaturalWonderAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f8eb0
    static void Construct();
};

// Linux XP2 RVA 0x24381c0
struct AdjustPopulationAfterConquest {
    Id percent = 0;
    bool Initialize(Id percent_q8 = 0);
    bool Apply(city_transfer::CityRules& rules) const;
    bool Remove(city_transfer::CityRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2609200
    static void Construct();
};

// Linux XP2 RVA 0x2438240
struct AdjustReligionAmenitiesForMinimumFollowers {
    Id amenities = 0, followers = 0;
    bool Initialize(Id amenities_q8 = 0, Id followers_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260a780
    static void Construct();
};

} // namespace c6::growth_effects
