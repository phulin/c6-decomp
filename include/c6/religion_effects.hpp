#pragma once

#include "c6/religious_units.hpp"
#include "c6/requirements.hpp"

namespace c6::requirements { struct EmergencyQueries; }
namespace c6::unit_lifetime { struct Manager; }

namespace c6::religion_effects {

using religion::CityReligion;
using religion::GameReligion;
using religion::PlayerReligion;
using religion::Id;
using religion::Q8;
using religious_units::UnitReligion;
namespace ops = skip_turn;

struct AdjustUnitFaithOnDistrictPlunder {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder
public:
    // XP2 declaration 0x2436540
    virtual ~AdjustUnitFaithOnDistrictPlunder();  // virtual slot 0
    // XP2 declaration 0x2594de0
    AdjustUnitFaithOnDistrictPlunder();
    // XP2 declaration 0x23a9430
    static const char * GetTypeName();
    // XP2 declaration 0x23a9440
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitFaithOnImprovementPlunder {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder
public:
    // XP2 declaration 0x2436560
    virtual ~AdjustUnitFaithOnImprovementPlunder();  // virtual slot 0
    // XP2 declaration 0x2595340
    AdjustUnitFaithOnImprovementPlunder();
    // XP2 declaration 0x23a9510
    static const char * GetTypeName();
    // XP2 declaration 0x23a9520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEvictPercent {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEvictPercent
public:
    // XP2 declaration 0x2432ec0
    // XP2 declaration 0x2432ef0
    virtual ~AdjustUnitEvictPercent();  // virtual slot 0
    // XP2 declaration 0x24b7790
    AdjustUnitEvictPercent();
    // XP2 declaration 0x23572f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitForeignSpread {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForeignSpread
public:
    // XP2 declaration 0x2432fd0
    // XP2 declaration 0x2433000
    virtual ~AdjustUnitForeignSpread();  // virtual slot 0
    // XP2 declaration 0x24b9d30
    AdjustUnitForeignSpread();
    // XP2 declaration 0x2357910
    static const char * GetTypeName();
    // XP2 declaration 0x2357920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitNoForeignSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoForeignSpread
public:
    // XP2 declaration 0x24333e0
    // XP2 declaration 0x2433410
    virtual ~AdjustUnitNoForeignSpread();  // virtual slot 0
    // XP2 declaration 0x24c33c0
    AdjustUnitNoForeignSpread();
    // XP2 declaration 0x2359c30
    static const char * GetTypeName();
    // XP2 declaration 0x2359c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitLandVictorySpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitLandVictorySpread
public:
    // XP2 declaration 0x2433290
    virtual ~AdjustUnitLandVictorySpread();  // virtual slot 0
    // XP2 declaration 0x24c0360
    AdjustUnitLandVictorySpread();
    // XP2 declaration 0x2359460
    static const char * GetTypeName();
    // XP2 declaration 0x2359470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitInitiationYield {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYield
public:
    // XP2 declaration 0x2433240
    // XP2 declaration 0x2433270
    virtual ~AdjustUnitInitiationYield();  // virtual slot 0
    // XP2 declaration 0x24bfe00
    AdjustUnitInitiationYield();
    // XP2 declaration 0x2359310
    static const char * GetTypeName();
    // XP2 declaration 0x2359320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitInitiationYieldPopulation {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitInitiationYieldPopulation
public:
    // XP2 declaration 0x24385f0
    virtual ~AdjustUnitInitiationYieldPopulation();  // virtual slot 0
    // XP2 declaration 0x2613e00
    AdjustUnitInitiationYieldPopulation();
    // XP2 declaration 0x23d80f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBuildingSpreadCharges {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject, ops::Effects& reports) const;
    bool Remove(UnitReligion& subject, ops::Effects& reports) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingSpreadCharges
public:
    // XP2 declaration 0x24310c0
    virtual ~AdjustBuildingSpreadCharges();  // virtual slot 0
    // XP2 declaration 0x246f180
    AdjustBuildingSpreadCharges();
    // XP2 declaration 0x23455b0
    static const char * GetTypeName();
    // XP2 declaration 0x23455c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Bind the player's existing unit manager to its per-player charge counter.
struct PlayerUnits {
    Id extra_spread_charges = 0;
    void ChangeExtraSpreadCharges(Id delta);
};

struct AdjustUnitSpreadCharges {
    using Resolve = std::function<PlayerUnits*(const requirements::Object&)>;
    requirements::Object owner{};
    Id amount = 0;
    bool Initialize(requirements::Object context, Q8 amount_q8 = 0);
    void AttachModifier(Id modifier, const Resolve&) const;
    void DetachModifier(Id modifier, const Resolve&) const;
    bool Apply(UnitReligion&, ops::Effects&) const;
    bool Remove(initialization::StartingUnit&, ops::Effects&, unit_lifetime::Manager&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSpreadCharges
public:
    // XP2 declaration 0x24336e0
    // XP2 declaration 0x2433710
    virtual ~AdjustUnitSpreadCharges();  // virtual slot 0
    // XP2 declaration 0x24c95b0
    AdjustUnitSpreadCharges();
    // XP2 declaration 0x235b560
    static const char * GetTypeName();
    // XP2 declaration 0x235b570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligionExtraPromotions {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionExtraPromotions
public:
    // XP2 declaration 0x2431460
    virtual ~AdjustCityReligionExtraPromotions();  // virtual slot 0
    // XP2 declaration 0x2477f30
    AdjustCityReligionExtraPromotions();
    // XP2 declaration 0x2347980
    static const char * GetTypeName();
    // XP2 declaration 0x2347990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligionPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionPressure
public:
    // XP2 declaration 0x2435bd0
    virtual ~AdjustCityReligionPressure();  // virtual slot 0
    // XP2 declaration 0x257cd90
    AdjustCityReligionPressure();
    // XP2 declaration 0x23a3700
    static const char * GetTypeName();
    // XP2 declaration 0x23a3710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligionIgnorePressure {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnorePressure
public:
    // XP2 declaration 0x2435bb0
    virtual ~AdjustCityReligionIgnorePressure();  // virtual slot 0
    // XP2 declaration 0x257c830
    AdjustCityReligionIgnorePressure();
    // XP2 declaration 0x23a3630
    static const char * GetTypeName();
    // XP2 declaration 0x23a3640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFaithPeacefulReligionFounders {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFaithPeacefulReligionFounders
public:
    // XP2 declaration 0x2431bf0
    virtual ~AdjustFaithPeacefulReligionFounders();  // virtual slot 0
    // XP2 declaration 0x2488f80
    AdjustFaithPeacefulReligionFounders();
    // XP2 declaration 0x234bf70
    static const char * GetTypeName();
    // XP2 declaration 0x234bf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGainsAllFollowerBeliefs {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsAllFollowerBeliefs
public:
    // XP2 declaration 0x2431d40
    virtual ~AdjustGainsAllFollowerBeliefs();  // virtual slot 0
    // XP2 declaration 0x248c540
    AdjustGainsAllFollowerBeliefs();
    // XP2 declaration 0x234c9b0
    static const char * GetTypeName();
    // XP2 declaration 0x234c9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGainsFounderBeliefMajorityReligion {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion
public:
    // XP2 declaration 0x2431d60
    virtual ~AdjustGainsFounderBeliefMajorityReligion();  // virtual slot 0
    // XP2 declaration 0x248caa0
    AdjustGainsFounderBeliefMajorityReligion();
    // XP2 declaration 0x234caa0
    static const char * GetTypeName();
    // XP2 declaration 0x234cab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdoptAllyFoundedReligions {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdoptAllyFoundedReligions
public:
    // XP2 declaration 0x2433940
    virtual ~AdoptAllyFoundedReligions();  // virtual slot 0
    // XP2 declaration 0x24cebe0
    AdoptAllyFoundedReligions();
    // XP2 declaration 0x235ced0
    static const char * GetTypeName();
    // XP2 declaration 0x235cee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligiousSpreadDistance {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadDistance
public:
    // XP2 declaration 0x2432900
    virtual ~AdjustReligiousSpreadDistance();  // virtual slot 0
    // XP2 declaration 0x24a9f00
    AdjustReligiousSpreadDistance();
    // XP2 declaration 0x2353ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligiousSpreadStrength {
    Id amount = 0, technology = -1, extra = 0;
    bool Initialize(Q8 amount_q8 = 0, Id tech_index = -1, Q8 extra_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousSpreadStrength
public:
    // XP2 declaration 0x2432920
    virtual ~AdjustReligiousSpreadStrength();  // virtual slot 0
    // XP2 declaration 0x24aa460
    AdjustReligiousSpreadStrength();
    // XP2 declaration 0x2353be0
    static const char * GetTypeName();
    // XP2 declaration 0x2353bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligionAwardsEnvoy {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoy
public:
    // XP2 declaration 0x2432880
    virtual ~AdjustReligionAwardsEnvoy();  // virtual slot 0
    // XP2 declaration 0x24a8980
    AdjustReligionAwardsEnvoy();
    // XP2 declaration 0x23536a0
    static const char * GetTypeName();
    // XP2 declaration 0x23536b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligionAwardsEnvoyReligiousPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure
public:
    // XP2 declaration 0x24363f0
    virtual ~AdjustReligionAwardsEnvoyReligiousPressure();  // virtual slot 0
    // XP2 declaration 0x2591cb0
    AdjustReligionAwardsEnvoyReligiousPressure();
    // XP2 declaration 0x23a8610
    static const char * GetTypeName();
    // XP2 declaration 0x23a8620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantReligiousPressureVersusEmergencyMembers {
    requirements::Object owner{};
    Id amount = 0, range = 0;
    bool Initialize(requirements::Object context, Q8 amount_q8 = 0, Q8 range_q8 = 0);
    bool Apply(const CityReligion& subject, const GameReligion&, const requirements::EmergencyQueries&) const;
    bool Remove(const CityReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers
public:
    // XP2 declaration 0x2436d70
    // XP2 declaration 0x2436da0
    virtual ~GrantReligiousPressureVersusEmergencyMembers();  // virtual slot 0
    // XP2 declaration 0x25a1a10
    GrantReligiousPressureVersusEmergencyMembers();
    // XP2 declaration 0x23ae5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligionEnableAutoSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionEnableAutoSpread
public:
    // XP2 declaration 0x24328c0
    virtual ~AdjustReligionEnableAutoSpread();  // virtual slot 0
    // XP2 declaration 0x24a9440
    AdjustReligionEnableAutoSpread();
    // XP2 declaration 0x2353880
    static const char * GetTypeName();
    // XP2 declaration 0x2353890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

[[nodiscard]] religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name);

struct AddPlayerBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddPlayerBeliefYield
public:
    // XP2 declaration 0x2430eb0
    virtual ~AddPlayerBeliefYield();  // virtual slot 0
    // XP2 declaration 0x246a000
    AddPlayerBeliefYield();
    // XP2 declaration 0x2343e50
    static const char * GetTypeName();
    // XP2 declaration 0x2343e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddReligiousBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBeliefYield
public:
    // XP2 declaration 0x2430ef0
    virtual ~AddReligiousBeliefYield();  // virtual slot 0
    // XP2 declaration 0x246aab0
    AddReligiousBeliefYield();
    // XP2 declaration 0x2344160
    static const char * GetTypeName();
    // XP2 declaration 0x2344170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddReligiousBuilding {
    Id building = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuilding
public:
    // XP2 declaration 0x2430f10
    virtual ~AddReligiousBuilding();  // virtual slot 0
    // XP2 declaration 0x246b010
    AddReligiousBuilding();
    // XP2 declaration 0x2344390
    static const char * GetTypeName();
    // XP2 declaration 0x23443a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddReligiousUnit {
    Id unit = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousUnit
public:
    // XP2 declaration 0x2430f50
    virtual ~AddReligiousUnit();  // virtual slot 0
    // XP2 declaration 0x246baf0
    AddReligiousUnit();
    // XP2 declaration 0x23445f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AddReligiousBuildingMultiplier {
    Id yield = -1, percent = 0;
    bool founder_only = false;
    bool Initialize(Q8 multiplier_q8 = 0, Id index = -1, bool founder = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddReligiousBuildingMultiplier
public:
    // XP2 declaration 0x2430f30
    virtual ~AddReligiousBuildingMultiplier();  // virtual slot 0
    // XP2 declaration 0x246b590
    AddReligiousBuildingMultiplier();
    // XP2 declaration 0x2344490
    static const char * GetTypeName();
    // XP2 declaration 0x23444a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerFaithFromDispersal {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFaithFromDispersal
public:
    // XP2 declaration 0x2432060
    virtual ~AdjustPlayerFaithFromDispersal();  // virtual slot 0
    // XP2 declaration 0x2494c40
    AdjustPlayerFaithFromDispersal();
    // XP2 declaration 0x234e690
    static const char * GetTypeName();
    // XP2 declaration 0x234e6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligionBuildingDiscount {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionBuildingDiscount
public:
    // XP2 declaration 0x24328a0
    virtual ~AdjustReligionBuildingDiscount();  // virtual slot 0
    // XP2 declaration 0x24a8ee0
    AdjustReligionBuildingDiscount();
    // XP2 declaration 0x23537a0
    static const char * GetTypeName();
    // XP2 declaration 0x23537b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerFaithFromHarvest {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromHarvest
public:
    // XP2 declaration 0x2434670
    virtual ~GrantPlayerFaithFromHarvest();  // virtual slot 0
    // XP2 declaration 0x24e9710
    GrantPlayerFaithFromHarvest();
    // XP2 declaration 0x236bb10
    static const char * GetTypeName();
    // XP2 declaration 0x236bb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerFaithFromRemoveFeature {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerFaithFromRemoveFeature
public:
    // XP2 declaration 0x2434690
    virtual ~GrantPlayerFaithFromRemoveFeature();  // virtual slot 0
    // XP2 declaration 0x24e9c70
    GrantPlayerFaithFromRemoveFeature();
    // XP2 declaration 0x236bbf0
    static const char * GetTypeName();
    // XP2 declaration 0x236bc00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlayerReligiousPressureGreatPersonActivated {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated
public:
    // XP2 declaration 0x24346f0
    virtual ~GrantPlayerReligiousPressureGreatPersonActivated();  // virtual slot 0
    // XP2 declaration 0x24eac90
    GrantPlayerReligiousPressureGreatPersonActivated();
    // XP2 declaration 0x236beb0
    static const char * GetTypeName();
    // XP2 declaration 0x236bec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct NaturalWonderRelic {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::NaturalWonderRelic
public:
    // XP2 declaration 0x2434b60
    virtual ~NaturalWonderRelic();  // virtual slot 0
    // XP2 declaration 0x24f5110
    NaturalWonderRelic();
    // XP2 declaration 0x236fca0
    static const char * GetTypeName();
    // XP2 declaration 0x236fcb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct TreatCapitalAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatCapitalAsHolyCity
public:
    // XP2 declaration 0x2434dc0
    virtual ~TreatCapitalAsHolyCity();  // virtual slot 0
    // XP2 declaration 0x24fad50
    TreatCapitalAsHolyCity();
    // XP2 declaration 0x2371970
    static const char * GetTypeName();
    // XP2 declaration 0x2371980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct TreatHolySiteAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::TreatHolySiteAsHolyCity
public:
    // XP2 declaration 0x2436f20
    virtual ~TreatHolySiteAsHolyCity();  // virtual slot 0
    // XP2 declaration 0x25a4080
    TreatHolySiteAsHolyCity();
    // XP2 declaration 0x23af740
    static const char * GetTypeName();
    // XP2 declaration 0x23af750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteReligiousPressure {
    Id amount = 0;
    bool origin = false, destination = false;
    bool Initialize(Q8 amount_q8 = 0, bool from = false, bool to = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure
public:
    // XP2 declaration 0x2438120
    virtual ~AdjustPlayerTradeRouteReligiousPressure();  // virtual slot 0
    // XP2 declaration 0x2607720
    AdjustPlayerTradeRouteReligiousPressure();
    // XP2 declaration 0x23d57a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d57b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// The combat manager already owns both counters used by the matching getters.
using ranged_operations::PlayerWalls;
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls&, Id delta);
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls&, Id delta, Id index);

struct AdjustUnitEnableWallAttackWholeGameSameReligion {
    bool Initialize();
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion
public:
    // XP2 declaration 0x2432e20
    virtual ~AdjustUnitEnableWallAttackWholeGameSameReligion();  // virtual slot 0
    // XP2 declaration 0x24b5cb0
    AdjustUnitEnableWallAttackWholeGameSameReligion();
    // XP2 declaration 0x2356ef0
    static const char * GetTypeName();
    // XP2 declaration 0x2356f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass {
    Id index = -1;
    bool Initialize(Id promotion_class = -1);
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass
public:
    // XP2 declaration 0x2432e40
    virtual ~AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass();  // virtual slot 0
    // XP2 declaration 0x24b6210
    AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass();
    // XP2 declaration 0x2356f70
    static const char * GetTypeName();
    // XP2 declaration 0x2356f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::religion_effects
