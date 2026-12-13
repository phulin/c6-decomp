#pragma once

#include "c6/trade.hpp"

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
};

struct AdjustCityTradeRouteYieldForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityYieldFromForeignTradeRoutesPassingThrough {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustCityYieldPerMajorTradePartner {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustTradeRouteYieldFromOthers {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustTradeRouteYieldToOthers {
    Int yield = -1, amount_q8 = 0;
    bool domestic = false;
    bool Initialize(const Arguments& args);
    bool Apply(CityTrade&) const;
    bool Remove(CityTrade&) const;
};

struct AdjustTradeRouteYieldChange {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Route&) const;
    bool Remove(Route&) const;
};

struct AdjustCityStateTradeRouteDistrictYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustCityStateTradeRouteFlatYield {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustTradeRouteYield {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustTradeRouteYieldForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustTradeRouteYieldForInternational {
    Int yield = -1, amount_q8 = 0;
    bool intercontinental = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustTradeRouteYieldPerSpecialtyDistrictForInternational {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteDestinationYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteOriginYieldForAllyRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteOriginYieldForSuzerainRoute {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerFollower {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerPathTile {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerPostInForeignCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerPostInOwnCity {
    Int yield = -1, amount = 0;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerProgressDiffTradeBonus {
    Int divisor = 0;
    bool Initialize(Int tech_civics_per_yield_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerImprovementInTargetCity {
    Int yield = -1, amount = 0, improvement = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational {
    Int yield = -1, amount = 0, terrain = -1;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTradeRouteYieldModifier {
    Int yield = -1, amount = 0;
    bool origin = false, destination = false;
    bool Initialize(const Arguments& args);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerInternationalTradeRouteYieldModifier {
    std::vector<Int> yields{}, amounts_q8{};
    bool Initialize(const std::vector<Int>& definitions, const std::vector<Int>& values_q8);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

} // namespace c6::trade_effects
