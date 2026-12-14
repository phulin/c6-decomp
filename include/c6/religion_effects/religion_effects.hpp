#pragma once

#include "xp2/types.hpp"

#include "c6/religious_units/religious_units.hpp"
#include "c6/requirements/requirements.hpp"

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

public:
    // XP2 declaration 0x23a9430
    static const char * GetTypeName();
    // XP2 declaration 0x23a9440
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436540
    void Destruct();
    // XP2 declaration 0x2594de0
    static void Construct();
};

struct AdjustUnitFaithOnImprovementPlunder {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x23a9510
    static const char * GetTypeName();
    // XP2 declaration 0x23a9520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436560
    void Destruct();
    // XP2 declaration 0x2595340
    static void Construct();
};

struct AdjustUnitEvictPercent {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x23572f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ec0
    // XP2 declaration 0x2432ef0
    void Destruct();
    // XP2 declaration 0x24b7790
    static void Construct();
};

struct AdjustUnitForeignSpread {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x2357910
    static const char * GetTypeName();
    // XP2 declaration 0x2357920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432fd0
    // XP2 declaration 0x2433000
    void Destruct();
    // XP2 declaration 0x24b9d30
    static void Construct();
};

struct AdjustUnitNoForeignSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x2359c30
    static const char * GetTypeName();
    // XP2 declaration 0x2359c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24333e0
    // XP2 declaration 0x2433410
    void Destruct();
    // XP2 declaration 0x24c33c0
    static void Construct();
};

struct AdjustUnitLandVictorySpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x2359460
    static const char * GetTypeName();
    // XP2 declaration 0x2359470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433290
    void Destruct();
    // XP2 declaration 0x24c0360
    static void Construct();
};

struct AdjustUnitInitiationYield {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x2359310
    static const char * GetTypeName();
    // XP2 declaration 0x2359320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433240
    // XP2 declaration 0x2433270
    void Destruct();
    // XP2 declaration 0x24bfe00
    static void Construct();
};

struct AdjustUnitInitiationYieldPopulation {
    Id yield = -1, amount = 0;
    bool Initialize(Q8 amount_q8 = 0, Id yield_index = -1);
    bool Apply(UnitReligion& subject) const;
    bool Remove(UnitReligion& subject) const;

public:
    // XP2 declaration 0x23d80f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24385f0
    void Destruct();
    // XP2 declaration 0x2613e00
    static void Construct();
};

struct AdjustBuildingSpreadCharges {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(UnitReligion& subject, ops::Effects& reports) const;
    bool Remove(UnitReligion& subject, ops::Effects& reports) const;

public:
    // XP2 declaration 0x23455b0
    static const char * GetTypeName();
    // XP2 declaration 0x23455c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310c0
    void Destruct();
    // XP2 declaration 0x246f180
    static void Construct();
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

public:
    // XP2 declaration 0x235b560
    static const char * GetTypeName();
    // XP2 declaration 0x235b570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24336e0
    // XP2 declaration 0x2433710
    void Destruct();
    // XP2 declaration 0x24c95b0
    static void Construct();
};

struct AdjustCityReligionExtraPromotions {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

public:
    // XP2 declaration 0x2347980
    static const char * GetTypeName();
    // XP2 declaration 0x2347990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431460
    void Destruct();
    // XP2 declaration 0x2477f30
    static void Construct();
};

struct AdjustCityReligionPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

public:
    // XP2 declaration 0x23a3700
    static const char * GetTypeName();
    // XP2 declaration 0x23a3710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435bd0
    void Destruct();
    // XP2 declaration 0x257cd90
    static void Construct();
};

struct AdjustCityReligionIgnorePressure {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(CityReligion& subject) const;
    bool Remove(CityReligion& subject) const;

public:
    // XP2 declaration 0x23a3630
    static const char * GetTypeName();
    // XP2 declaration 0x23a3640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435bb0
    void Destruct();
    // XP2 declaration 0x257c830
    static void Construct();
};

struct AdjustFaithPeacefulReligionFounders {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x234bf70
    static const char * GetTypeName();
    // XP2 declaration 0x234bf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431bf0
    void Destruct();
    // XP2 declaration 0x2488f80
    static void Construct();
};

struct AdjustGainsAllFollowerBeliefs {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x234c9b0
    static const char * GetTypeName();
    // XP2 declaration 0x234c9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d40
    void Destruct();
    // XP2 declaration 0x248c540
    static void Construct();
};

struct AdjustGainsFounderBeliefMajorityReligion {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x234caa0
    static const char * GetTypeName();
    // XP2 declaration 0x234cab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d60
    void Destruct();
    // XP2 declaration 0x248caa0
    static void Construct();
};

struct AdoptAllyFoundedReligions {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x235ced0
    static const char * GetTypeName();
    // XP2 declaration 0x235cee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433940
    void Destruct();
    // XP2 declaration 0x24cebe0
    static void Construct();
};

struct AdjustReligiousSpreadDistance {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2353ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432900
    void Destruct();
    // XP2 declaration 0x24a9f00
    static void Construct();
};

struct AdjustReligiousSpreadStrength {
    Id amount = 0, technology = -1, extra = 0;
    bool Initialize(Q8 amount_q8 = 0, Id tech_index = -1, Q8 extra_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x2353be0
    static const char * GetTypeName();
    // XP2 declaration 0x2353bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432920
    void Destruct();
    // XP2 declaration 0x24aa460
    static void Construct();
};

struct AdjustReligionAwardsEnvoy {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

public:
    // XP2 declaration 0x23536a0
    static const char * GetTypeName();
    // XP2 declaration 0x23536b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432880
    void Destruct();
    // XP2 declaration 0x24a8980
    static void Construct();
};

struct AdjustReligionAwardsEnvoyReligiousPressure {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

public:
    // XP2 declaration 0x23a8610
    static const char * GetTypeName();
    // XP2 declaration 0x23a8620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363f0
    void Destruct();
    // XP2 declaration 0x2591cb0
    static void Construct();
};

struct GrantReligiousPressureVersusEmergencyMembers {
    requirements::Object owner{};
    Id amount = 0, range = 0;
    bool Initialize(requirements::Object context, Q8 amount_q8 = 0, Q8 range_q8 = 0);
    bool Apply(const CityReligion& subject, const GameReligion&, const requirements::EmergencyQueries&) const;
    bool Remove(const CityReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23ae5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d70
    // XP2 declaration 0x2436da0
    void Destruct();
    // XP2 declaration 0x25a1a10
    static void Construct();
};

struct AdjustReligionEnableAutoSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;

public:
    // XP2 declaration 0x2353880
    static const char * GetTypeName();
    // XP2 declaration 0x2353890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24328c0
    void Destruct();
    // XP2 declaration 0x24a9440
    static void Construct();
};

[[nodiscard]] religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name);

struct AddPlayerBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2343e50
    static const char * GetTypeName();
    // XP2 declaration 0x2343e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430eb0
    void Destruct();
    // XP2 declaration 0x246a000
    static void Construct();
};

struct AddReligiousBeliefYield {
    religion::BeliefYield row{religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Q8 amount_q8 = 0, const char* kind = "", Id district = -1,
                    Q8 per_q8 = 0, Id yield = -1);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2344160
    static const char * GetTypeName();
    // XP2 declaration 0x2344170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ef0
    void Destruct();
    // XP2 declaration 0x246aab0
    static void Construct();
};

struct AddReligiousBuilding {
    Id building = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2344390
    static const char * GetTypeName();
    // XP2 declaration 0x23443a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f10
    void Destruct();
    // XP2 declaration 0x246b010
    static void Construct();
};

struct AddReligiousUnit {
    Id unit = -1;
    bool Initialize(Id index = -1);
    bool Apply(GameReligion& game, Id type) const;
    bool Remove(GameReligion& game, Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23445f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f50
    void Destruct();
    // XP2 declaration 0x246baf0
    static void Construct();
};

struct AddReligiousBuildingMultiplier {
    Id yield = -1, percent = 0;
    bool founder_only = false;
    bool Initialize(Q8 multiplier_q8 = 0, Id index = -1, bool founder = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2344490
    static const char * GetTypeName();
    // XP2 declaration 0x23444a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f30
    void Destruct();
    // XP2 declaration 0x246b590
    static void Construct();
};

struct AdjustPlayerFaithFromDispersal {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x234e690
    static const char * GetTypeName();
    // XP2 declaration 0x234e6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432060
    void Destruct();
    // XP2 declaration 0x2494c40
    static void Construct();
};

struct AdjustReligionBuildingDiscount {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x23537a0
    static const char * GetTypeName();
    // XP2 declaration 0x23537b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24328a0
    void Destruct();
    // XP2 declaration 0x24a8ee0
    static void Construct();
};

struct GrantPlayerFaithFromHarvest {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236bb10
    static const char * GetTypeName();
    // XP2 declaration 0x236bb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434670
    void Destruct();
    // XP2 declaration 0x24e9710
    static void Construct();
};

struct GrantPlayerFaithFromRemoveFeature {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236bbf0
    static const char * GetTypeName();
    // XP2 declaration 0x236bc00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434690
    void Destruct();
    // XP2 declaration 0x24e9c70
    static void Construct();
};

struct GrantPlayerReligiousPressureGreatPersonActivated {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x236beb0
    static const char * GetTypeName();
    // XP2 declaration 0x236bec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346f0
    void Destruct();
    // XP2 declaration 0x24eac90
    static void Construct();
};

struct NaturalWonderRelic {
    Id amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236fca0
    static const char * GetTypeName();
    // XP2 declaration 0x236fcb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b60
    void Destruct();
    // XP2 declaration 0x24f5110
    static void Construct();
};

struct TreatCapitalAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x2371970
    static const char * GetTypeName();
    // XP2 declaration 0x2371980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434dc0
    void Destruct();
    // XP2 declaration 0x24fad50
    static void Construct();
};

struct TreatHolySiteAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x23af740
    static const char * GetTypeName();
    // XP2 declaration 0x23af750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436f20
    void Destruct();
    // XP2 declaration 0x25a4080
    static void Construct();
};

struct AdjustPlayerTradeRouteReligiousPressure {
    Id amount = 0;
    bool origin = false, destination = false;
    bool Initialize(Q8 amount_q8 = 0, bool from = false, bool to = false);
    bool Apply(PlayerReligion& subject) const;
    bool Remove(PlayerReligion& subject) const;

public:
    // XP2 declaration 0x23d57a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d57b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438120
    void Destruct();
    // XP2 declaration 0x2607720
    static void Construct();
};

// The combat manager already owns both counters used by the matching getters.
using ranged_operations::PlayerWalls;
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls&, Id delta);
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls&, Id delta, Id index);

struct AdjustUnitEnableWallAttackWholeGameSameReligion {
    bool Initialize();
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

public:
    // XP2 declaration 0x2356ef0
    static const char * GetTypeName();
    // XP2 declaration 0x2356f00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e20
    void Destruct();
    // XP2 declaration 0x24b5cb0
    static void Construct();
};

struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass {
    Id index = -1;
    bool Initialize(Id promotion_class = -1);
    bool Apply(PlayerWalls&) const;
    bool Remove(PlayerWalls&) const;

public:
    // XP2 declaration 0x2356f70
    static const char * GetTypeName();
    // XP2 declaration 0x2356f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e40
    void Destruct();
    // XP2 declaration 0x24b6210
    static void Construct();
};

} // namespace c6::religion_effects
