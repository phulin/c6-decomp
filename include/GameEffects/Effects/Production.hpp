#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "Types/Vector.hpp"

#include <string>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430fb0 0x246cb10
struct AdjustAllDistrictProductionModifier : CityEffect {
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

// Linux XP2 RVA 0x2432960 0x24aaf20
struct AdjustRiverDistrictProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    int m_ProductionModifier;
};

// Linux XP2 RVA 0x2432980 0x24ab480
struct AdjustRiverWonderProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_amount;
};

// Linux XP2 RVA 0x24338e0 0x24cdbc0
struct AdjustWonderProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_amount;
};

// Linux XP2 RVA 0x2435850 0x25746d0
struct AdjustAllUnitProductionModifier : CityEffect {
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

// Linux XP2 RVA 0x2437320 0x25e2e60
struct AdjustAdjacentCityRiverBuildingProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_ProductionModifier;
};

// Linux XP2 RVA 0x2437340 0x25e33c0
struct AdjustAdjacentCityRiverDistrictProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_ProductionModifier;
};

// Linux XP2 RVA 0x2437750 0x25eda60
struct AdjustCityStrategicResourceRequirementModifier : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iDelta;
};

// Linux XP2 RVA 0x2435810 0x2573c10
struct AdjustAllBuildingProductionModifier : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    bool m_bIsWonder;
};

// Linux XP2 RVA 0x24313c0 0x24762e0
struct AdjustCityProductionBuilding : CityEffect {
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

// Linux XP2 RVA 0x24313e0 0x2476840
struct AdjustCityProductionDistrict : CityEffect {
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

// Linux XP2 RVA 0x2431400 0x2476da0
struct AdjustCityProductionUnit : CityEffect {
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

// Linux XP2 RVA 0x2437850 0x25f0560
struct AdjustDistrictAdjacentNaturalWonderProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::FeatureTypes m_Feature;
    int m_ProductionModifier;
};

// Linux XP2 RVA 0x24386e0 0x2615e60
struct AdjustWonderAdjacentNaturalWonderProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::FeatureTypes m_Feature;
    int m_amount;
};

// Linux XP2 RVA 0x2437890 0x25f1020
struct AdjustDistrictBuildingProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_DistrictType;
    int m_Amount;
};

// Linux XP2 RVA 0x2430ff0 0x246d5d0
struct AdjustAllProjectsProduction : CityEffect {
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

// Linux XP2 RVA 0x24329a0 0x24ab9e0
struct AdjustSpaceRaceProjectsProduction : CityEffect {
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

// Linux XP2 RVA 0x24363d0 0x2591750
struct AdjustProjectProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ProjectTypes m_ProjectType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431960 0x2483950
struct AdjustDistrictProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::DistrictTypes m_District;
    int m_ProductionModifier;
};

// Linux XP2 RVA 0x2430fd0 0x246d070
struct AdjustAllDistrictsProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    bool m_NotSpecialty;
};

// Linux XP2 RVA 0x2431050 0x2431080
struct AdjustBuildingProduction : CityEffect {
    AdjustBuildingProduction();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0>> m_Buildings;
    int m_ProductionModifier;
    Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0>> m_Districts;
};

// Linux XP2 RVA 0x24338c0 0x24cd660
struct AdjustWonderEraProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
    bool m_bIsWonder;
    int m_StartEra;
    int m_EndEra;
};

// Linux XP2 RVA 0x2431140 0x2431170 0x2470710
struct AdjustCityAllMilitaryUnitsProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    int m_StartEra;
    int m_EndEra;
    GameEffects::ArgumentString m_PromotionClass;
};

// Linux XP2 RVA 0x2432db0 0x2432de0 0x24b51f0
struct AdjustUnitDomainProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    std::string m_Domain;
    int m_Amount;
};

// Linux XP2 RVA 0x2431210 0x2431240 0x2472220
struct AdjustCityCorpsArmyProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_amount;
    std::string m_UnitDomain;
};

// Linux XP2 RVA 0x2433770 0x24337a0 0x24ca5f0
struct AdjustUnitTagEraProduction : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    std::string m_ClassTag;
    GameCore::EraTypes m_EraType;
    int m_Amount;
};

struct AdjustUnitProduction : IModifierEffect {
    AdjustUnitProduction();
    // Linux XP2 RVA 0x2433520 0x2433550
    virtual ~AdjustUnitProduction() = default;

    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool Apply(CityReference);
    bool Remove(CityReference);
    bool Apply(PlayerReference);
    bool Remove(PlayerReference);
    [[nodiscard]] bool SupportsRemove() const override;
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;

private:
    Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0>> m_Units;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_ProductionModifiers;
};

// Linux XP2 RVA 0x2488490
struct AdjustExtraUnitCopy : IModifierEffect {
    // Linux XP2 RVA 0x2431b50 0x2431b60
    virtual ~AdjustExtraUnitCopy() = default;

    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool Apply(CityReference);
    bool Remove(CityReference);
    bool Apply(PlayerReference);
    bool Remove(PlayerReference);
    [[nodiscard]] bool SupportsRemove() const override;
    // XP2 declaration 0x234baf0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;

private:
    GameCore::UnitTypes m_Unit;
    int m_Amount;
};

// Linux XP2 RVA 0x2488a10
struct AdjustExtraUnitCopyTag : IModifierEffect {
    // Linux XP2 RVA 0x2431bb0 0x2431bd0
    virtual ~AdjustExtraUnitCopyTag() = default;

    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool Apply(CityReference);
    bool Remove(CityReference);
    bool Apply(PlayerReference);
    bool Remove(PlayerReference);
    [[nodiscard]] bool SupportsRemove() const override;
    // XP2 declaration 0x234bf40
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;

private:
    std::string m_Tag;
    int m_Amount;
};

// Linux XP2 RVA 0x2434410
struct GrantCityYieldUnitCreated : CityEffect {
    GrantCityYieldUnitCreated();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_UnitProductionPercent;
};

// Linux XP2 RVA 0x24343f0 0x24e39a0
struct GrantCityYieldBuildingCreated : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_BuildingProductionPercent;
    bool m_bIncludeWonder;
};

// Linux XP2 RVA 0x2434450 0x24e49c0
struct GrantFreeBuilding : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_Building;
    bool m_bIgnorePrereqs;
};

// Linux XP2 RVA 0x2434470 0x24e4f20
struct GrantFreeBuildingIgnore : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_Building;
};

// Linux XP2 RVA 0x2434490 0x24e5480
struct GrantFreeCheapestBuilding : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] static bool MatchesCivic(std::uint32_t candidate, std::uint32_t hash);
    [[nodiscard]] static bool MatchesTech(std::uint32_t candidate, std::uint32_t hash);

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431280 0x2472cf0
struct AdjustCityExtraDistricts : CityEffect {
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

// Linux XP2 RVA 0x2436390 0x2590c50
struct AdjustPlayerUnitProjectPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24325f0 0x24a2ce0
struct AdjustPlayerUnitWonderPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2433840 0x24cc0e0
struct AdjustValidFeaturesDistricts : CityEffect {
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
};

// Linux XP2 RVA 0x24378b0 0x25f1580
struct AdjustDistrictPrereq : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::CivicTypes m_eCivic;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TechTypes m_eTech;
};

// Linux XP2 RVA 0x2434b80 0x24f5670
struct PlayerAdjustEnvoysNonSpecialty : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2434bc0 0x24f6120
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
};

// Linux XP2 RVA 0x2434be0 0x24f6680
struct PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::DistrictTypes m_District;
};

// Linux XP2 RVA 0x2434c20 0x24f7130
struct PlayerAdjustSpecificDistrictGrantEnvoys : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::DistrictTypes m_District;
    int m_Amount;
};

// Linux XP2 RVA 0x2434ca0 0x24f86b0
struct PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::DistrictTypes m_DistrictType;
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassTypes;
    GameCore::UnitAbilityTypes m_UnitAbilityType;
};

// Linux XP2 RVA 0x2434cc0 0x24f8c10
struct PlayerDistrictCreateUnit : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::DistrictTypes m_DistrictType;
    GameCore::UnitTypes m_UnitType;
};

// Linux XP2 RVA 0x2434ce0 0x24f9160
struct PlayerDistrictCreateYield : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::DistrictTypes m_DistrictType;
    int m_Amount;
    bool m_YieldBasedOnAppeal;
    bool m_MustReplaceImprovement;
    GameCore::ImprovementTypes m_ImprovementType;
};

// Linux XP2 RVA 0x2436e10 0x25a24d0
struct PlayerUnitBuildDisabled : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitTypes m_UnitType;
};

// Linux XP2 RVA 0x2437d20 0x25fcf10
struct AdjustPlayerBuffUnitProductionYield : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::YieldTypes m_eProductionYield;
    int m_iAmount;
};

// Linux XP2 RVA 0x2437c80 0x25fb430
struct AdjustPlayerBanCityProduction : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ProjectTypes m_eProject;
    bool m_bDistrictBuildings;
};

// Linux XP2 RVA 0x2434770 0x24ec770
struct GrantProductionInCity : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
    bool m_KeepOverflow;
};

} // namespace GameEffects::Effects
