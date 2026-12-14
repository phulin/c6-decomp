#pragma once

#include "xp2/types.hpp"

#include "c6/trade/trade.hpp"

namespace c6::modifiers { class ArgumentProcessor; }
namespace c6::builder { struct Routes; }
namespace c6::found_city { struct Record; }
namespace c6::trade_effects {

using trade::CityTrade;
using trade::Int;
using trade::Player;
using trade::Route;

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

struct AdjustForbidLandRoute {
    bool domestic = false;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ca0
    void Destruct();
    // XP2 declaration 0x248aa60
    static void Construct();
};

struct AdjustTradeRouteCapacityOnMeeting {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432a90
    void Destruct();
    // XP2 declaration 0x24ada20
    static void Construct();
};

struct AdjustTradeRouteWaterRange {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ab0
    void Destruct();
    // XP2 declaration 0x24adf80
    static void Construct();
};

struct AdjustFreeCivicBoostFirstTradingPostEachCiv {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431cc0
    void Destruct();
    // XP2 declaration 0x248afc0
    static void Construct();
};

struct AdjustFreeTechBoostFirstTradingPostEachCiv {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d00
    void Destruct();
    // XP2 declaration 0x248ba80
    static void Construct();
};

struct AdjustTradeRouteCapacity {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const trade::Manager&) const;
    bool Remove(Player&, const trade::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432a70
    void Destruct();
    // XP2 declaration 0x24ad4c0
    static void Construct();
};

struct TradeRouteDisable {
    bool majors = false, minors = false, domestic = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&, trade::Manager&) const;
    bool Remove(Player&, trade::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c60
    void Destruct();
    // XP2 declaration 0x2621740
    static void Construct();
};

struct GrantCityRoadToCapital {
    bool Apply(const found_city::Record&, trade::Manager&, builder::Routes&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343b0
    void Destruct();
    // XP2 declaration 0x24e2f00
    static void Construct();
};

struct GrantCityTradingPost {
    bool Apply(found_city::Record&, trade::Manager*) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24343d0
    void Destruct();
    // XP2 declaration 0x24e3440
    static void Construct();
};

struct GrantRouteInRadius {
    Int radius = 0, route = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Map::Plot* center, builder::Routes&) const;
    bool Remove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438bc0
    void Destruct();
    // XP2 declaration 0x261fa80
    static void Construct();
};

struct AdjustCityTradeRouteYieldForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431520
    void Destruct();
    // XP2 declaration 0x2479f70
    static void Construct();
};

struct AdjustCityTradeRouteYieldForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431540
    void Destruct();
    // XP2 declaration 0x247a4d0
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431560
    void Destruct();
    // XP2 declaration 0x247aa60
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431580
    void Destruct();
    // XP2 declaration 0x247afd0
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315a0
    void Destruct();
    // XP2 declaration 0x247b530
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315c0
    void Destruct();
    // XP2 declaration 0x247ba90
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24315e0
    void Destruct();
    // XP2 declaration 0x247c020
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431600
    void Destruct();
    // XP2 declaration 0x247c5c0
    static void Construct();
};

struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431620
    void Destruct();
    // XP2 declaration 0x247cb60
    static void Construct();
};

struct AdjustCityYieldFromForeignTradeRoutesPassingThrough {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431690
    void Destruct();
    // XP2 declaration 0x247d6d0
    static void Construct();
};

struct AdjustCityYieldPerMajorTradePartner {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431740
    void Destruct();
    // XP2 declaration 0x247ed20
    static void Construct();
};

struct AdjustTradeRouteYieldFromOthers {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b30
    void Destruct();
    // XP2 declaration 0x24af610
    static void Construct();
};

struct AdjustTradeRouteYieldToOthers {
    Int yield = -1, amount_q8 = 0;
    bool domestic = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436470
    void Destruct();
    // XP2 declaration 0x25932d0
    static void Construct();
};

struct AdjustTradeRouteYieldChange {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Route&) const;
    bool Remove(Route&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436430
    void Destruct();
    // XP2 declaration 0x2592770
    static void Construct();
};

struct AdjustCityStateTradeRouteDistrictYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24314c0
    void Destruct();
    // XP2 declaration 0x2478f50
    static void Construct();
};

struct AdjustCityStateTradeRouteFlatYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24314e0
    void Destruct();
    // XP2 declaration 0x24794b0
    static void Construct();
};

struct AdjustTradeRouteYield {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ad0
    void Destruct();
    // XP2 declaration 0x24ae510
    static void Construct();
};

struct AdjustTradeRouteYieldForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432af0
    void Destruct();
    // XP2 declaration 0x24aeac0
    static void Construct();
};

struct AdjustTradeRouteYieldForInternational {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b10
    void Destruct();
    // XP2 declaration 0x24af070
    static void Construct();
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b50
    void Destruct();
    // XP2 declaration 0x24afbb0
    static void Construct();
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436450
    void Destruct();
    // XP2 declaration 0x2592d20
    static void Construct();
};

struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432470
    void Destruct();
    // XP2 declaration 0x249eb10
    static void Construct();
};

struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432490
    void Destruct();
    // XP2 declaration 0x249f0b0
    static void Construct();
};

struct AdjustPlayerTradeRouteOriginYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324b0
    void Destruct();
    // XP2 declaration 0x249f650
    static void Construct();
};

struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324d0
    void Destruct();
    // XP2 declaration 0x249fbf0
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerFollower {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432510
    void Destruct();
    // XP2 declaration 0x24a06f0
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerPathTile {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432550
    void Destruct();
    // XP2 declaration 0x24a11f0
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerPostInForeignCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432570
    void Destruct();
    // XP2 declaration 0x24a1760
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerPostInOwnCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432590
    void Destruct();
    // XP2 declaration 0x24a1cc0
    static void Construct();
};

struct AdjustPlayerProgressDiffTradeBonus {
    Int divisor = 0;
    bool Initialize(Int tech_civics_per_yield_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24322b0
    void Destruct();
    // XP2 declaration 0x249a880
    static void Construct();
};

struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432170
    void Destruct();
    // XP2 declaration 0x24972c0
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432530
    void Destruct();
    // XP2 declaration 0x24a0c60
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438140
    void Destruct();
    // XP2 declaration 0x2607c80
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438160
    void Destruct();
    // XP2 declaration 0x26081e0
    static void Construct();
};

struct AdjustPlayerTradeRouteYieldModifier {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436370
    void Destruct();
    // XP2 declaration 0x25906f0
    static void Construct();
};

struct AdjustPlayerInternationalTradeRouteYieldModifier {
    std::vector<Int> yields{}, amounts_q8{};
    bool Initialize(const std::vector<Int>& definitions, const std::vector<Int>& values_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432120
    // XP2 declaration 0x2432150
    void Destruct();
    // XP2 declaration 0x2496d20
    static void Construct();
};

} // namespace c6::trade_effects
