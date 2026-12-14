#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2344830
    static const char * GetTypeName();
    // XP2 declaration 0x2344840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f90
    void Destruct();
    // XP2 declaration 0x246c5b0
    static void Construct();
};

struct AdjustBuildingHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2344ea0
    static const char * GetTypeName();
    // XP2 declaration 0x2344eb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431030
    void Destruct();
    // XP2 declaration 0x246e090
    static void Construct();
};

struct AdjustCitiesFreshWaterBonus {
    bool bonus = false;
    bool Initialize(bool has_bonus = false);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

public:
    // XP2 declaration 0x2345810
    static const char * GetTypeName();
    // XP2 declaration 0x2345820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431100
    void Destruct();
    // XP2 declaration 0x246fc40
    static void Construct();
};

struct AdjustCityAmenitiesFromCityStates {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2346020
    static const char * GetTypeName();
    // XP2 declaration 0x2346030
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431190
    void Destruct();
    // XP2 declaration 0x2470c80
    static void Construct();
};

struct AdjustCityAmenitiesFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2346100
    static const char * GetTypeName();
    // XP2 declaration 0x2346110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24311b0
    void Destruct();
    // XP2 declaration 0x24711e0
    static void Construct();
};

struct AdjustCityAmenitiesFromReligion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23461e0
    static const char * GetTypeName();
    // XP2 declaration 0x23461f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24311d0
    void Destruct();
    // XP2 declaration 0x2471740
    static void Construct();
};

struct AdjustCityEntertainmentFromWonderAdjacentNextToLake {
    Id building = -1;
    bool Initialize(Id building_type = -1);
    bool Apply(Record& city, const wonders::World& world) const;
    bool Remove(Record&) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x2346700
    static const char * GetTypeName();
    // XP2 declaration 0x2346710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431260
    void Destruct();
    // XP2 declaration 0x2472790
    static void Construct();
};

struct AdjustCityGrowth {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2346bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312c0
    void Destruct();
    // XP2 declaration 0x24737b0
    static void Construct();
};

struct AdjustCityHappinessYield {
    Happiness happiness = Happiness::None;
    Id yield = -1, amount = 0;
    bool Initialize(Happiness level = Happiness::None, Id yield_type = -1, Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2346e40
    static const char * GetTypeName();
    // XP2 declaration 0x2346e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431300
    void Destruct();
    // XP2 declaration 0x24742a0
    static void Construct();
};

struct AdjustCityHousingFromGreatPeople {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2346fb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431320
    void Destruct();
    // XP2 declaration 0x2474800
    static void Construct();
};

struct AdjustCityHousingFromGreatWorks {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2347090
    static const char * GetTypeName();
    // XP2 declaration 0x23470a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431340
    void Destruct();
    // XP2 declaration 0x2474d60
    static void Construct();
};

struct AdjustDistrictAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

public:
    // XP2 declaration 0x234a1a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a1b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431880
    void Destruct();
    // XP2 declaration 0x24813b0
    static void Construct();
};

struct AdjustDistrictExtraEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    // XP2 declaration 0x234a3c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318c0
    void Destruct();
    // XP2 declaration 0x2481e70
    static void Construct();
};

struct AdjustDistrictExtraRegionalEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    // XP2 declaration 0x234a4a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a4b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318e0
    void Destruct();
    // XP2 declaration 0x24823d0
    static void Construct();
};

struct AdjustDistrictExtraRegionalRange {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district) const;
    bool Remove(DistrictWork& district) const;

public:
    // XP2 declaration 0x234a580
    static const char * GetTypeName();
    // XP2 declaration 0x234a590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431900
    void Destruct();
    // XP2 declaration 0x2482930
    static void Construct();
};

struct AdjustDistrictHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork& district, district_placement::World& world) const;
    bool Remove(DistrictWork& district, district_placement::World& world) const;

public:
    // XP2 declaration 0x234a780
    static const char * GetTypeName();
    // XP2 declaration 0x234a790
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431940
    void Destruct();
    // XP2 declaration 0x24833f0
    static void Construct();
};

struct AdjustImprovementHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x234d730
    static const char * GetTypeName();
    // XP2 declaration 0x234d740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ec0
    void Destruct();
    // XP2 declaration 0x2490620
    static void Construct();
};

struct AdjustNoFreshWaterHousing {
    bool no_housing = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x234dd30
    static const char * GetTypeName();
    // XP2 declaration 0x234dd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f40
    void Destruct();
    // XP2 declaration 0x2491be0
    static void Construct();
};

struct AdjustPolicyAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2353320
    static const char * GetTypeName();
    // XP2 declaration 0x2353330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24327f0
    void Destruct();
    // XP2 declaration 0x24a7960
    static void Construct();
};

struct AdjustPolicyHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x2353400
    static const char * GetTypeName();
    // XP2 declaration 0x2353410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432810
    void Destruct();
    // XP2 declaration 0x24a7ec0
    static void Construct();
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

public:
    // XP2 declaration 0x23534e0
    static const char * GetTypeName();
    // XP2 declaration 0x23534f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432830
    // XP2 declaration 0x2432860
    void Destruct();
    // XP2 declaration 0x24a8420
    static void Construct();
};

struct AdjustWaterHousing {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x235c620
    static const char * GetTypeName();
    // XP2 declaration 0x235c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338a0
    void Destruct();
    // XP2 declaration 0x24cd100
    static void Construct();
};

struct AdjustCityHousingPerDistrict {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23a2f10
    static const char * GetTypeName();
    // XP2 declaration 0x23a2f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ad0
    void Destruct();
    // XP2 declaration 0x257a250
    static void Construct();
};

struct AdjustCitySettlerConsumePop {
    bool enabled = false;
    bool Initialize(bool value = false);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23a3a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a3a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c50
    void Destruct();
    // XP2 declaration 0x257e310
    static void Construct();
};

struct AdjustExtraStartingPopulationOffHomeContinent {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(found_city::Player& player) const;
    bool Remove(found_city::Player& player) const;

public:
    // XP2 declaration 0x23a5040
    static const char * GetTypeName();
    // XP2 declaration 0x23a5050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e70
    void Destruct();
    // XP2 declaration 0x2582f70
    static void Construct();
};

struct AdjustImprovementAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23a5420
    static const char * GetTypeName();
    // XP2 declaration 0x23a5430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435eb0
    void Destruct();
    // XP2 declaration 0x2583a70
    static void Construct();
};

struct AdjustTraitAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23a8f30
    static const char * GetTypeName();
    // XP2 declaration 0x23a8f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436490
    void Destruct();
    // XP2 declaration 0x2593840
    static void Construct();
};

struct AdjustCityEntertainment {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x23ce600
    static const char * GetTypeName();
    // XP2 declaration 0x23ce610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437590
    void Destruct();
    // XP2 declaration 0x25e8f60
    static void Construct();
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

public:
    // XP2 declaration 0x23ceab0
    static const char * GetTypeName();
    // XP2 declaration 0x23ceac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437630
    void Destruct();
    // XP2 declaration 0x25eaa40
    static void Construct();
};

struct AdjustCityPopulationCreateUnit {
    Id amount = 0, unit = -1;
    bool Initialize(Id amount_q8 = 0, Id unit_type = -1);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23cf0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376d0
    void Destruct();
    // XP2 declaration 0x25ec520
    static void Construct();
};

struct AdjustCityRequiredPower {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;

public:
    // XP2 declaration 0x23cf2a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437730
    void Destruct();
    // XP2 declaration 0x25ed500
    static void Construct();
};

struct AdjustModifiedFreePowerInCity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city, const PowerRules& rules) const;
    bool Remove(Record& city, const PowerRules& rules) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d1dc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b60
    void Destruct();
    // XP2 declaration 0x25f83f0
    static void Construct();
};

struct AdjustNaturalWonderAmenity {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d21a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d21b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ba0
    void Destruct();
    // XP2 declaration 0x25f8eb0
    static void Construct();
};

struct AdjustPopulationAfterConquest {
    Id percent = 0;
    bool Initialize(Id percent_q8 = 0);
    bool Apply(city_transfer::CityRules& rules) const;
    bool Remove(city_transfer::CityRules& rules) const;

public:
    // XP2 declaration 0x23d60f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24381c0
    void Destruct();
    // XP2 declaration 0x2609200
    static void Construct();
};

struct AdjustReligionAmenitiesForMinimumFollowers {
    Id amenities = 0, followers = 0;
    bool Initialize(Id amenities_q8 = 0, Id followers_q8 = 0);
    bool Apply(Record& city) const;
    bool Remove(Record& city) const;

public:
    // XP2 declaration 0x23d64f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438240
    void Destruct();
    // XP2 declaration 0x260a780
    static void Construct();
};

} // namespace c6::growth_effects
