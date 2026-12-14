#pragma once

#include "c6/trade.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustForbidLandRoute
public:
    // XP2 declaration 0x2431ca0
    virtual ~AdjustForbidLandRoute();  // virtual slot 0
    // XP2 declaration 0x248aa60
    AdjustForbidLandRoute();
    // XP2 declaration 0x234c500
    static const char * GetTypeName();
    // XP2 declaration 0x234c510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteCapacityOnMeeting {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;
};

struct AdjustTradeRouteWaterRange {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove() const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteWaterRange
public:
    // XP2 declaration 0x2432ab0
    virtual ~AdjustTradeRouteWaterRange();  // virtual slot 0
    // XP2 declaration 0x24adf80
    AdjustTradeRouteWaterRange();
    // XP2 declaration 0x23549a0
    static const char * GetTypeName();
    // XP2 declaration 0x23549b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFreeCivicBoostFirstTradingPostEachCiv {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv
public:
    // XP2 declaration 0x2431cc0
    virtual ~AdjustFreeCivicBoostFirstTradingPostEachCiv();  // virtual slot 0
    // XP2 declaration 0x248afc0
    AdjustFreeCivicBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x234c5f0
    static const char * GetTypeName();
    // XP2 declaration 0x234c600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFreeTechBoostFirstTradingPostEachCiv {
    Int amount = 0;
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv
public:
    // XP2 declaration 0x2431d00
    virtual ~AdjustFreeTechBoostFirstTradingPostEachCiv();  // virtual slot 0
    // XP2 declaration 0x248ba80
    AdjustFreeTechBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x234c7d0
    static const char * GetTypeName();
    // XP2 declaration 0x234c7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteCapacity {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const trade::Manager&) const;
    bool Remove(Player&, const trade::Manager&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteCapacity
public:
    // XP2 declaration 0x2432a70
    virtual ~AdjustTradeRouteCapacity();  // virtual slot 0
    // XP2 declaration 0x24ad4c0
    AdjustTradeRouteCapacity();
    // XP2 declaration 0x23547d0
    static const char * GetTypeName();
    // XP2 declaration 0x23547e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct TradeRouteDisable {
    bool majors = false, minors = false, domestic = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&, trade::Manager&) const;
    bool Remove(Player&, trade::Manager&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::TradeRouteDisable
public:
    // XP2 declaration 0x2438c60
    virtual ~TradeRouteDisable();  // virtual slot 0
    // XP2 declaration 0x2621740
    TradeRouteDisable();
    // XP2 declaration 0x23dd900
    static const char * GetTypeName();
    // XP2 declaration 0x23dd910
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantCityRoadToCapital {
    bool Apply(const found_city::Record&, trade::Manager&, builder::Routes&) const;
    bool Remove() const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityRoadToCapital
public:
    // XP2 declaration 0x24343b0
    virtual ~GrantCityRoadToCapital();  // virtual slot 0
    // XP2 declaration 0x24e2f00
    GrantCityRoadToCapital();
    // XP2 declaration 0x2369cb0
    static const char * GetTypeName();
    // XP2 declaration 0x2369cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantCityTradingPost {
    bool Apply(found_city::Record&, trade::Manager*) const;
    bool Remove() const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityTradingPost
public:
    // XP2 declaration 0x24343d0
    virtual ~GrantCityTradingPost();  // virtual slot 0
    // XP2 declaration 0x24e3440
    GrantCityTradingPost();
    // XP2 declaration 0x2369d60
    static const char * GetTypeName();
    // XP2 declaration 0x2369d70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantRouteInRadius {
    Int radius = 0, route = -1;
    bool Initialize(const Arguments&);
    bool Apply(const Map::Plot* center, builder::Routes&) const;
    bool Remove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRouteInRadius
public:
    // XP2 declaration 0x261fa80
    GrantRouteInRadius();
    // No separate body
    GrantRouteInRadius(const GameEffects::Effects::GrantRouteInRadius &);
    // No separate body
    GrantRouteInRadius(GameEffects::Effects::GrantRouteInRadius &&);
    // No separate body
    GameEffects::Effects::GrantRouteInRadius & operator=(const GameEffects::Effects::GrantRouteInRadius &);
    // No separate body
    GameEffects::Effects::GrantRouteInRadius & operator=(GameEffects::Effects::GrantRouteInRadius &&);
    // XP2 declaration 0x2438bc0
    virtual ~GrantRouteInRadius();  // virtual slot 0
    // XP2 declaration 0x23dd170
    static const char * GetTypeName();
    // XP2 declaration 0x23dd180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic
public:
    // XP2 declaration 0x2431520
    virtual ~AdjustCityTradeRouteYieldForDomestic();  // virtual slot 0
    // XP2 declaration 0x2479f70
    AdjustCityTradeRouteYieldForDomestic();
    // XP2 declaration 0x2348030
    static const char * GetTypeName();
    // XP2 declaration 0x2348040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldForInternational
public:
    // XP2 declaration 0x2431540
    virtual ~AdjustCityTradeRouteYieldForInternational();  // virtual slot 0
    // XP2 declaration 0x247a4d0
    AdjustCityTradeRouteYieldForInternational();
    // XP2 declaration 0x23481b0
    static const char * GetTypeName();
    // XP2 declaration 0x23481c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational
public:
    // XP2 declaration 0x2431560
    virtual ~AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational();  // virtual slot 0
    // XP2 declaration 0x247aa60
    AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational();
    // XP2 declaration 0x2348330
    static const char * GetTypeName();
    // XP2 declaration 0x2348340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic
public:
    // XP2 declaration 0x2431580
    virtual ~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic();  // virtual slot 0
    // XP2 declaration 0x247afd0
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic();
    // XP2 declaration 0x23484b0
    static const char * GetTypeName();
    // XP2 declaration 0x23484c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational
public:
    // XP2 declaration 0x24315a0
    virtual ~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational();  // virtual slot 0
    // XP2 declaration 0x247b530
    AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational();
    // XP2 declaration 0x2348630
    static const char * GetTypeName();
    // XP2 declaration 0x2348640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic
public:
    // XP2 declaration 0x24315c0
    virtual ~AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic();  // virtual slot 0
    // XP2 declaration 0x247ba90
    AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic();
    // XP2 declaration 0x23487b0
    static const char * GetTypeName();
    // XP2 declaration 0x23487c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational
public:
    // XP2 declaration 0x24315e0
    virtual ~AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational();  // virtual slot 0
    // XP2 declaration 0x247c020
    AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational();
    // XP2 declaration 0x2348930
    static const char * GetTypeName();
    // XP2 declaration 0x2348940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational
public:
    // XP2 declaration 0x2431600
    virtual ~AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational();  // virtual slot 0
    // XP2 declaration 0x247c5c0
    AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational();
    // XP2 declaration 0x2348ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2348ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational
public:
    // XP2 declaration 0x2431620
    virtual ~AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational();  // virtual slot 0
    // XP2 declaration 0x247cb60
    AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational();
    // XP2 declaration 0x2348c30
    static const char * GetTypeName();
    // XP2 declaration 0x2348c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldFromForeignTradeRoutesPassingThrough {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough
public:
    // XP2 declaration 0x2431690
    virtual ~AdjustCityYieldFromForeignTradeRoutesPassingThrough();  // virtual slot 0
    // XP2 declaration 0x247d6d0
    AdjustCityYieldFromForeignTradeRoutesPassingThrough();
    // XP2 declaration 0x2349050
    static const char * GetTypeName();
    // XP2 declaration 0x2349060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldPerMajorTradePartner {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerMajorTradePartner
public:
    // XP2 declaration 0x2431740
    virtual ~AdjustCityYieldPerMajorTradePartner();  // virtual slot 0
    // XP2 declaration 0x247ed20
    AdjustCityYieldPerMajorTradePartner();
    // XP2 declaration 0x23496b0
    static const char * GetTypeName();
    // XP2 declaration 0x23496c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldFromOthers {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldFromOthers
public:
    // XP2 declaration 0x2432b30
    virtual ~AdjustTradeRouteYieldFromOthers();  // virtual slot 0
    // XP2 declaration 0x24af610
    AdjustTradeRouteYieldFromOthers();
    // XP2 declaration 0x2354f60
    static const char * GetTypeName();
    // XP2 declaration 0x2354f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldToOthers {
    Int yield = -1, amount_q8 = 0;
    bool domestic = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldToOthers
public:
    // XP2 declaration 0x2436470
    virtual ~AdjustTradeRouteYieldToOthers();  // virtual slot 0
    // XP2 declaration 0x25932d0
    AdjustTradeRouteYieldToOthers();
    // XP2 declaration 0x23a8d40
    static const char * GetTypeName();
    // XP2 declaration 0x23a8d50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldChange {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Route&) const;
    bool Remove(Route&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldChange
public:
    // XP2 declaration 0x2436430
    virtual ~AdjustTradeRouteYieldChange();  // virtual slot 0
    // XP2 declaration 0x2592770
    AdjustTradeRouteYieldChange();
    // XP2 declaration 0x23a88e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a88f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityStateTradeRouteDistrictYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield
public:
    // XP2 declaration 0x24314c0
    virtual ~AdjustCityStateTradeRouteDistrictYield();  // virtual slot 0
    // XP2 declaration 0x2478f50
    AdjustCityStateTradeRouteDistrictYield();
    // XP2 declaration 0x2347c10
    static const char * GetTypeName();
    // XP2 declaration 0x2347c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityStateTradeRouteFlatYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStateTradeRouteFlatYield
public:
    // XP2 declaration 0x24314e0
    virtual ~AdjustCityStateTradeRouteFlatYield();  // virtual slot 0
    // XP2 declaration 0x24794b0
    AdjustCityStateTradeRouteFlatYield();
    // XP2 declaration 0x2347d90
    static const char * GetTypeName();
    // XP2 declaration 0x2347da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYield {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYield
public:
    // XP2 declaration 0x2432ad0
    virtual ~AdjustTradeRouteYield();  // virtual slot 0
    // XP2 declaration 0x24ae510
    AdjustTradeRouteYield();
    // XP2 declaration 0x2354a80
    static const char * GetTypeName();
    // XP2 declaration 0x2354a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldForDomestic
public:
    // XP2 declaration 0x2432af0
    virtual ~AdjustTradeRouteYieldForDomestic();  // virtual slot 0
    // XP2 declaration 0x24aeac0
    AdjustTradeRouteYieldForDomestic();
    // XP2 declaration 0x2354c00
    static const char * GetTypeName();
    // XP2 declaration 0x2354c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldForInternational {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldForInternational
public:
    // XP2 declaration 0x2432b10
    virtual ~AdjustTradeRouteYieldForInternational();  // virtual slot 0
    // XP2 declaration 0x24af070
    AdjustTradeRouteYieldForInternational();
    // XP2 declaration 0x2354db0
    static const char * GetTypeName();
    // XP2 declaration 0x2354dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic
public:
    // XP2 declaration 0x2432b50
    virtual ~AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic();  // virtual slot 0
    // XP2 declaration 0x24afbb0
    AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic();
    // XP2 declaration 0x23550e0
    static const char * GetTypeName();
    // XP2 declaration 0x23550f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational
public:
    // XP2 declaration 0x2436450
    virtual ~AdjustTradeRouteYieldPerSpecialtyDistrictForInternational();  // virtual slot 0
    // XP2 declaration 0x2592d20
    AdjustTradeRouteYieldPerSpecialtyDistrictForInternational();
    // XP2 declaration 0x23a8bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23a8bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute
public:
    // XP2 declaration 0x2432470
    virtual ~AdjustPlayerTradeRouteDestinationYieldForAllyRoute();  // virtual slot 0
    // XP2 declaration 0x249eb10
    AdjustPlayerTradeRouteDestinationYieldForAllyRoute();
    // XP2 declaration 0x2350df0
    static const char * GetTypeName();
    // XP2 declaration 0x2350e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute
public:
    // XP2 declaration 0x2432490
    virtual ~AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute();  // virtual slot 0
    // XP2 declaration 0x249f0b0
    AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute();
    // XP2 declaration 0x2350f70
    static const char * GetTypeName();
    // XP2 declaration 0x2350f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteOriginYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute
public:
    // XP2 declaration 0x24324b0
    virtual ~AdjustPlayerTradeRouteOriginYieldForAllyRoute();  // virtual slot 0
    // XP2 declaration 0x249f650
    AdjustPlayerTradeRouteOriginYieldForAllyRoute();
    // XP2 declaration 0x23510f0
    static const char * GetTypeName();
    // XP2 declaration 0x2351100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute
public:
    // XP2 declaration 0x24324d0
    virtual ~AdjustPlayerTradeRouteOriginYieldForSuzerainRoute();  // virtual slot 0
    // XP2 declaration 0x249fbf0
    AdjustPlayerTradeRouteOriginYieldForSuzerainRoute();
    // XP2 declaration 0x2351270
    static const char * GetTypeName();
    // XP2 declaration 0x2351280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerFollower {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower
public:
    // XP2 declaration 0x2432510
    virtual ~AdjustPlayerTradeRouteYieldPerFollower();  // virtual slot 0
    // XP2 declaration 0x24a06f0
    AdjustPlayerTradeRouteYieldPerFollower();
    // XP2 declaration 0x23514d0
    static const char * GetTypeName();
    // XP2 declaration 0x23514e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerPathTile {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile
public:
    // XP2 declaration 0x2432550
    virtual ~AdjustPlayerTradeRouteYieldPerPathTile();  // virtual slot 0
    // XP2 declaration 0x24a11f0
    AdjustPlayerTradeRouteYieldPerPathTile();
    // XP2 declaration 0x2351910
    static const char * GetTypeName();
    // XP2 declaration 0x2351920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerPostInForeignCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity
public:
    // XP2 declaration 0x2432570
    virtual ~AdjustPlayerTradeRouteYieldPerPostInForeignCity();  // virtual slot 0
    // XP2 declaration 0x24a1760
    AdjustPlayerTradeRouteYieldPerPostInForeignCity();
    // XP2 declaration 0x2351aa0
    static const char * GetTypeName();
    // XP2 declaration 0x2351ab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerPostInOwnCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity
public:
    // XP2 declaration 0x2432590
    virtual ~AdjustPlayerTradeRouteYieldPerPostInOwnCity();  // virtual slot 0
    // XP2 declaration 0x24a1cc0
    AdjustPlayerTradeRouteYieldPerPostInOwnCity();
    // XP2 declaration 0x2351c20
    static const char * GetTypeName();
    // XP2 declaration 0x2351c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerProgressDiffTradeBonus {
    Int divisor = 0;
    bool Initialize(Int tech_civics_per_yield_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus
public:
    // XP2 declaration 0x24322b0
    virtual ~AdjustPlayerProgressDiffTradeBonus();  // virtual slot 0
    // XP2 declaration 0x249a880
    AdjustPlayerProgressDiffTradeBonus();
    // XP2 declaration 0x234f9a0
    static const char * GetTypeName();
    // XP2 declaration 0x234f9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity
public:
    // XP2 declaration 0x2432170
    virtual ~AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity();  // virtual slot 0
    // XP2 declaration 0x24972c0
    AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity();
    // XP2 declaration 0x234efd0
    static const char * GetTypeName();
    // XP2 declaration 0x234efe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity
public:
    // XP2 declaration 0x2432530
    virtual ~AdjustPlayerTradeRouteYieldPerImprovementInTargetCity();  // virtual slot 0
    // XP2 declaration 0x24a0c60
    AdjustPlayerTradeRouteYieldPerImprovementInTargetCity();
    // XP2 declaration 0x2351660
    static const char * GetTypeName();
    // XP2 declaration 0x2351670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic
public:
    // XP2 declaration 0x2438140
    virtual ~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic();  // virtual slot 0
    // XP2 declaration 0x2607c80
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic();
    // XP2 declaration 0x23d5940
    static const char * GetTypeName();
    // XP2 declaration 0x23d5950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational
public:
    // XP2 declaration 0x2438160
    virtual ~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational();  // virtual slot 0
    // XP2 declaration 0x26081e0
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational();
    // XP2 declaration 0x23d5bf0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTradeRouteYieldModifier {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier
public:
    // XP2 declaration 0x2436370
    virtual ~AdjustPlayerTradeRouteYieldModifier();  // virtual slot 0
    // XP2 declaration 0x25906f0
    AdjustPlayerTradeRouteYieldModifier();
    // XP2 declaration 0x23a8000
    static const char * GetTypeName();
    // XP2 declaration 0x23a8010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerInternationalTradeRouteYieldModifier {
    std::vector<Int> yields{}, amounts_q8{};
    bool Initialize(const std::vector<Int>& definitions, const std::vector<Int>& values_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier
public:
    // XP2 declaration 0x2432120
    // XP2 declaration 0x2432150
    virtual ~AdjustPlayerInternationalTradeRouteYieldModifier();  // virtual slot 0
    // XP2 declaration 0x2496d20
    AdjustPlayerInternationalTradeRouteYieldModifier();
    // XP2 declaration 0x234ecb0
    static const char * GetTypeName();
    // XP2 declaration 0x234ecc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::trade_effects
