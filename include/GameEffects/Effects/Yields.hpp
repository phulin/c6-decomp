#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityYields.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include <string>

#include "GameCore/City/Founding.hpp"

namespace Simulation::YieldEffects {

using Id = std::int32_t;

// Argument processor results. Numeric values are still signed Q8.
struct Arguments {
    Id yield = -1, amount_q8 = 0;
    Id district = -1, terrain = -1, feature = -1;
    Id required_appeal_q8 = 0, tiles_required_q8 = 256, yield_change_q8 = 0;
    std::string description{};
};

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
struct AdjustCityYieldPerTerrainType {
    GameCore::YieldTypes m_Yield;
    GameCore::TerrainTypes m_Terrain;
    GameCore::FixedPoint m_Amount;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(CityReference);
    bool Remove(CityReference);

    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247f2d0
    static void Construct();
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
struct AdjustResourceYieldByCount {
    Simulation::YieldEffects::Id yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aa9c0
    static void Construct();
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
struct AdjustYieldByNumberOfResources {
    Simulation::YieldEffects::Id yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ce680
    static void Construct();
};

// Linux XP2 RVA 0x2433b70
struct CityAdjustBuildingFeatureYieldChange {
    Simulation::YieldEffects::Id feature = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d1a50
    static void Construct();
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
struct AdjustCityAllowedIncomingRegionalStacking {
    Simulation::YieldEffects::Id yield = -1;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2577750
    static void Construct();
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
struct AdjustDistrictYieldBasedOnAppeal {
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_iRequiredAppeal;
    int m_iTilesRequired;
    int m_iYieldChange;
    GameCore::LocalizationString m_Description;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(CityReference);
    bool Remove(CityReference);

    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2582490
    static void Construct();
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
