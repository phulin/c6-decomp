#pragma once

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "XP2/Types.hpp"

namespace Simulation::GrowthEffects {

using Id = std::int32_t;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430f90 0x246c5b0
struct AdjustAddAmenityPerAdjacentLuxury : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool m_AddAmenity;
};

// Linux XP2 RVA 0x2431030 0x246e090
struct AdjustBuildingHousing : CityEffect {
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

// Linux XP2 RVA 0x2431100 0x246fc40
struct AdjustCitiesFreshWaterBonus : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bHasBonus;
};

// Linux XP2 RVA 0x2431190 0x2470c80
struct AdjustCityAmenitiesFromCityStates : CityEffect {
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

// Linux XP2 RVA 0x24311b0 0x24711e0
struct AdjustCityAmenitiesFromGreatPeople : CityEffect {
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

// Linux XP2 RVA 0x24311d0 0x2471740
struct AdjustCityAmenitiesFromReligion : CityEffect {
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

// Linux XP2 RVA 0x2431260 0x2472790
struct AdjustCityEntertainmentFromWonderAdjacentNextToLake : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_eBuildingType;
};

// Linux XP2 RVA 0x24312c0 0x24737b0
struct AdjustCityGrowth : CityEffect {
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

// Linux XP2 RVA 0x2431300 0x24742a0
struct AdjustCityHappinessYield : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::HappinessTypes m_eHappiness;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2431320 0x2474800
struct AdjustCityHousingFromGreatPeople : CityEffect {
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

// Linux XP2 RVA 0x2431340 0x2474d60
struct AdjustCityHousingFromGreatWorks : CityEffect {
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

// Linux XP2 RVA 0x2431880 0x24813b0
struct AdjustDistrictAmenity : DistrictEffect {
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

// Linux XP2 RVA 0x24318c0 0x2481e70
struct AdjustDistrictExtraEntertainment : DistrictEffect {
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

// Linux XP2 RVA 0x24318e0 0x24823d0
struct AdjustDistrictExtraRegionalEntertainment : DistrictEffect {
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

// Linux XP2 RVA 0x2431900 0x2482930
struct AdjustDistrictExtraRegionalRange : DistrictEffect {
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

// Linux XP2 RVA 0x2431940 0x24833f0
struct AdjustDistrictHousing : DistrictEffect {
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

// Linux XP2 RVA 0x2431ec0 0x2490620
struct AdjustImprovementHousing : CityEffect {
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

// Linux XP2 RVA 0x2431f40 0x2491be0
struct AdjustNoFreshWaterHousing : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool m_NoHousing;
};

// Linux XP2 RVA 0x24327f0 0x24a7960
struct AdjustPolicyAmenity : CityEffect {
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

// Linux XP2 RVA 0x2432810 0x24a7ec0
struct AdjustPolicyHousing : CityEffect {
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

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

[[nodiscard]] GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder&, Id owner, std::uint32_t id);
[[nodiscard]] GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder&, GameCore::Player::ComponentID city);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432830 0x2432860 0x24a8420
struct AdjustPopulationFromPlot : BaseEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
    GameEffects::ModifierObjectReference m_Owner;
};

// Linux XP2 RVA 0x24338a0 0x24cd100
struct AdjustWaterHousing : CityEffect {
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

// Linux XP2 RVA 0x2435ad0 0x257a250
struct AdjustCityHousingPerDistrict : CityEffect {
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

// Linux XP2 RVA 0x2435c50 0x257e310
struct AdjustCitySettlerConsumePop : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool b_Consume;
};

// Linux XP2 RVA 0x2435e70 0x2582f70
struct AdjustExtraStartingPopulationOffHomeContinent : PlayerEffect {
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

// Linux XP2 RVA 0x2435eb0 0x2583a70
struct AdjustImprovementAmenity : CityEffect {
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

// Linux XP2 RVA 0x2436490 0x2593840
struct AdjustTraitAmenity : CityEffect {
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

// Linux XP2 RVA 0x2437590 0x25e8f60
struct AdjustCityEntertainment : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437630 0x25eaa40
struct AdjustCityFreePower : BaseEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    int m_Amount;
    GameCore::FreePowerSourceTypes m_SourceType;
};

// Linux XP2 RVA 0x24376d0 0x25ec520
struct AdjustCityPopulationCreateUnit : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    GameCore::UnitTypes m_UnitType;
};

// Linux XP2 RVA 0x2437730 0x25ed500
struct AdjustCityRequiredPower : CityEffect {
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

// Linux XP2 RVA 0x2437b60 0x25f83f0
struct AdjustModifiedFreePowerInCity : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2437ba0 0x25f8eb0
struct AdjustNaturalWonderAmenity : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24381c0 0x2609200
struct AdjustPopulationAfterConquest : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Percent;
};

// Linux XP2 RVA 0x2438240 0x260a780
struct AdjustReligionAmenitiesForMinimumFollowers : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amenities;
    int m_Followers;
};

} // namespace GameEffects::Effects
