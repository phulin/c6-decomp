#pragma once

#include "c6/city_turn.hpp"
#include "c6/village.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury
public:
    // XP2 declaration 0x2430f90
    virtual ~AdjustAddAmenityPerAdjacentLuxury();  // virtual slot 0
    // XP2 declaration 0x246c5b0
    AdjustAddAmenityPerAdjacentLuxury();
    // XP2 declaration 0x2344830
    static const char * GetTypeName();
    // XP2 declaration 0x2344840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBuildingHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingHousing
public:
    // XP2 declaration 0x2431030
    virtual ~AdjustBuildingHousing();  // virtual slot 0
    // XP2 declaration 0x246e090
    AdjustBuildingHousing();
    // XP2 declaration 0x2344ea0
    static const char * GetTypeName();
    // XP2 declaration 0x2344eb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCitiesFreshWaterBonus {
    bool bonus = false;
    bool Initialize(bool has_bonus = false);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesFreshWaterBonus
public:
    // XP2 declaration 0x2431100
    virtual ~AdjustCitiesFreshWaterBonus();  // virtual slot 0
    // XP2 declaration 0x246fc40
    AdjustCitiesFreshWaterBonus();
    // XP2 declaration 0x2345810
    static const char * GetTypeName();
    // XP2 declaration 0x2345820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAmenitiesFromCityStates {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromCityStates
public:
    // XP2 declaration 0x2431190
    virtual ~AdjustCityAmenitiesFromCityStates();  // virtual slot 0
    // XP2 declaration 0x2470c80
    AdjustCityAmenitiesFromCityStates();
    // XP2 declaration 0x2346020
    static const char * GetTypeName();
    // XP2 declaration 0x2346030
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAmenitiesFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople
public:
    // XP2 declaration 0x24311b0
    virtual ~AdjustCityAmenitiesFromGreatPeople();  // virtual slot 0
    // XP2 declaration 0x24711e0
    AdjustCityAmenitiesFromGreatPeople();
    // XP2 declaration 0x2346100
    static const char * GetTypeName();
    // XP2 declaration 0x2346110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAmenitiesFromReligion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromReligion
public:
    // XP2 declaration 0x24311d0
    virtual ~AdjustCityAmenitiesFromReligion();  // virtual slot 0
    // XP2 declaration 0x2471740
    AdjustCityAmenitiesFromReligion();
    // XP2 declaration 0x23461e0
    static const char * GetTypeName();
    // XP2 declaration 0x23461f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityEntertainmentFromWonderAdjacentNextToLake {
    Id building = -1;
    bool Initialize(Id building_type = -1);
    bool Apply(Record& city, const wonders::World& world) const;
    bool Remove(Record&) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake
public:
    // XP2 declaration 0x2431260
    virtual ~AdjustCityEntertainmentFromWonderAdjacentNextToLake();  // virtual slot 0
    // XP2 declaration 0x2472790
    AdjustCityEntertainmentFromWonderAdjacentNextToLake();
    // XP2 declaration 0x2346700
    static const char * GetTypeName();
    // XP2 declaration 0x2346710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityGrowth {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGrowth
public:
    // XP2 declaration 0x24312c0
    virtual ~AdjustCityGrowth();  // virtual slot 0
    // XP2 declaration 0x24737b0
    AdjustCityGrowth();
    // XP2 declaration 0x2346bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHappinessYield {
    Happiness happiness = Happiness::None;
    Id yield = -1, amount = 0;
    bool Initialize(Happiness level = Happiness::None, Id yield_type = -1, Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessYield
public:
    // XP2 declaration 0x2431300
    virtual ~AdjustCityHappinessYield();  // virtual slot 0
    // XP2 declaration 0x24742a0
    AdjustCityHappinessYield();
    // XP2 declaration 0x2346e40
    static const char * GetTypeName();
    // XP2 declaration 0x2346e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHousingFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatPeople
public:
    // XP2 declaration 0x2431320
    virtual ~AdjustCityHousingFromGreatPeople();  // virtual slot 0
    // XP2 declaration 0x2474800
    AdjustCityHousingFromGreatPeople();
    // XP2 declaration 0x2346fb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHousingFromGreatWorks {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatWorks
public:
    // XP2 declaration 0x2431340
    virtual ~AdjustCityHousingFromGreatWorks();  // virtual slot 0
    // XP2 declaration 0x2474d60
    AdjustCityHousingFromGreatWorks();
    // XP2 declaration 0x2347090
    static const char * GetTypeName();
    // XP2 declaration 0x23470a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAmenity
public:
    // XP2 declaration 0x2431880
    virtual ~AdjustDistrictAmenity();  // virtual slot 0
    // XP2 declaration 0x24813b0
    AdjustDistrictAmenity();
    // XP2 declaration 0x234a1a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a1b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictExtraEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraEntertainment
public:
    // XP2 declaration 0x24318c0
    virtual ~AdjustDistrictExtraEntertainment();  // virtual slot 0
    // XP2 declaration 0x2481e70
    AdjustDistrictExtraEntertainment();
    // XP2 declaration 0x234a3c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictExtraRegionalEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment
public:
    // XP2 declaration 0x24318e0
    virtual ~AdjustDistrictExtraRegionalEntertainment();  // virtual slot 0
    // XP2 declaration 0x24823d0
    AdjustDistrictExtraRegionalEntertainment();
    // XP2 declaration 0x234a4a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a4b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictExtraRegionalRange {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalRange
public:
    // XP2 declaration 0x2431900
    virtual ~AdjustDistrictExtraRegionalRange();  // virtual slot 0
    // XP2 declaration 0x2482930
    AdjustDistrictExtraRegionalRange();
    // XP2 declaration 0x234a580
    static const char * GetTypeName();
    // XP2 declaration 0x234a590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictHousing
public:
    // XP2 declaration 0x2431940
    virtual ~AdjustDistrictHousing();  // virtual slot 0
    // XP2 declaration 0x24833f0
    AdjustDistrictHousing();
    // XP2 declaration 0x234a780
    static const char * GetTypeName();
    // XP2 declaration 0x234a790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustImprovementHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementHousing
public:
    // XP2 declaration 0x2431ec0
    virtual ~AdjustImprovementHousing();  // virtual slot 0
    // XP2 declaration 0x2490620
    AdjustImprovementHousing();
    // XP2 declaration 0x234d730
    static const char * GetTypeName();
    // XP2 declaration 0x234d740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustNoFreshWaterHousing {
    bool no_housing = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoFreshWaterHousing
public:
    // XP2 declaration 0x2431f40
    virtual ~AdjustNoFreshWaterHousing();  // virtual slot 0
    // XP2 declaration 0x2491be0
    AdjustNoFreshWaterHousing();
    // XP2 declaration 0x234dd30
    static const char * GetTypeName();
    // XP2 declaration 0x234dd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPolicyAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyAmenity
public:
    // XP2 declaration 0x24327f0
    virtual ~AdjustPolicyAmenity();  // virtual slot 0
    // XP2 declaration 0x24a7960
    AdjustPolicyAmenity();
    // XP2 declaration 0x2353320
    static const char * GetTypeName();
    // XP2 declaration 0x2353330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPolicyHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyHousing
public:
    // XP2 declaration 0x2432810
    virtual ~AdjustPolicyHousing();  // virtual slot 0
    // XP2 declaration 0x24a7ec0
    AdjustPolicyHousing();
    // XP2 declaration 0x2353400
    static const char * GetTypeName();
    // XP2 declaration 0x2353410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationFromPlot
public:
    // XP2 declaration 0x2432830
    // XP2 declaration 0x2432860
    virtual ~AdjustPopulationFromPlot();  // virtual slot 0
    // XP2 declaration 0x24a8420
    AdjustPopulationFromPlot();
    // XP2 declaration 0x23534e0
    static const char * GetTypeName();
    // XP2 declaration 0x23534f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustWaterHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWaterHousing
public:
    // XP2 declaration 0x24338a0
    virtual ~AdjustWaterHousing();  // virtual slot 0
    // XP2 declaration 0x24cd100
    AdjustWaterHousing();
    // XP2 declaration 0x235c620
    static const char * GetTypeName();
    // XP2 declaration 0x235c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHousingPerDistrict {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingPerDistrict
public:
    // XP2 declaration 0x2435ad0
    virtual ~AdjustCityHousingPerDistrict();  // virtual slot 0
    // XP2 declaration 0x257a250
    AdjustCityHousingPerDistrict();
    // XP2 declaration 0x23a2f10
    static const char * GetTypeName();
    // XP2 declaration 0x23a2f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCitySettlerConsumePop {
    bool enabled = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySettlerConsumePop
public:
    // XP2 declaration 0x2435c50
    virtual ~AdjustCitySettlerConsumePop();  // virtual slot 0
    // XP2 declaration 0x257e310
    AdjustCitySettlerConsumePop();
    // XP2 declaration 0x23a3a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a3a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustExtraStartingPopulationOffHomeContinent {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent
public:
    // XP2 declaration 0x2435e70
    virtual ~AdjustExtraStartingPopulationOffHomeContinent();  // virtual slot 0
    // XP2 declaration 0x2582f70
    AdjustExtraStartingPopulationOffHomeContinent();
    // XP2 declaration 0x23a5040
    static const char * GetTypeName();
    // XP2 declaration 0x23a5050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustImprovementAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementAmenity
public:
    // XP2 declaration 0x2435eb0
    virtual ~AdjustImprovementAmenity();  // virtual slot 0
    // XP2 declaration 0x2583a70
    AdjustImprovementAmenity();
    // XP2 declaration 0x23a5420
    static const char * GetTypeName();
    // XP2 declaration 0x23a5430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTraitAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTraitAmenity
public:
    // XP2 declaration 0x2436490
    virtual ~AdjustTraitAmenity();  // virtual slot 0
    // XP2 declaration 0x2593840
    AdjustTraitAmenity();
    // XP2 declaration 0x23a8f30
    static const char * GetTypeName();
    // XP2 declaration 0x23a8f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainment
public:
    // XP2 declaration 0x2437590
    virtual ~AdjustCityEntertainment();  // virtual slot 0
    // XP2 declaration 0x25e8f60
    AdjustCityEntertainment();
    // XP2 declaration 0x23ce600
    static const char * GetTypeName();
    // XP2 declaration 0x23ce610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFreePower
public:
    // XP2 declaration 0x2437630
    virtual ~AdjustCityFreePower();  // virtual slot 0
    // XP2 declaration 0x25eaa40
    AdjustCityFreePower();
    // XP2 declaration 0x23ceab0
    static const char * GetTypeName();
    // XP2 declaration 0x23ceac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityPopulationCreateUnit {
    Id amount = 0, unit = -1;
    bool Initialize(Id amount_q8 = 0, Id unit_type = -1);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulationCreateUnit
public:
    // XP2 declaration 0x24376d0
    virtual ~AdjustCityPopulationCreateUnit();  // virtual slot 0
    // XP2 declaration 0x25ec520
    AdjustCityPopulationCreateUnit();
    // XP2 declaration 0x23cf0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityRequiredPower {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRequiredPower
public:
    // XP2 declaration 0x2437730
    virtual ~AdjustCityRequiredPower();  // virtual slot 0
    // XP2 declaration 0x25ed500
    AdjustCityRequiredPower();
    // XP2 declaration 0x23cf2a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustModifiedFreePowerInCity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustModifiedFreePowerInCity
public:
    // XP2 declaration 0x2437b60
    virtual ~AdjustModifiedFreePowerInCity();  // virtual slot 0
    // XP2 declaration 0x25f83f0
    AdjustModifiedFreePowerInCity();
    // XP2 declaration 0x23d1dc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustNaturalWonderAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNaturalWonderAmenity
public:
    // XP2 declaration 0x2437ba0
    virtual ~AdjustNaturalWonderAmenity();  // virtual slot 0
    // XP2 declaration 0x25f8eb0
    AdjustNaturalWonderAmenity();
    // XP2 declaration 0x23d21a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d21b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPopulationAfterConquest {
    Id percent = 0;
    bool Initialize(Id percent_q8 = 0);
    bool Apply(city_transfer::CityRules& rules) const;
    bool Remove(city_transfer::CityRules& rules) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationAfterConquest
public:
    // XP2 declaration 0x24381c0
    virtual ~AdjustPopulationAfterConquest();  // virtual slot 0
    // XP2 declaration 0x2609200
    AdjustPopulationAfterConquest();
    // XP2 declaration 0x23d60f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligionAmenitiesForMinimumFollowers {
    Id amenities = 0, followers = 0;
    bool Initialize(Id amenities_q8 = 0, Id followers_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers
public:
    // XP2 declaration 0x2438240
    virtual ~AdjustReligionAmenitiesForMinimumFollowers();  // virtual slot 0
    // XP2 declaration 0x260a780
    AdjustReligionAmenitiesForMinimumFollowers();
    // XP2 declaration 0x23d64f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::growth_effects
