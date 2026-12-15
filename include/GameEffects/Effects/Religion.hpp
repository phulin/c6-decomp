#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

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

// Linux XP2 RVA 0x2436540 0x2594de0
struct AdjustUnitFaithOnDistrictPlunder : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2436560 0x2595340
struct AdjustUnitFaithOnImprovementPlunder : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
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

// Linux XP2 RVA 0x2433290 0x24c0360
struct AdjustUnitLandVictorySpread : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bLandVictorySpread;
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

// Linux XP2 RVA 0x24385f0 0x2613e00
struct AdjustUnitInitiationYieldPopulation : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x24310c0 0x246f180
struct AdjustBuildingSpreadCharges : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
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

// Linux XP2 RVA 0x2431460 0x2477f30
struct AdjustCityReligionExtraPromotions : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435bd0 0x257cd90
struct AdjustCityReligionPressure : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435bb0 0x257c830
struct AdjustCityReligionIgnorePressure : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool m_bEnable;
};

// Linux XP2 RVA 0x2431bf0 0x2488f80
struct AdjustFaithPeacefulReligionFounders : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_amount;
};

// Linux XP2 RVA 0x2431d40 0x248c540
struct AdjustGainsAllFollowerBeliefs : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Enable;
};

// Linux XP2 RVA 0x2431d60 0x248caa0
struct AdjustGainsFounderBeliefMajorityReligion : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_Enable;
};

// Linux XP2 RVA 0x2433940 0x24cebe0
struct AdoptAllyFoundedReligions : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bAdopt;
};

// Linux XP2 RVA 0x2432900 0x24a9f00
struct AdjustReligiousSpreadDistance : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_iDistanceChange;
};

// Linux XP2 RVA 0x2432920 0x24aa460
struct AdjustReligiousSpreadStrength : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;

private:
    int m_iSpreadMultiplier;
    GameCore::TechTypes m_eSpreadEnhancingTech;
    int m_iTechEnabledSpreadMultiplier;
};

// Linux XP2 RVA 0x2432880 0x24a8980
struct AdjustReligionAwardsEnvoy : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;

private:
    int m_Enable;
};

// Linux XP2 RVA 0x24363f0 0x2591cb0
struct AdjustReligionAwardsEnvoyReligiousPressure : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;

private:
    int m_Amount;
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

// Linux XP2 RVA 0x24328c0 0x24a9440
struct AdjustReligionEnableAutoSpread : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;

private:
    int m_Enable;
};


// Linux XP2 RVA 0x2430eb0 0x246a000
struct AddPlayerBeliefYield : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BeliefYieldTypes m_BeliefYieldType;
    GameCore::YieldTypes m_YieldType;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_DistrictType;
};

// Linux XP2 RVA 0x2430ef0 0x246aab0
struct AddReligiousBeliefYield : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BeliefYieldTypes m_BeliefYieldType;
    GameCore::YieldTypes m_YieldType;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_DistrictType;
};

// Linux XP2 RVA 0x2430f10 0x246b010
struct AddReligiousBuilding : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_Building;
};

// Linux XP2 RVA 0x2430f50 0x246baf0
struct AddReligiousUnit : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_Unit;
};

// Linux XP2 RVA 0x2430f30 0x246b590
struct AddReligiousBuildingMultiplier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_iMultiplier;
    bool m_bFounder;
};

// Linux XP2 RVA 0x2432060 0x2494c40
struct AdjustPlayerFaithFromDispersal : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24328a0 0x24a8ee0
struct AdjustReligionBuildingDiscount : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iDiscount;
};

// Linux XP2 RVA 0x2434670 0x24e9710
struct GrantPlayerFaithFromHarvest : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434690 0x24e9c70
struct GrantPlayerFaithFromRemoveFeature : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24346f0 0x24eac90
struct GrantPlayerReligiousPressureGreatPersonActivated : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434b60 0x24f5110
struct NaturalWonderRelic : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434dc0 0x24fad50
struct TreatCapitalAsHolyCity : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bValue;
};

// Linux XP2 RVA 0x2436f20 0x25a4080
struct TreatHolySiteAsHolyCity : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bValue;
};

// Linux XP2 RVA 0x2438120 0x2607720
struct AdjustPlayerTradeRouteReligiousPressure : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
};


// Linux XP2 RVA 0x2432e20 0x24b5cb0
struct AdjustUnitEnableWallAttackWholeGameSameReligion : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
};

// Linux XP2 RVA 0x2432e40 0x24b6210
struct AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;
};

} // namespace GameEffects::Effects
