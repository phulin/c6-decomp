#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "Simulation/Initialization/Types.hpp"

namespace Simulation::PlayerEffects {

using Initialization::Id;
using Initialization::Hash;

[[nodiscard]] Id NameToResourceUsageType(Hash hash);
[[nodiscard]] Id AsInt(Id amount_q8);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431c30 0x2489a40
struct AdjustFeaturePrereq : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::CivicTypes m_eCivic;
    GameCore::FeatureTypes m_eFeature;
};

// Linux XP2 RVA 0x2434ba0 0x24f5bd0
struct PlayerAdjustFeatureRequiredForSpecialtyDistricts : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FeatureTypes m_eFeatureType;
};

// Linux XP2 RVA 0x2434c00 0x24f6bd0
struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
};

// Linux XP2 RVA 0x2432020 0x2494180
struct AdjustPlayerEmbarkUnitPass : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitTypes m_Unit;
};

// Linux XP2 RVA 0x2431860 0x2480e30
struct AdjustDistrictAirSlots : DistrictEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434350 0x24e1f00
struct GrantAirSlots : public UnitEffect {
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

// Linux XP2 RVA 0x2438850 0x2618430
struct CityRecommissionReactor : public CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
};

// Linux XP2 RVA 0x2437f40 0x26025d0
struct AdjustPlayerRandomEventsAvoided : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::RandomEventTypes m_Event;
};

// Linux XP2 RVA 0x24380c0 0x2606700
struct AdjustPlayerTerrainWorkImpassableModifier : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_bValid;
    GameCore::TerrainTypes m_eTerrain;
};

// Linux XP2 RVA 0x2438220 0x260a220
struct AdjustRandomEventNoUnitDamage : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::RandomEventTypes m_Event;
    bool m_NoDamage;
};

// Linux XP2 RVA 0x2438200 0x2609cc0
struct AdjustRandomEventModifiedDamageOpposingPlayer : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::RandomEventTypes m_Event;
    int m_Amount;
};

// Linux XP2 RVA 0x2437530 0x25e7f40
struct AdjustCO2GenerationReduction : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    GameCore::ResourceUsageType m_ResourceUsageType;
};

} // namespace GameEffects::Effects
