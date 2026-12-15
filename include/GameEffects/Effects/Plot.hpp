#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "String/Basic.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431ee0
struct AdjustImprovementProperty : BaseEffect {
    AdjustImprovementProperty();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    uint32_t m_Key;
    int32_t m_Amount;
};

// Linux XP2 RVA 0x2436d50
struct GrantImprovementAdjacentYields : BaseEffect {
    GrantImprovementAdjacentYields();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    int m_iScalingFactor;
};

// Linux XP2 RVA 0x24377b0
struct AdjustCityYieldPerFlood : CityEffect {
    AdjustCityYieldPerFlood();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2438360
struct AdjustTerrainYieldFromAdjacentImprovements : CityEffect {
    AdjustTerrainYieldFromAdjacentImprovements();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::TerrainTypes m_Terrain;
    GameCore::ImprovementTypes m_Improvement;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x24377f0
struct AdjustCityYieldPerTerrainClassCitiesImprovement : CityEffect {
    AdjustCityYieldPerTerrainClassCitiesImprovement();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::ImprovementTypes m_Improvement;
    int m_Amount;
};

// Linux XP2 RVA 0x24326e0
struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource : PlayerEffect {
    AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::ResourceTypes m_Resource;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2437b20
struct AdjustImprovementValidTerrain : CityEffect {
    AdjustImprovementValidTerrain();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::TerrainTypes m_TerrainType;
    GameCore::ImprovementTypes m_ImprovementType;
};

// Linux XP2 RVA 0x24359b0 0x25771f0
struct AdjustCityAllowedImprovement : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ImprovementTypes m_eImprovement;
};

// Linux XP2 RVA 0x2434af0 0x2434b20
struct ImprovementAdjacency : CityEffect {
    ImprovementAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::ImprovementTypes m_Improvement;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436be0 0x2436c10
struct DistrictAdjacency : CityEffect {
    DistrictAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436c30 0x2436c60
struct FeatureAdjacency : CityEffect {
    FeatureAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::FeatureTypes m_Feature;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436e50 0x2436e80
struct RiverAdjacency : CityEffect {
    RiverAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2436ea0 0x2436ed0
struct TerrainAdjacency : CityEffect {
    TerrainAdjacency();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    GameCore::TerrainTypes m_Terrain;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
};

} // namespace GameEffects::Effects
