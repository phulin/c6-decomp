#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements { struct EmergencyQueries; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation::ReligionEffects {

using Simulation::Religion::Id;
using Simulation::Religion::Q8;

namespace ops = SkipTurn;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436540
struct AdjustUnitFaithOnDistrictPlunder {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2594de0
    static void Construct();
};

// Linux XP2 RVA 0x2436560
struct AdjustUnitFaithOnImprovementPlunder {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2595340
    static void Construct();
};

// Linux XP2 RVA 0x2432ec0 0x2432ef0
struct AdjustUnitEvictPercent {
    Simulation::ReligionEffects::Id amount = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b7790
    static void Construct();
};

// Linux XP2 RVA 0x2432fd0 0x2433000
struct AdjustUnitForeignSpread {
    Simulation::ReligionEffects::Id amount = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b9d30
    static void Construct();
};

// Linux XP2 RVA 0x24333e0 0x2433410
struct AdjustUnitNoForeignSpread {
    bool enable = false;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(bool value = false);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c33c0
    static void Construct();
};

// Linux XP2 RVA 0x2433290
struct AdjustUnitLandVictorySpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c0360
    static void Construct();
};

// Linux XP2 RVA 0x2433240 0x2433270
struct AdjustUnitInitiationYield {
    Simulation::ReligionEffects::Id yield = -1, amount = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, Simulation::ReligionEffects::Id yield_index = -1);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bfe00
    static void Construct();
};

// Linux XP2 RVA 0x24385f0
struct AdjustUnitInitiationYieldPopulation {
    Simulation::ReligionEffects::Id yield = -1, amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, Simulation::ReligionEffects::Id yield_index = -1);
    bool Apply(GameCore::Unit::Religion& subject) const;
    bool Remove(GameCore::Unit::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2613e00
    static void Construct();
};

// Linux XP2 RVA 0x24310c0
struct AdjustBuildingSpreadCharges {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Unit::Religion& subject, Simulation::SkipTurn::Effects& reports) const;
    bool Remove(GameCore::Unit::Religion& subject, Simulation::SkipTurn::Effects& reports) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246f180
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

// Bind the player's existing unit manager to its per-player charge counter.
struct PlayerUnits {
    Id extra_spread_charges = 0;
    void ChangeExtraSpreadCharges(Id delta);
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24336e0 0x2433710
struct AdjustUnitSpreadCharges {
    using Resolve = std::function<Simulation::ReligionEffects::PlayerUnits*(const Simulation::Requirements::Object&)>;
    Simulation::Requirements::Object owner{};
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::Requirements::Object context, Simulation::ReligionEffects::Q8 amount_q8 = 0);
    void AttachModifier(Simulation::ReligionEffects::Id modifier, const Resolve&) const;
    void DetachModifier(Simulation::ReligionEffects::Id modifier, const Resolve&) const;
    bool Apply(GameCore::Unit::Religion&, Simulation::SkipTurn::Effects&) const;
    bool Remove(GameCore::Unit::Instance&, Simulation::SkipTurn::Effects&, GameCore::Unit::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c95b0
    static void Construct();
};

// Linux XP2 RVA 0x2431460
struct AdjustCityReligionExtraPromotions {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::City::Religion& subject) const;
    bool Remove(GameCore::City::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2477f30
    static void Construct();
};

// Linux XP2 RVA 0x2435bd0
struct AdjustCityReligionPressure {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::City::Religion& subject) const;
    bool Remove(GameCore::City::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257cd90
    static void Construct();
};

// Linux XP2 RVA 0x2435bb0
struct AdjustCityReligionIgnorePressure {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::City::Religion& subject) const;
    bool Remove(GameCore::City::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257c830
    static void Construct();
};

// Linux XP2 RVA 0x2431bf0
struct AdjustFaithPeacefulReligionFounders {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2488f80
    static void Construct();
};

// Linux XP2 RVA 0x2431d40
struct AdjustGainsAllFollowerBeliefs {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248c540
    static void Construct();
};

// Linux XP2 RVA 0x2431d60
struct AdjustGainsFounderBeliefMajorityReligion {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248caa0
    static void Construct();
};

// Linux XP2 RVA 0x2433940
struct AdoptAllyFoundedReligions {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cebe0
    static void Construct();
};

// Linux XP2 RVA 0x2432900
struct AdjustReligiousSpreadDistance {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a9f00
    static void Construct();
};

// Linux XP2 RVA 0x2432920
struct AdjustReligiousSpreadStrength {
    Simulation::ReligionEffects::Id amount = 0, technology = -1, extra = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, Simulation::ReligionEffects::Id tech_index = -1, Simulation::ReligionEffects::Q8 extra_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aa460
    static void Construct();
};

// Linux XP2 RVA 0x2432880
struct AdjustReligionAwardsEnvoy {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    bool Remove(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a8980
    static void Construct();
};

// Linux XP2 RVA 0x24363f0
struct AdjustReligionAwardsEnvoyReligiousPressure {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    bool Remove(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2591cb0
    static void Construct();
};

// Linux XP2 RVA 0x2436d70 0x2436da0
struct GrantReligiousPressureVersusEmergencyMembers {
    Simulation::Requirements::Object owner{};
    Simulation::ReligionEffects::Id amount = 0, range = 0;
    bool Initialize(Simulation::Requirements::Object context, Simulation::ReligionEffects::Q8 amount_q8 = 0, Simulation::ReligionEffects::Q8 range_q8 = 0);
    bool Apply(const GameCore::City::Religion& subject, const GameCore::Game::Religion&, const Simulation::Requirements::EmergencyQueries&) const;
    bool Remove(const GameCore::City::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a1a10
    static void Construct();
};

// Linux XP2 RVA 0x24328c0
struct AdjustReligionEnableAutoSpread {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    bool Remove(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a9440
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

[[nodiscard]] Simulation::Religion::BeliefYieldType NameToBeliefYieldType(std::uint32_t name);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430eb0
struct AddPlayerBeliefYield {
    Simulation::Religion::BeliefYield row{Simulation::Religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, const char* kind = "", Simulation::ReligionEffects::Id district = -1,
                    Simulation::ReligionEffects::Q8 per_q8 = 0, Simulation::ReligionEffects::Id yield = -1);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246a000
    static void Construct();
};

// Linux XP2 RVA 0x2430ef0
struct AddReligiousBeliefYield {
    Simulation::Religion::BeliefYield row{Simulation::Religion::BeliefYieldType(-1), -1, 0, 0};
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, const char* kind = "", Simulation::ReligionEffects::Id district = -1,
                    Simulation::ReligionEffects::Q8 per_q8 = 0, Simulation::ReligionEffects::Id yield = -1);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246aab0
    static void Construct();
};

// Linux XP2 RVA 0x2430f10
struct AddReligiousBuilding {
    Simulation::ReligionEffects::Id building = -1;
    bool Initialize(Simulation::ReligionEffects::Id index = -1);
    bool Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    bool Remove(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246b010
    static void Construct();
};

// Linux XP2 RVA 0x2430f50
struct AddReligiousUnit {
    Simulation::ReligionEffects::Id unit = -1;
    bool Initialize(Simulation::ReligionEffects::Id index = -1);
    bool Apply(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    bool Remove(GameCore::Game::Religion& game, Simulation::ReligionEffects::Id type) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246baf0
    static void Construct();
};

// Linux XP2 RVA 0x2430f30
struct AddReligiousBuildingMultiplier {
    Simulation::ReligionEffects::Id yield = -1, percent = 0;
    bool founder_only = false;
    bool Initialize(Simulation::ReligionEffects::Q8 multiplier_q8 = 0, Simulation::ReligionEffects::Id index = -1, bool founder = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246b590
    static void Construct();
};

// Linux XP2 RVA 0x2432060
struct AdjustPlayerFaithFromDispersal {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2494c40
    static void Construct();
};

// Linux XP2 RVA 0x24328a0
struct AdjustReligionBuildingDiscount {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a8ee0
    static void Construct();
};

// Linux XP2 RVA 0x2434670
struct GrantPlayerFaithFromHarvest {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e9710
    static void Construct();
};

// Linux XP2 RVA 0x2434690
struct GrantPlayerFaithFromRemoveFeature {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e9c70
    static void Construct();
};

// Linux XP2 RVA 0x24346f0
struct GrantPlayerReligiousPressureGreatPersonActivated {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24eac90
    static void Construct();
};

// Linux XP2 RVA 0x2434b60
struct NaturalWonderRelic {
    Simulation::ReligionEffects::Id amount = 0;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f5110
    static void Construct();
};

// Linux XP2 RVA 0x2434dc0
struct TreatCapitalAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24fad50
    static void Construct();
};

// Linux XP2 RVA 0x2436f20
struct TreatHolySiteAsHolyCity {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a4080
    static void Construct();
};

// Linux XP2 RVA 0x2438120
struct AdjustPlayerTradeRouteReligiousPressure {
    Simulation::ReligionEffects::Id amount = 0;
    bool origin = false, destination = false;
    bool Initialize(Simulation::ReligionEffects::Q8 amount_q8 = 0, bool from = false, bool to = false);
    bool Apply(GameCore::Player::Religion& subject) const;
    bool Remove(GameCore::Player::Religion& subject) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2607720
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ReligionEffects {

// The combat manager already owns both counters used by the matching getters.
using RangedOperations::PlayerWalls;
void ChangeEnableWallAttackWholeGameSameReligion(PlayerWalls&, Id delta);
void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(PlayerWalls&, Id delta, Id index);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432e20
struct AdjustUnitEnableWallAttackWholeGameSameReligion {
    bool Initialize();
    bool Apply(Simulation::RangedOperations::PlayerWalls&) const;
    bool Remove(Simulation::RangedOperations::PlayerWalls&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b5cb0
    static void Construct();
};

// Linux XP2 RVA 0x2432e40
struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass {
    Simulation::ReligionEffects::Id index = -1;
    bool Initialize(Simulation::ReligionEffects::Id promotion_class = -1);
    bool Apply(Simulation::RangedOperations::PlayerWalls&) const;
    bool Remove(Simulation::RangedOperations::PlayerWalls&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b6210
    static void Construct();
};

} // namespace GameEffects::Effects
