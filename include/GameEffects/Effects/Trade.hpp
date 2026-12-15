#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "Types/Vector.hpp"

#include "GameCore/Player/Trade.hpp"

namespace GameEffects { class ArgumentProcessor; }
namespace GameCore::Map::Route { struct Builder; }
namespace GameCore::City { struct Instance; }

namespace Simulation::TradeEffects {

using Trade::Int;

// Resolved argument values. A missing definition has index -1.
struct Arguments {
    Int yield = -1, amount_q8 = 0;
    bool domestic = false;
    bool origin = false, destination = false;
    bool affect_origin = false, affect_destination = false;
    Int improvement = -1, terrain = -1;
    Int radius_q8 = 0, route = -1;
    bool international_majors = false, international_minors = false;
};

}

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
struct AdjustTradeRouteWaterRange {
    Simulation::TradeEffects::Int amount = 0;
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24adf80
    static void Construct();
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
struct TradeRouteDisable {
    bool majors = false, minors = false, domestic = false;
    bool Initialize(const Simulation::TradeEffects::Arguments&);
    bool Apply(GameCore::Player::Trade&, GameCore::Trade::Manager&) const;
    bool Remove(GameCore::Player::Trade&, GameCore::Trade::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2621740
    static void Construct();
};

// Linux XP2 RVA 0x24343b0
struct GrantCityRoadToCapital {
    bool Apply(const GameCore::City::Instance&, GameCore::Trade::Manager&, GameCore::Map::Route::Builder&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e2f00
    static void Construct();
};

// Linux XP2 RVA 0x24343d0
struct GrantCityTradingPost {
    bool Apply(GameCore::City::Instance&, GameCore::Trade::Manager*) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e3440
    static void Construct();
};

// Linux XP2 RVA 0x2438bc0
struct GrantRouteInRadius {
    Simulation::TradeEffects::Int radius = 0, route = -1;
    bool Initialize(const Simulation::TradeEffects::Arguments&);
    bool Apply(const GameCore::Map::IInstance::Plot* center, GameCore::Map::Route::Builder&) const;
    bool Remove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261fa80
    static void Construct();
};

// Linux XP2 RVA 0x2431520
struct AdjustCityTradeRouteYieldForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2479f70
    static void Construct();
};

// Linux XP2 RVA 0x2431540
struct AdjustCityTradeRouteYieldForInternational {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247a4d0
    static void Construct();
};

// Linux XP2 RVA 0x2431560
struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247aa60
    static void Construct();
};

// Linux XP2 RVA 0x2431580
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247afd0
    static void Construct();
};

// Linux XP2 RVA 0x24315a0
struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247b530
    static void Construct();
};

// Linux XP2 RVA 0x24315c0
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247ba90
    static void Construct();
};

// Linux XP2 RVA 0x24315e0
struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247c020
    static void Construct();
};

// Linux XP2 RVA 0x2431600
struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247c5c0
    static void Construct();
};

// Linux XP2 RVA 0x2431620
struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247cb60
    static void Construct();
};

// Linux XP2 RVA 0x2431690
struct AdjustCityYieldFromForeignTradeRoutesPassingThrough {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247d6d0
    static void Construct();
};

// Linux XP2 RVA 0x2431740
struct AdjustCityYieldPerMajorTradePartner {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247ed20
    static void Construct();
};

// Linux XP2 RVA 0x2432b30
struct AdjustTradeRouteYieldFromOthers {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24af610
    static void Construct();
};

// Linux XP2 RVA 0x2436470
struct AdjustTradeRouteYieldToOthers {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool domestic = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::City::Trade&) const;
    bool Remove(GameCore::City::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25932d0
    static void Construct();
};

// Linux XP2 RVA 0x2436430
struct AdjustTradeRouteYieldChange {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Trade::Route&) const;
    bool Remove(GameCore::Trade::Route&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2592770
    static void Construct();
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
struct AdjustPlayerTradeRouteYieldPerFollower {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a06f0
    static void Construct();
};

// Linux XP2 RVA 0x2432550
struct AdjustPlayerTradeRouteYieldPerPathTile {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a11f0
    static void Construct();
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
struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity {
    Simulation::TradeEffects::Int yield = -1, amount = 0, improvement = -1;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24972c0
    static void Construct();
};

// Linux XP2 RVA 0x2432530
struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity {
    Simulation::TradeEffects::Int yield = -1, amount = 0, improvement = -1;
    bool origin = false, destination = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a0c60
    static void Construct();
};

// Linux XP2 RVA 0x2438140
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2607c80
    static void Construct();
};

// Linux XP2 RVA 0x2438160
struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational {
    Simulation::TradeEffects::Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26081e0
    static void Construct();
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
