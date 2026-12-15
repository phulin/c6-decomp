#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "Types/Vector.hpp"

#include "GameCore/City/Gold.hpp"

namespace Simulation::PurchaseEffects {
using Int = std::int32_t;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24310a0
struct AdjustBuildingPurchaseCost : CityEffect {
    // Value initialization zeros the scalars before the implicit base construction.
    // Linux XP2 RVA 0x246ec20
    AdjustBuildingPurchaseCost() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_eBuildingType;
    int m_iAmount;
};

// Linux XP2 RVA 0x24335b0 0x24335e0
struct AdjustUnitPurchaseCost : CityEffect {
    AdjustUnitPurchaseCost();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0>> m_Units;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_Amounts;
};

// Linux XP2 RVA 0x24373e0 0x2437410
struct AdjustAllUnitsPurchaseCost : CityEffect {
    // Linux XP2 RVA 0x25e4ec0
    AdjustAllUnitsPurchaseCost() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
    bool m_bCivilian;
    std::string m_UnitDomain;
};

// Linux XP2 RVA 0x2435830
struct AdjustAllBuildingsPurchaseCost : CityEffect {
    // Linux XP2 RVA 0x2574170
    AdjustAllBuildingsPurchaseCost() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2437380
struct AdjustAllDistrictsPurchaseCost : CityEffect {
    // Linux XP2 RVA 0x25e3e80
    AdjustAllDistrictsPurchaseCost() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2435a90 0x2579790
struct AdjustCityGoldFromCitizens : CityEffect {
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

// Linux XP2 RVA 0x2432780 0x24a6b90
struct AdjustPlotPurchaseCost : CityEffect {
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

// Linux XP2 RVA 0x24381a0
struct AdjustPlotPurchaseCostTerrain : CityEffect {
    // Linux XP2 RVA 0x2608ca0
    AdjustPlotPurchaseCostTerrain() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    GameCore::TerrainTypes m_TerrainType;
};

// Linux XP2 RVA 0x2434270
struct EnableBuildingFaithPurchase : CityEffect {
    // Linux XP2 RVA 0x24e0430
    EnableBuildingFaithPurchase() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_eDistrict;
};

// Linux XP2 RVA 0x2434290
struct EnableSpecificBuildingFaithPurchase : CityEffect {
    // Linux XP2 RVA 0x24e0990
    EnableSpecificBuildingFaithPurchase() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_eBuilding;
};

// Linux XP2 RVA 0x24342b0 0x24342e0
struct EnableUnitFaithPurchase : CityEffect {
    // Linux XP2 RVA 0x24e0ef0
    EnableUnitFaithPurchase() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    std::string m_szTag;
};

} // namespace GameEffects::Effects
