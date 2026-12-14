#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Turn.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

#include <memory>
#include <string>

namespace Simulation::CityTransfer { struct CityRules; }
namespace Simulation::FoundCity { struct Player; }
namespace GameEffects::Objects { struct ModifierObject; }
namespace Simulation::Wonders { struct World; }

namespace Simulation::GrowthEffects {

using Id = std::int32_t;

// Numeric values come from the argument processor in signed Q8. Definition
// arguments are resolved indices, with -1 for an absent definition.

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430f90
struct AdjustAddAmenityPerAdjacentLuxury {
    bool add = false;
    bool Initialize(bool add_amenity = false);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246c5b0
    static void Construct();
};

// Linux XP2 RVA 0x2431030
struct AdjustBuildingHousing {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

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
    bool Apply(Simulation::FoundCity::Player& player) const;
    bool Remove(Simulation::FoundCity::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246fc40
    static void Construct();
};

// Linux XP2 RVA 0x2431190
struct AdjustCityAmenitiesFromCityStates {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2470c80
    static void Construct();
};

// Linux XP2 RVA 0x24311b0
struct AdjustCityAmenitiesFromGreatPeople {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24711e0
    static void Construct();
};

// Linux XP2 RVA 0x24311d0
struct AdjustCityAmenitiesFromReligion {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2471740
    static void Construct();
};

// Linux XP2 RVA 0x2431260
struct AdjustCityEntertainmentFromWonderAdjacentNextToLake {
    Simulation::GrowthEffects::Id building = -1;
    bool Initialize(Simulation::GrowthEffects::Id building_type = -1);
    bool Apply(GameCore::City::Instance& city, const Simulation::Wonders::World& world) const;
    bool Remove(GameCore::City::Instance&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2472790
    static void Construct();
};

// Linux XP2 RVA 0x24312c0
struct AdjustCityGrowth {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24737b0
    static void Construct();
};

// Linux XP2 RVA 0x2431300
struct AdjustCityHappinessYield {
    Simulation::Happiness happiness = Simulation::Happiness::None;
    Simulation::GrowthEffects::Id yield = -1, amount = 0;
    bool Initialize(Simulation::Happiness level = Simulation::Happiness::None, Simulation::GrowthEffects::Id yield_type = -1, Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24742a0
    static void Construct();
};

// Linux XP2 RVA 0x2431320
struct AdjustCityHousingFromGreatPeople {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2474800
    static void Construct();
};

// Linux XP2 RVA 0x2431340
struct AdjustCityHousingFromGreatWorks {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2474d60
    static void Construct();
};

// Linux XP2 RVA 0x2431880
struct AdjustDistrictAmenity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const;
    bool Remove(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24813b0
    static void Construct();
};

// Linux XP2 RVA 0x24318c0
struct AdjustDistrictExtraEntertainment {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork& district) const;
    bool Remove(Simulation::DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2481e70
    static void Construct();
};

// Linux XP2 RVA 0x24318e0
struct AdjustDistrictExtraRegionalEntertainment {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork& district) const;
    bool Remove(Simulation::DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24823d0
    static void Construct();
};

// Linux XP2 RVA 0x2431900
struct AdjustDistrictExtraRegionalRange {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork& district) const;
    bool Remove(Simulation::DistrictWork& district) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2482930
    static void Construct();
};

// Linux XP2 RVA 0x2431940
struct AdjustDistrictHousing {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const;
    bool Remove(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24833f0
    static void Construct();
};

// Linux XP2 RVA 0x2431ec0
struct AdjustImprovementHousing {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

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
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2491be0
    static void Construct();
};

// Linux XP2 RVA 0x24327f0
struct AdjustPolicyAmenity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a7960
    static void Construct();
};

// Linux XP2 RVA 0x2432810
struct AdjustPolicyHousing {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a7ec0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

[[nodiscard]] GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder&, Id owner, std::uint32_t id);
[[nodiscard]] GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder&, GameCore::Player::ComponentID city);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432830 0x2432860
struct AdjustPopulationFromPlot {
    Simulation::GrowthEffects::Id amount = 0;
    std::shared_ptr<GameEffects::Objects::ModifierObject> owner{};
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0, std::shared_ptr<GameEffects::Objects::ModifierObject> object = {});
    // A missing location represents a missing plot interface.
    bool Apply(const GameCore::Map::Improvement::Builder& world, std::optional<Simulation::PlotCoord> location,
               const std::function<const Simulation::PopulationEffects*(GameCore::City::Instance&)>& effects = {}) const;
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
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cd100
    static void Construct();
};

// Linux XP2 RVA 0x2435ad0
struct AdjustCityHousingPerDistrict {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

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
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257e310
    static void Construct();
};

// Linux XP2 RVA 0x2435e70
struct AdjustExtraStartingPopulationOffHomeContinent {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(Simulation::FoundCity::Player& player) const;
    bool Remove(Simulation::FoundCity::Player& player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2582f70
    static void Construct();
};

// Linux XP2 RVA 0x2435eb0
struct AdjustImprovementAmenity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2583a70
    static void Construct();
};

// Linux XP2 RVA 0x2436490
struct AdjustTraitAmenity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2593840
    static void Construct();
};

// Linux XP2 RVA 0x2437590
struct AdjustCityEntertainment {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e8f60
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

[[nodiscard]] Id NameToFreePowerSourceType(std::uint32_t hash);

// An unbound city models a failed city query. The plot interface is optional.
struct PowerTarget {
    GameCore::City::Instance* city = nullptr;
    std::optional<PlotCoord> location{};
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437630
struct AdjustCityFreePower {
    Simulation::GrowthEffects::Id amount = 0, source = -1;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0, const std::string& source_type = {});
    bool Apply(const Simulation::GrowthEffects::PowerTarget& target, const Simulation::PowerRules& rules) const;
    bool Remove(const Simulation::GrowthEffects::PowerTarget& target, const Simulation::PowerRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eaa40
    static void Construct();
};

// Linux XP2 RVA 0x24376d0
struct AdjustCityPopulationCreateUnit {
    Simulation::GrowthEffects::Id amount = 0, unit = -1;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0, Simulation::GrowthEffects::Id unit_type = -1);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ec520
    static void Construct();
};

// Linux XP2 RVA 0x2437730
struct AdjustCityRequiredPower {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const;
    bool Remove(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ed500
    static void Construct();
};

// Linux XP2 RVA 0x2437b60
struct AdjustModifiedFreePowerInCity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const;
    bool Remove(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f83f0
    static void Construct();
};

// Linux XP2 RVA 0x2437ba0
struct AdjustNaturalWonderAmenity {
    Simulation::GrowthEffects::Id amount = 0;
    bool Initialize(Simulation::GrowthEffects::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f8eb0
    static void Construct();
};

// Linux XP2 RVA 0x24381c0
struct AdjustPopulationAfterConquest {
    Simulation::GrowthEffects::Id percent = 0;
    bool Initialize(Simulation::GrowthEffects::Id percent_q8 = 0);
    bool Apply(Simulation::CityTransfer::CityRules& rules) const;
    bool Remove(Simulation::CityTransfer::CityRules& rules) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2609200
    static void Construct();
};

// Linux XP2 RVA 0x2438240
struct AdjustReligionAmenitiesForMinimumFollowers {
    Simulation::GrowthEffects::Id amenities = 0, followers = 0;
    bool Initialize(Simulation::GrowthEffects::Id amenities_q8 = 0, Simulation::GrowthEffects::Id followers_q8 = 0);
    bool Apply(GameCore::City::Instance& city) const;
    bool Remove(GameCore::City::Instance& city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260a780
    static void Construct();
};

} // namespace GameEffects::Effects
