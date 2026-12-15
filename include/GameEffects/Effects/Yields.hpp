#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityYields.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include <string>

#include "GameCore/City/Founding.hpp"

namespace Simulation::YieldEffects {

using Id = std::int32_t;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24310e0
struct AdjustBuildingYieldModifier : CityEffect {
    AdjustBuildingYieldModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_Building;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2431700
struct AdjustCityYieldModifierFromFaith : CityEffect {
    AdjustCityYieldModifierFromFaith();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431720
struct AdjustCityYieldPerDistrict : CityEffect {
    AdjustCityYieldPerDistrict();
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

// Linux XP2 RVA 0x2431760
struct AdjustCityYieldPerTerrainType : CityEffect {
    AdjustCityYieldPerTerrainType();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::TerrainTypes m_Terrain;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24318a0
struct AdjustDistrictBaseYieldChange : DistrictEffect {
    AdjustDistrictBaseYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2431920
struct AdjustDistrictExtraRegionalYield : DistrictEffect {
    AdjustDistrictExtraRegionalYield();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2431a00
struct AdjustDistrictYieldBasedOnAdjacencyBonus : DistrictEffect {
    AdjustDistrictYieldBasedOnAdjacencyBonus();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::YieldTypes m_YieldToMirror;
    GameCore::YieldTypes m_YieldToGrant;
};

// Linux XP2 RVA 0x2431a20
struct AdjustDistrictYieldChange : DistrictEffect {
    AdjustDistrictYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2431a40
struct AdjustDistrictYieldModifier : DistrictEffect {
    AdjustDistrictYieldModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2431c80
struct AdjustFollowerYieldModifier : CityEffect {
    AdjustFollowerYieldModifier();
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

// Linux XP2 RVA 0x24326c0
struct AdjustPlayerYieldChange : PlayerEffect {
    AdjustPlayerYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2432940
struct AdjustResourceYieldByCount : CityEffect {
    AdjustResourceYieldByCount();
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

// Linux XP2 RVA 0x2433900
struct AdjustWonderYieldChange : CityEffect {
    AdjustWonderYieldChange();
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

// Linux XP2 RVA 0x2433920
struct AdjustYieldByNumberOfResources : CityEffect {
    AdjustYieldByNumberOfResources();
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

// Linux XP2 RVA 0x2433b70
struct CityAdjustBuildingFeatureYieldChange : CityEffect {
    CityAdjustBuildingFeatureYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2435930
struct AdjustBuildingYieldChange : CityEffect {
    AdjustBuildingYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_Building;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    bool m_bCityStatesOnly;
};

// Linux XP2 RVA 0x2435950
struct AdjustBuildingYieldModifiersForDistrict : CityEffect {
    AdjustBuildingYieldModifiersForDistrict();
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
};

// Linux XP2 RVA 0x2435990
struct AdjustCityAllYieldsChange : CityEffect {
    AdjustCityAllYieldsChange();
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

// Linux XP2 RVA 0x24359d0
struct AdjustCityAllowedIncomingRegionalStacking : CityEffect {
    AdjustCityAllowedIncomingRegionalStacking();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_eYield;
};

// Linux XP2 RVA 0x2435cd0
struct AdjustCityYieldPerPopulation : CityEffect {
    AdjustCityYieldPerPopulation();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    float m_Amount;
};

// Linux XP2 RVA 0x2435e00 0x2435e30
struct AdjustDistrictYieldBasedOnAppeal : CityEffect {
    AdjustDistrictYieldBasedOnAppeal();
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
    int m_iRequiredAppeal;
    int m_iTilesRequired;
    int m_iYieldChange;
    GameCore::LocalizationString m_Description;
};

// Linux XP2 RVA 0x2437790
struct AdjustCityYieldFromPoweredBuilding : CityEffect {
    AdjustCityYieldFromPoweredBuilding();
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

// Linux XP2 RVA 0x24377d0
struct AdjustCityYieldPerTerrainClassCities : CityEffect {
    AdjustCityYieldPerTerrainClassCities();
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

} // namespace GameEffects::Effects
