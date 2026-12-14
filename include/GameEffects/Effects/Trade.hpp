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
    bool intercontinental = false, domestic = false;
    bool origin = false, destination = false;
    bool affect_origin = false, affect_destination = false;
    Int improvement = -1, terrain = -1;
    Int radius_q8 = 0, route = -1;
    bool international_majors = false, international_minors = false;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431ca0
struct AdjustForbidLandRoute {
    bool domestic = false;
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248aa60
    static void Construct();
};

// Linux XP2 RVA 0x2432a90
struct AdjustTradeRouteCapacityOnMeeting {
    Simulation::TradeEffects::Int amount = 0;
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ada20
    static void Construct();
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

// Linux XP2 RVA 0x2431cc0
struct AdjustFreeCivicBoostFirstTradingPostEachCiv {
    Simulation::TradeEffects::Int amount = 0;
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248afc0
    static void Construct();
};

// Linux XP2 RVA 0x2431d00
struct AdjustFreeTechBoostFirstTradingPostEachCiv {
    Simulation::TradeEffects::Int amount = 0;
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248ba80
    static void Construct();
};

// Linux XP2 RVA 0x2432a70
struct AdjustTradeRouteCapacity {
    Simulation::TradeEffects::Int amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments&);
    bool Apply(GameCore::Player::Trade&, const GameCore::Trade::Manager&) const;
    bool Remove(GameCore::Player::Trade&, const GameCore::Trade::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ad4c0
    static void Construct();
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
struct AdjustCityStateTradeRouteDistrictYield {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2478f50
    static void Construct();
};

// Linux XP2 RVA 0x24314e0
struct AdjustCityStateTradeRouteFlatYield {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24794b0
    static void Construct();
};

// Linux XP2 RVA 0x2432ad0
struct AdjustTradeRouteYield {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ae510
    static void Construct();
};

// Linux XP2 RVA 0x2432af0
struct AdjustTradeRouteYieldForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aeac0
    static void Construct();
};

// Linux XP2 RVA 0x2432b10
struct AdjustTradeRouteYieldForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24af070
    static void Construct();
};

// Linux XP2 RVA 0x2432b50
struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24afbb0
    static void Construct();
};

// Linux XP2 RVA 0x2436450
struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2592d20
    static void Construct();
};

// Linux XP2 RVA 0x2432470
struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249eb10
    static void Construct();
};

// Linux XP2 RVA 0x2432490
struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249f0b0
    static void Construct();
};

// Linux XP2 RVA 0x24324b0
struct AdjustPlayerTradeRouteOriginYieldForAllyRoute {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249f650
    static void Construct();
};

// Linux XP2 RVA 0x24324d0
struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute {
    Simulation::TradeEffects::Int yield = -1, amount_q8 = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249fbf0
    static void Construct();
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
struct AdjustPlayerTradeRouteYieldPerPostInForeignCity {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a1760
    static void Construct();
};

// Linux XP2 RVA 0x2432590
struct AdjustPlayerTradeRouteYieldPerPostInOwnCity {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a1cc0
    static void Construct();
};

// Linux XP2 RVA 0x24322b0
struct AdjustPlayerProgressDiffTradeBonus {
    Simulation::TradeEffects::Int divisor = 0;
    bool Initialize(Simulation::TradeEffects::Int tech_civics_per_yield_q8);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249a880
    static void Construct();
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
struct AdjustPlayerTradeRouteYieldModifier {
    Simulation::TradeEffects::Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Simulation::TradeEffects::Arguments& args);
    bool Apply(GameCore::Player::Trade&) const;
    bool Remove(GameCore::Player::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25906f0
    static void Construct();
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
