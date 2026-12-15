#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "Types/Vector.hpp"

#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431ca0 0x248aa60
struct AdjustForbidLandRoute : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_Domestic;
};

// Linux XP2 RVA 0x2432a90 0x24ada20
struct AdjustTradeRouteCapacityOnMeeting : PlayerEffect {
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

// Linux XP2 RVA 0x2432ab0
struct AdjustTradeRouteWaterRange : PlayerEffect {
    // Linux XP2 RVA 0x24adf80
    AdjustTradeRouteWaterRange() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431cc0 0x248afc0
struct AdjustFreeCivicBoostFirstTradingPostEachCiv : PlayerEffect {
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

// Linux XP2 RVA 0x2431d00 0x248ba80
struct AdjustFreeTechBoostFirstTradingPostEachCiv : PlayerEffect {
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

// Linux XP2 RVA 0x2432a70 0x24ad4c0
struct AdjustTradeRouteCapacity : PlayerEffect {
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

// Linux XP2 RVA 0x2438c60
struct TradeRouteDisable : PlayerEffect {
    // Linux XP2 RVA 0x2621740
    TradeRouteDisable() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_DisableInternationalMajor;
    bool m_DisableInternationalMinor;
    bool m_DisableDomestic;
};

// Linux XP2 RVA 0x24343b0
struct GrantCityRoadToCapital : CityEffect {
    // Linux XP2 RVA 0x24e2f00
    GrantCityRoadToCapital() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;
};

// Linux XP2 RVA 0x24343d0
struct GrantCityTradingPost : CityEffect {
    // Linux XP2 RVA 0x24e3440
    GrantCityTradingPost() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    [[nodiscard]] bool SupportsRemove() const override;
};

// Linux XP2 RVA 0x2438bc0
struct GrantRouteInRadius : BaseEffect {
    // Linux XP2 RVA 0x261fa80
    GrantRouteInRadius() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    int m_iRadius;
    GameCore::RouteTypes m_eRoute;
};

// Linux XP2 RVA 0x2431520
struct AdjustCityTradeRouteYieldForDomestic : CityEffect {
    // Linux XP2 RVA 0x2479f70
    AdjustCityTradeRouteYieldForDomestic() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431540
struct AdjustCityTradeRouteYieldForInternational : CityEffect {
    // Linux XP2 RVA 0x247a4d0
    AdjustCityTradeRouteYieldForInternational() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x2431560
struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational : CityEffect {
    // Linux XP2 RVA 0x247aa60
    AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431580
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic : CityEffect {
    // Linux XP2 RVA 0x247afd0
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x24315a0
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational : CityEffect {
    // Linux XP2 RVA 0x247b530
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x24315c0
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic : CityEffect {
    // Linux XP2 RVA 0x247ba90
    AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
};

// Linux XP2 RVA 0x24315e0
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational : CityEffect {
    // Linux XP2 RVA 0x247c020
    AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431600
struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational : CityEffect {
    // Linux XP2 RVA 0x247c5c0
    AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431620
struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational : CityEffect {
    // Linux XP2 RVA 0x247cb60
    AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2431690
struct AdjustCityYieldFromForeignTradeRoutesPassingThrough : CityEffect {
    // Linux XP2 RVA 0x247d6d0
    AdjustCityYieldFromForeignTradeRoutesPassingThrough() = default;
    using CityEffect::Apply;
    using CityEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
    GameCore::YieldTypes m_eYield;
};

// Linux XP2 RVA 0x2431740
struct AdjustCityYieldPerMajorTradePartner : CityEffect {
    // Linux XP2 RVA 0x247ed20
    AdjustCityYieldPerMajorTradePartner() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2432b30
struct AdjustTradeRouteYieldFromOthers : CityEffect {
    // Linux XP2 RVA 0x24af610
    AdjustTradeRouteYieldFromOthers() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2436470
struct AdjustTradeRouteYieldToOthers : CityEffect {
    // Linux XP2 RVA 0x25932d0
    AdjustTradeRouteYieldToOthers() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
    bool m_bDomestic;
};

// Linux XP2 RVA 0x2436430
struct AdjustTradeRouteYieldChange : TradeRouteEffect {
    // Linux XP2 RVA 0x2592770
    AdjustTradeRouteYieldChange() = default;
    using TradeRouteEffect::Apply;
    using TradeRouteEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(GameCore::Trade::Route&) override;
    bool Remove(GameCore::Trade::Route&) override;

private:
    bool m_AffectOrigin;
    bool m_AffectDestination;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x24314c0
struct AdjustCityStateTradeRouteDistrictYield : PlayerEffect {
    // Linux XP2 RVA 0x2478f50
    AdjustCityStateTradeRouteDistrictYield() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
};

// Linux XP2 RVA 0x24314e0
struct AdjustCityStateTradeRouteFlatYield : PlayerEffect {
    // Linux XP2 RVA 0x24794b0
    AdjustCityStateTradeRouteFlatYield() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2432ad0
struct AdjustTradeRouteYield : PlayerEffect {
    // Linux XP2 RVA 0x24ae510
    AdjustTradeRouteYield() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2432af0
struct AdjustTradeRouteYieldForDomestic : PlayerEffect {
    // Linux XP2 RVA 0x24aeac0
    AdjustTradeRouteYieldForDomestic() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
    bool m_Intercontinental;
};

// Linux XP2 RVA 0x2432b10
struct AdjustTradeRouteYieldForInternational : PlayerEffect {
    // Linux XP2 RVA 0x24af070
    AdjustTradeRouteYieldForInternational() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
    bool m_Intercontinental;
};

// Linux XP2 RVA 0x2432b50
struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic : PlayerEffect {
    // Linux XP2 RVA 0x24afbb0
    AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2436450
struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational : PlayerEffect {
    // Linux XP2 RVA 0x2592d20
    AdjustTradeRouteYieldPerSpecialtyDistrictForInternational() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2432470
struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute : PlayerEffect {
    // Linux XP2 RVA 0x249eb10
    AdjustPlayerTradeRouteDestinationYieldForAllyRoute() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2432490
struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute : PlayerEffect {
    // Linux XP2 RVA 0x249f0b0
    AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24324b0
struct AdjustPlayerTradeRouteOriginYieldForAllyRoute : PlayerEffect {
    // Linux XP2 RVA 0x249f650
    AdjustPlayerTradeRouteOriginYieldForAllyRoute() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24324d0
struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute : PlayerEffect {
    // Linux XP2 RVA 0x249fbf0
    AdjustPlayerTradeRouteOriginYieldForSuzerainRoute() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x2432510
struct AdjustPlayerTradeRouteYieldPerFollower : PlayerEffect {
    // Linux XP2 RVA 0x24a06f0
    AdjustPlayerTradeRouteYieldPerFollower() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2432550
struct AdjustPlayerTradeRouteYieldPerPathTile : PlayerEffect {
    // Linux XP2 RVA 0x24a11f0
    AdjustPlayerTradeRouteYieldPerPathTile() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2432570
struct AdjustPlayerTradeRouteYieldPerPostInForeignCity : PlayerEffect {
    // Linux XP2 RVA 0x24a1760
    AdjustPlayerTradeRouteYieldPerPostInForeignCity() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2432590
struct AdjustPlayerTradeRouteYieldPerPostInOwnCity : PlayerEffect {
    // Linux XP2 RVA 0x24a1cc0
    AdjustPlayerTradeRouteYieldPerPostInOwnCity() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x24322b0 0x249a880
struct AdjustPlayerProgressDiffTradeBonus : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iTechCivicsPerYield;
};

// Linux XP2 RVA 0x2432170
struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity : PlayerEffect {
    // Linux XP2 RVA 0x24972c0
    AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
    GameCore::ImprovementTypes m_ImprovementType;
};

// Linux XP2 RVA 0x2432530
struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity : PlayerEffect {
    // Linux XP2 RVA 0x24a0c60
    AdjustPlayerTradeRouteYieldPerImprovementInTargetCity() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
    GameCore::ImprovementTypes m_ImprovementType;
};

// Linux XP2 RVA 0x2438140
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic : PlayerEffect {
    // Linux XP2 RVA 0x2607c80
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
    GameCore::TerrainTypes m_TerrainType;
};

// Linux XP2 RVA 0x2438160
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational : PlayerEffect {
    // Linux XP2 RVA 0x26081e0
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
    GameCore::TerrainTypes m_TerrainType;
};

// Linux XP2 RVA 0x2436370
struct AdjustPlayerTradeRouteYieldModifier : PlayerEffect {
    // Linux XP2 RVA 0x25906f0
    AdjustPlayerTradeRouteYieldModifier() = default;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
};

// Linux XP2 RVA 0x2432120 0x2432150
struct AdjustPlayerInternationalTradeRouteYieldModifier : PlayerEffect {
    AdjustPlayerInternationalTradeRouteYieldModifier();
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0>> m_Yields;
    Types::Vector<GameCore::FixedPoint, Types::LinearAlloc::Default<1, 0>> m_Amounts;
};

} // namespace GameEffects::Effects
