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
    Id building = -1, district = -1, terrain = -1, feature = -1;
    bool city_states_only = false;
    Id yield_to_mirror = -1, yield_to_grant = -1;
    Id required_appeal_q8 = 0, tiles_required_q8 = 256, yield_change_q8 = 0;
    std::string description{};
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24310e0
struct AdjustBuildingYieldModifier {
    Simulation::YieldEffects::Id building = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246f6e0
    static void Construct();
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
    Simulation::YieldEffects::Id terrain = -1, yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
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
struct AdjustDistrictYieldBasedOnAdjacencyBonus {
    Simulation::YieldEffects::Id source = -1, target = -1;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(Simulation::DistrictYields&) const;
    bool Remove(Simulation::DistrictYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2485430
    static void Construct();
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
struct AdjustWonderYieldChange {
    Simulation::YieldEffects::Id yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ce120
    static void Construct();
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
struct AdjustBuildingYieldChange {
    Simulation::YieldEffects::Id building = -1, yield = -1, amount = 0;
    bool city_states_only = false;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&);
    bool Remove(GameCore::City::Instance&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2575c70
    static void Construct();
};

// Linux XP2 RVA 0x2435950
struct AdjustBuildingYieldModifiersForDistrict {
    Simulation::YieldEffects::Id district = -1, yield = -1, amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(GameCore::City::Instance&, std::span<const Simulation::YieldEffects::Id> indices = {}) const;
    bool Remove(GameCore::City::Instance&, std::span<const Simulation::YieldEffects::Id> indices = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25761d0
    static void Construct();
};

// Linux XP2 RVA 0x2435990
struct AdjustCityAllYieldsChange {
    Simulation::YieldEffects::Id amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    // With no explicit collection indices, the definition order is dense.
    bool Apply(GameCore::City::Instance&, std::span<const Simulation::YieldEffects::Id> indices = {}) const;
    bool Remove(GameCore::City::Instance&, std::span<const Simulation::YieldEffects::Id> indices = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2576c90
    static void Construct();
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
struct AdjustCityYieldPerPopulation {
    Simulation::YieldEffects::Id yield = -1;
    float amount = 0;
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257f8d0
    static void Construct();
};

// Linux XP2 RVA 0x2435e00 0x2435e30
struct AdjustDistrictYieldBasedOnAppeal {
    Simulation::YieldEffects::Id district = -1, yield = -1, minimum = 0, tiles = 1, amount = 0;
    std::string description{};
    bool Initialize(const Simulation::YieldEffects::Arguments&);
    bool Apply(Simulation::PlotYield::CityState&) const;
    bool Remove(Simulation::PlotYield::CityState&) const;

public:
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
