#include "c6/trade_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/builder_operations.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/modifier_arguments.hpp"

#include <algorithm>

namespace c6::trade_effects {
namespace {
using player_effects::AsInt;

Int whole(Int amount) {
    return static_cast<Int>(static_cast<std::uint32_t>(amount) << 8);
}

Int negative(Int amount) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

// Linux XP2 RVA 0x234c520
bool AdjustForbidLandRoute::Initialize(const modifiers::ArgumentProcessor& args) {
    domestic = args.GetBooleanValue("Domestic", false);
    return true;
}

// Linux XP2 RVA 0x234c580
bool AdjustForbidLandRoute::Apply(Player& player) const {
    if (domestic) player.AddForbidLandRouteDomestic();
    else player.AddForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5b0
bool AdjustForbidLandRoute::Remove(Player& player) const {
    if (domestic) player.RemoveForbidLandRouteDomestic();
    else player.RemoveForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5e0
bool AdjustForbidLandRoute::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23548d0
bool AdjustTradeRouteCapacityOnMeeting::Initialize(const modifiers::ArgumentProcessor& args) {
    amount = AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354950
bool AdjustTradeRouteCapacityOnMeeting::Apply(Player& player) const {
    player.ChangeTradeRouteCapacityIncreaseOnMeeting(amount);
    return true;
}

// Linux XP2 RVA 0x2354970
bool AdjustTradeRouteCapacityOnMeeting::Remove(Player& player) const {
    player.ChangeTradeRouteCapacityIncreaseOnMeeting(negative(amount));
    return true;
}

// Linux XP2 RVA 0x2354990
bool AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23549c0
bool AdjustTradeRouteWaterRange::Initialize(const modifiers::ArgumentProcessor& args) {
    amount = AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354a40
bool AdjustTradeRouteWaterRange::Apply(Player& player) const {
    player.ChangeExtraWaterRangeRefuel(amount);
    return true;
}

// Linux XP2 RVA 0x2354a60
bool AdjustTradeRouteWaterRange::Remove() const {
    return false;
}

// Linux XP2 RVA 0x2354a70
bool AdjustTradeRouteWaterRange::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234c610
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Initialize(const modifiers::ArgumentProcessor& args) {
    amount = AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c690
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Apply(Player& player) const {
    player.ChangeFreeCivicBoostFirstTradingPostEachCiv(amount);
    return true;
}

// Linux XP2 RVA 0x234c6b0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Remove(Player& player) const {
    player.ChangeFreeCivicBoostFirstTradingPostEachCiv(negative(amount));
    return true;
}

// Linux XP2 RVA 0x234c6d0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x234c7f0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(const modifiers::ArgumentProcessor& args) {
    amount = AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c870
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Apply(Player& player) const {
    player.ChangeFreeTechBoostFirstTradingPostEachCiv(amount);
    return true;
}

// Linux XP2 RVA 0x234c890
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Remove(Player& player) const {
    player.ChangeFreeTechBoostFirstTradingPostEachCiv(negative(amount));
    return true;
}

// Linux XP2 RVA 0x234c8b0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23547f0
bool AdjustTradeRouteCapacity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2354870
bool AdjustTradeRouteCapacity::Apply(Player& player, const trade::Manager& game) const {
    player.ChangeCapacity(game, amount);
    return true;
}

// Linux XP2 RVA 0x2354890
bool AdjustTradeRouteCapacity::Remove(Player& player, const trade::Manager& game) const {
    player.ChangeCapacity(game, negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dd920
bool TradeRouteDisable::Initialize(const Arguments& args) {
    majors = args.international_majors;
    minors = args.international_minors;
    domestic = args.domestic;
    return true;
}

// Linux XP2 RVA 0x23dd9e0
bool TradeRouteDisable::Apply(Player& player, trade::Manager& game) const {
    if (majors) player.ChangeInternationalMajorsTradeDisabledCount(game, 1);
    if (minors) player.ChangeInternationalMinorsTradeDisabledCount(game, 1);
    if (domestic) player.ChangeDomesticTradeDisabledCount(game, 1);
    return true;
}

// Linux XP2 RVA 0x23dda50
bool TradeRouteDisable::Remove(Player& player, trade::Manager& game) const {
    if (majors) player.ChangeInternationalMajorsTradeDisabledCount(game, -1);
    if (minors) player.ChangeInternationalMinorsTradeDisabledCount(game, -1);
    if (domestic) player.ChangeDomesticTradeDisabledCount(game, -1);
    return true;
}

// Linux XP2 RVA 0x2369cd0
bool GrantCityRoadToCapital::Apply(const found_city::Record& city, trade::Manager& trade,
                                   builder::Routes& routes) const {
    const auto& world = routes.map.build.game;
    const auto& game = world.grants.game;
    const auto owner = city.GetOwner();
    if (!game.map) return false;
    for (const auto id : game.players.at(owner).city_order) {
        const auto& candidate = world.players.at(owner).cities.at(id);
        if (!candidate.IsCapital()) continue;
        routes.PlaceRouteForPlayer(trade, &city.trade, &candidate.trade, city.GetOwner());
        break;
    }
    return false;
}

// Linux XP2 RVA 0x2369d40
bool GrantCityRoadToCapital::Remove() const { return false; }

// Linux XP2 RVA 0x2369d50
bool GrantCityRoadToCapital::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2369d80
bool GrantCityTradingPost::Apply(found_city::Record& city, trade::Manager* game) const {
    city.trade.SetHasConstructedTradingPost(city.GetOwner(), true, game);
    return false;
}

// Linux XP2 RVA 0x2369dc0
bool GrantCityTradingPost::Remove() const { return false; }

// Linux XP2 RVA 0x2369dd0
bool GrantCityTradingPost::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23dd190
bool GrantRouteInRadius::Initialize(const Arguments& args) {
    radius = AsInt(args.radius_q8);
    route = args.route;
    return true;
}

// Linux XP2 RVA 0x23dd250
bool GrantRouteInRadius::Apply(const Map::Plot* center, builder::Routes& routes) const {
    if (static_cast<unsigned>(route) >= routes.definitions.size()) return true;
    const Int value = routes.definitions[route].GetPlacementValue();
    if (!center) return true;
    auto& build = routes.map.build;
    const auto& rules = build.yields;
    for (Int dr = -radius; dr <= radius; ++dr) {
        for (Int dq = -radius; dq <= radius; ++dq) {
            const auto* plot = rules.map.GetPlotFromDeltaWithRangeCheck(center->location, dq, dr, radius);
            if (!plot) continue;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.impassable) continue;
            if (tile.IsWater(rules.defs)) {
                const auto& city = build.game.plots.at(plot->index);
                if (!city.HasCityAttributes() || !city.AreAllDomainsValid(4)) continue;
            }
            const auto old = routes.map.routes.at(plot->index).GetRouteType();
            if (old != -1 && routes.definitions.at(old).GetPlacementValue() >= value) continue;
            routes.SetRouteType(plot, route, rules.plots.at(center->index).GetOwner());
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dd450
bool GrantRouteInRadius::Remove() const { return false; }

// Linux XP2 RVA 0x2348050
bool AdjustCityTradeRouteYieldForDomestic::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348110
bool AdjustCityTradeRouteYieldForDomestic::Apply(CityTrade& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2348160
bool AdjustCityTradeRouteYieldForDomestic::Remove(CityTrade& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23481d0
bool AdjustCityTradeRouteYieldForInternational::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348290
bool AdjustCityTradeRouteYieldForInternational::Apply(CityTrade& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23482e0
bool AdjustCityTradeRouteYieldForInternational::Remove(CityTrade& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2348350
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348410
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Apply(CityTrade& target) const {
    target.ChangeYieldPerDestinationLuxuryResourceForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2348460
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Remove(CityTrade& target) const {
    target.ChangeYieldPerDestinationLuxuryResourceForInternational(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23484d0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348590
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Apply(CityTrade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForDomestic(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23485e0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Remove(CityTrade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForDomestic(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2348650
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348710
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Apply(CityTrade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForInternational(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2348760
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Remove(CityTrade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForInternational(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23487d0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348890
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Apply(CityTrade& target) const {
    target.ChangeYieldPerLocalBonusResourceForDomestic(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23488e0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Remove(CityTrade& target) const {
    target.ChangeYieldPerLocalBonusResourceForDomestic(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2348950
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348a10
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Apply(CityTrade& target) const {
    target.ChangeYieldPerLocalBonusResourceForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2348a60
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Remove(CityTrade& target) const {
    target.ChangeYieldPerLocalBonusResourceForInternational(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348ad0
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348b90
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Apply(CityTrade& target) const {
    target.ChangeYieldPerLocalLuxuryResourceForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2348be0
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Remove(CityTrade& target) const {
    target.ChangeYieldPerLocalLuxuryResourceForInternational(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348c50
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348d10
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Apply(CityTrade& target) const {
    target.ChangeYieldPerLocalStrategicResourceForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2348d60
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Remove(CityTrade& target) const {
    target.ChangeYieldPerLocalStrategicResourceForInternational(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2349070
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349130
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Apply(CityTrade& target) const {
    target.ChangeYieldFromForeignRoutesPassingThrough(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2349180
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Remove(CityTrade& target) const {
    target.ChangeYieldFromForeignRoutesPassingThrough(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23496d0
bool AdjustCityYieldPerMajorTradePartner::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349790
bool AdjustCityYieldPerMajorTradePartner::Apply(CityTrade& target) const {
    target.ChangeYieldPerMajorTradePartner(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x23497e0
bool AdjustCityYieldPerMajorTradePartner::Remove(CityTrade& target) const {
    target.ChangeYieldPerMajorTradePartner(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2354f80
bool AdjustTradeRouteYieldFromOthers::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2355040
bool AdjustTradeRouteYieldFromOthers::Apply(CityTrade& target) const {
    target.ChangeFlatYieldBonusFromOthers(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2355090
bool AdjustTradeRouteYieldFromOthers::Remove(CityTrade& target) const {
    target.ChangeFlatYieldBonusFromOthers(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a8d60
bool AdjustTradeRouteYieldToOthers::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    domestic = args.domestic;
    return true;
}

// Linux XP2 RVA 0x23a8e50
bool AdjustTradeRouteYieldToOthers::Apply(CityTrade& target) const {
    if (domestic) target.ChangeFlatYieldBonusToOthersForDomestic(yield, amount_q8);
    else target.ChangeFlatYieldBonusToOthers(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23a8ec0
bool AdjustTradeRouteYieldToOthers::Remove(CityTrade& target) const {
    if (domestic) target.ChangeFlatYieldBonusToOthersForDomestic(yield, negative(amount_q8));
    else target.ChangeFlatYieldBonusToOthers(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a89b0
bool AdjustTradeRouteYieldChange::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    destination = args.affect_destination;
    origin = args.affect_origin;
    yield = args.yield;
    return yield != -1 && (destination || origin);
}

// Linux XP2 RVA 0x23a8ae0
bool AdjustTradeRouteYieldChange::Apply(Route& target) const {
    if (origin) target.AdjustOriginYieldAmount(yield, whole(amount));
    if (destination) target.AdjustDestinationYieldAmount(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23a8b50
bool AdjustTradeRouteYieldChange::Remove(Route& target) const {
    if (origin) target.AdjustOriginYieldAmount(yield, whole(-amount));
    if (destination) target.AdjustDestinationYieldAmount(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2347c30
bool AdjustCityStateTradeRouteDistrictYield::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2347cf0
bool AdjustCityStateTradeRouteDistrictYield::Apply(Player& target) const {
    target.ChangeCityStateDistrictTradeRouteBonus(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2347d40
bool AdjustCityStateTradeRouteDistrictYield::Remove(Player& target) const {
    target.ChangeCityStateDistrictTradeRouteBonus(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2347db0
bool AdjustCityStateTradeRouteFlatYield::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2347e70
bool AdjustCityStateTradeRouteFlatYield::Apply(Player& target) const {
    target.ChangeFlatYieldBonusForCityState(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2347ec0
bool AdjustCityStateTradeRouteFlatYield::Remove(Player& target) const {
    target.ChangeFlatYieldBonusForCityState(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2354aa0
bool AdjustTradeRouteYield::Initialize(const Arguments& args) {
    amount_q8 = whole(AsInt(args.amount_q8));
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354b60
bool AdjustTradeRouteYield::Apply(Player& target) const {
    target.ChangeFlatYieldBonus(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354bb0
bool AdjustTradeRouteYield::Remove(Player& target) const {
    target.ChangeFlatYieldBonus(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2354c20
bool AdjustTradeRouteYieldForDomestic::Initialize(const Arguments& args) {
    amount_q8 = whole(AsInt(args.amount_q8));
    intercontinental = args.intercontinental;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354d10
bool AdjustTradeRouteYieldForDomestic::Apply(Player& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, intercontinental, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354d60
bool AdjustTradeRouteYieldForDomestic::Remove(Player& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, intercontinental, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2354dd0
bool AdjustTradeRouteYieldForInternational::Initialize(const Arguments& args) {
    intercontinental = args.intercontinental;
    amount_q8 = whole(AsInt(args.amount_q8));
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354ec0
bool AdjustTradeRouteYieldForInternational::Apply(Player& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, intercontinental, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354f10
bool AdjustTradeRouteYieldForInternational::Remove(Player& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, intercontinental, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2355100
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23551c0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Apply(Player& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForDomestic(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2355210
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Remove(Player& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForDomestic(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a8be0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a8ca0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Apply(Player& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a8cf0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Remove(Player& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForInternational(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2350e10
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2350ed0
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Apply(Player& target) const {
    target.ChangeDestinationYieldForAllyRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2350f20
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Remove(Player& target) const {
    target.ChangeDestinationYieldForAllyRoute(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2350f90
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351050
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Apply(Player& target) const {
    target.ChangeDestinationYieldForSuzerainRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23510a0
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Remove(Player& target) const {
    target.ChangeDestinationYieldForSuzerainRoute(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2351110
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23511d0
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Apply(Player& target) const {
    target.ChangeOriginYieldForAllyRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2351220
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Remove(Player& target) const {
    target.ChangeOriginYieldForAllyRoute(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2351290
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351350
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Apply(Player& target) const {
    target.ChangeOriginYieldForSuzerainRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23513a0
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Remove(Player& target) const {
    target.ChangeOriginYieldForSuzerainRoute(yield, negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23514f0
bool AdjustPlayerTradeRouteYieldPerFollower::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23515b0
bool AdjustPlayerTradeRouteYieldPerFollower::Apply(Player& target) const {
    target.ChangeYieldPerFollower(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2351600
bool AdjustPlayerTradeRouteYieldPerFollower::Remove(Player& target) const {
    target.ChangeYieldPerFollower(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2351930
bool AdjustPlayerTradeRouteYieldPerPathTile::Initialize(const Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23519f0
bool AdjustPlayerTradeRouteYieldPerPathTile::Apply(Player& target) const {
    target.ChangeYieldPerPathTile(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2351a40
bool AdjustPlayerTradeRouteYieldPerPathTile::Remove(Player& target) const {
    target.ChangeYieldPerPathTile(yield, negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2351ac0
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351b80
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Apply(Player& target) const {
    target.ChangeYieldPerTradingPostInForeignCity(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351bd0
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Remove(Player& target) const {
    target.ChangeYieldPerTradingPostInForeignCity(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2351c40
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351d00
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Apply(Player& target) const {
    target.ChangeYieldPerTradingPostInOwnCity(yield, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351d50
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Remove(Player& target) const {
    target.ChangeYieldPerTradingPostInOwnCity(yield, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x234f9c0
bool AdjustPlayerProgressDiffTradeBonus::Initialize(Int tech_civics_per_yield_q8) {
    divisor = AsInt(tech_civics_per_yield_q8);
    return true;
}

// Linux XP2 RVA 0x234fa40
bool AdjustPlayerProgressDiffTradeBonus::Apply(Player& target) const {
    target.ChangeYieldBonusForProgressDifference(divisor);
    return true;
}

// Linux XP2 RVA 0x234fa60
bool AdjustPlayerProgressDiffTradeBonus::Remove(Player& target) const {
    target.ChangeYieldBonusForProgressDifference(-divisor);
    return true;
}

// Linux XP2 RVA 0x234eff0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234f0e0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Apply(Player& target) const {
    target.ChangeInternationalYieldPerImprovementAtOrigin(yield, improvement, whole(amount));
    return true;
}

// Linux XP2 RVA 0x234f130
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Remove(Player& target) const {
    target.ChangeInternationalYieldPerImprovementAtOrigin(yield, improvement, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2351680
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23517d0
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Apply(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerImprovementAtDestination(yield, improvement, whole(amount));
    if (origin) target.ChangeOriginYieldPerImprovementAtDestination(yield, improvement, whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351870
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Remove(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerImprovementAtDestination(yield, improvement, whole(-amount));
    if (origin) target.ChangeOriginYieldPerImprovementAtDestination(yield, improvement, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23d5960
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d5ab0
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Apply(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForDomestic(yield, terrain, whole(amount));
    if (origin) target.ChangeOriginYieldPerTerrainForDomestic(yield, terrain, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23d5b50
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Remove(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForDomestic(yield, terrain, whole(-amount));
    if (origin) target.ChangeOriginYieldPerTerrainForDomestic(yield, terrain, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23d5c10
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d5d60
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Apply(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForInternational(yield, terrain, whole(amount));
    if (origin) target.ChangeOriginYieldPerTerrainForInternational(yield, terrain, whole(amount));
    return true;
}

// Linux XP2 RVA 0x23d5e00
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Remove(Player& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForInternational(yield, terrain, whole(-amount));
    if (origin) target.ChangeOriginYieldPerTerrainForInternational(yield, terrain, whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23a8020
bool AdjustPlayerTradeRouteYieldModifier::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a8130
bool AdjustPlayerTradeRouteYieldModifier::Apply(Player& target) const {
    if (destination) target.ChangeDestinationYieldModifier(yield, whole(amount) / 100);
    if (origin) target.ChangeOriginYieldModifier(yield, whole(amount) / 100);
    return true;
}

// Linux XP2 RVA 0x23a8200
bool AdjustPlayerTradeRouteYieldModifier::Remove(Player& target) const {
    if (destination) target.ChangeDestinationYieldModifier(yield, whole(-amount) / 100);
    if (origin) target.ChangeOriginYieldModifier(yield, whole(-amount) / 100);
    return true;
}

// Linux XP2 RVA 0x234ecd0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Initialize(
    const std::vector<Int>& definitions, const std::vector<Int>& values_q8) {
    const auto copy = [](auto& to, const auto& from) {
        to.reserve(32);
        to.assign(from.begin(), from.begin() + std::min<std::size_t>(32, from.size()));
    };
    copy(yields, definitions);
    copy(amounts_q8, values_q8);
    return true;
}

// Linux XP2 RVA 0x234ee10
bool AdjustPlayerInternationalTradeRouteYieldModifier::Apply(Player& target) const {
    for (std::size_t i = 0; i < yields.size(); ++i) {
        if (i < amounts_q8.size()) target.ChangeInternationalYieldModifier(yields[i], amounts_q8[i] / 100);
    }
    return true;
}

// Linux XP2 RVA 0x234eef0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Remove(Player& target) const {
    for (std::size_t i = 0; i < yields.size(); ++i) {
        if (i < amounts_q8.size()) target.ChangeInternationalYieldModifier(yields[i], negative(amounts_q8[i]) / 100);
    }
    return true;
}

} // namespace c6::trade_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield
// XP2 pending 0x24314c0
c6::trade_effects::AdjustCityStateTradeRouteDistrictYield::~AdjustCityStateTradeRouteDistrictYield() {
    throw "TODO: reconstruct 0x24314c0";
}
// XP2 pending 0x2478f50
c6::trade_effects::AdjustCityStateTradeRouteDistrictYield::AdjustCityStateTradeRouteDistrictYield() {
    throw "TODO: reconstruct 0x2478f50";
}
// XP2 pending 0x2347c10
const char * c6::trade_effects::AdjustCityStateTradeRouteDistrictYield::GetTypeName() {
    throw "TODO: reconstruct 0x2347c10";
}
// XP2 pending 0x2347c20
void c6::trade_effects::AdjustCityStateTradeRouteDistrictYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStateTradeRouteFlatYield
// XP2 pending 0x24314e0
c6::trade_effects::AdjustCityStateTradeRouteFlatYield::~AdjustCityStateTradeRouteFlatYield() {
    throw "TODO: reconstruct 0x24314e0";
}
// XP2 pending 0x24794b0
c6::trade_effects::AdjustCityStateTradeRouteFlatYield::AdjustCityStateTradeRouteFlatYield() {
    throw "TODO: reconstruct 0x24794b0";
}
// XP2 pending 0x2347d90
const char * c6::trade_effects::AdjustCityStateTradeRouteFlatYield::GetTypeName() {
    throw "TODO: reconstruct 0x2347d90";
}
// XP2 pending 0x2347da0
void c6::trade_effects::AdjustCityStateTradeRouteFlatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic
// XP2 pending 0x2431520
c6::trade_effects::AdjustCityTradeRouteYieldForDomestic::~AdjustCityTradeRouteYieldForDomestic() {
    throw "TODO: reconstruct 0x2431520";
}
// XP2 pending 0x2479f70
c6::trade_effects::AdjustCityTradeRouteYieldForDomestic::AdjustCityTradeRouteYieldForDomestic() {
    throw "TODO: reconstruct 0x2479f70";
}
// XP2 pending 0x2348030
const char * c6::trade_effects::AdjustCityTradeRouteYieldForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x2348030";
}
// XP2 pending 0x2348040
void c6::trade_effects::AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldForInternational
// XP2 pending 0x2431540
c6::trade_effects::AdjustCityTradeRouteYieldForInternational::~AdjustCityTradeRouteYieldForInternational() {
    throw "TODO: reconstruct 0x2431540";
}
// XP2 pending 0x247a4d0
c6::trade_effects::AdjustCityTradeRouteYieldForInternational::AdjustCityTradeRouteYieldForInternational() {
    throw "TODO: reconstruct 0x247a4d0";
}
// XP2 pending 0x23481b0
const char * c6::trade_effects::AdjustCityTradeRouteYieldForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x23481b0";
}
// XP2 pending 0x23481c0
void c6::trade_effects::AdjustCityTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23481c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational
// XP2 pending 0x2431560
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational() {
    throw "TODO: reconstruct 0x2431560";
}
// XP2 pending 0x247aa60
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational() {
    throw "TODO: reconstruct 0x247aa60";
}
// XP2 pending 0x2348330
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2348330";
}
// XP2 pending 0x2348340
void c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic
// XP2 pending 0x2431580
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic() {
    throw "TODO: reconstruct 0x2431580";
}
// XP2 pending 0x247afd0
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic() {
    throw "TODO: reconstruct 0x247afd0";
}
// XP2 pending 0x23484b0
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x23484b0";
}
// XP2 pending 0x23484c0
void c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23484c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational
// XP2 pending 0x24315a0
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational() {
    throw "TODO: reconstruct 0x24315a0";
}
// XP2 pending 0x247b530
c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational() {
    throw "TODO: reconstruct 0x247b530";
}
// XP2 pending 0x2348630
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2348630";
}
// XP2 pending 0x2348640
void c6::trade_effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic
// XP2 pending 0x24315c0
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::~AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic() {
    throw "TODO: reconstruct 0x24315c0";
}
// XP2 pending 0x247ba90
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic() {
    throw "TODO: reconstruct 0x247ba90";
}
// XP2 pending 0x23487b0
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x23487b0";
}
// XP2 pending 0x23487c0
void c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23487c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational
// XP2 pending 0x24315e0
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::~AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational() {
    throw "TODO: reconstruct 0x24315e0";
}
// XP2 pending 0x247c020
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational() {
    throw "TODO: reconstruct 0x247c020";
}
// XP2 pending 0x2348930
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2348930";
}
// XP2 pending 0x2348940
void c6::trade_effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational
// XP2 pending 0x2431600
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::~AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational() {
    throw "TODO: reconstruct 0x2431600";
}
// XP2 pending 0x247c5c0
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational() {
    throw "TODO: reconstruct 0x247c5c0";
}
// XP2 pending 0x2348ab0
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2348ab0";
}
// XP2 pending 0x2348ac0
void c6::trade_effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational
// XP2 pending 0x2431620
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::~AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational() {
    throw "TODO: reconstruct 0x2431620";
}
// XP2 pending 0x247cb60
c6::trade_effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational() {
    throw "TODO: reconstruct 0x247cb60";
}
// XP2 pending 0x2348c30
const char * c6::trade_effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2348c30";
}
// XP2 pending 0x2348c40
void c6::trade_effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2348c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough
// XP2 pending 0x2431690
c6::trade_effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough::~AdjustCityYieldFromForeignTradeRoutesPassingThrough() {
    throw "TODO: reconstruct 0x2431690";
}
// XP2 pending 0x247d6d0
c6::trade_effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough::AdjustCityYieldFromForeignTradeRoutesPassingThrough() {
    throw "TODO: reconstruct 0x247d6d0";
}
// XP2 pending 0x2349050
const char * c6::trade_effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() {
    throw "TODO: reconstruct 0x2349050";
}
// XP2 pending 0x2349060
void c6::trade_effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2349060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerMajorTradePartner
// XP2 pending 0x2431740
c6::trade_effects::AdjustCityYieldPerMajorTradePartner::~AdjustCityYieldPerMajorTradePartner() {
    throw "TODO: reconstruct 0x2431740";
}
// XP2 pending 0x247ed20
c6::trade_effects::AdjustCityYieldPerMajorTradePartner::AdjustCityYieldPerMajorTradePartner() {
    throw "TODO: reconstruct 0x247ed20";
}
// XP2 pending 0x23496b0
const char * c6::trade_effects::AdjustCityYieldPerMajorTradePartner::GetTypeName() {
    throw "TODO: reconstruct 0x23496b0";
}
// XP2 pending 0x23496c0
void c6::trade_effects::AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23496c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier
// XP2 pending 0x2432120
c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier() {
    throw "TODO: reconstruct 0x2432120";
}
// XP2 pending 0x2432150
c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier() {
    throw "TODO: reconstruct 0x2432150";
}
// XP2 pending 0x2496d20
c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier::AdjustPlayerInternationalTradeRouteYieldModifier() {
    throw "TODO: reconstruct 0x2496d20";
}
// XP2 pending 0x234ecb0
const char * c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x234ecb0";
}
// XP2 pending 0x234ecc0
void c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ecc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity
// XP2 pending 0x2432170
c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::~AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity() {
    throw "TODO: reconstruct 0x2432170";
}
// XP2 pending 0x24972c0
c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity() {
    throw "TODO: reconstruct 0x24972c0";
}
// XP2 pending 0x234efd0
const char * c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() {
    throw "TODO: reconstruct 0x234efd0";
}
// XP2 pending 0x234efe0
void c6::trade_effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234efe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus
// XP2 pending 0x24322b0
c6::trade_effects::AdjustPlayerProgressDiffTradeBonus::~AdjustPlayerProgressDiffTradeBonus() {
    throw "TODO: reconstruct 0x24322b0";
}
// XP2 pending 0x249a880
c6::trade_effects::AdjustPlayerProgressDiffTradeBonus::AdjustPlayerProgressDiffTradeBonus() {
    throw "TODO: reconstruct 0x249a880";
}
// XP2 pending 0x234f9a0
const char * c6::trade_effects::AdjustPlayerProgressDiffTradeBonus::GetTypeName() {
    throw "TODO: reconstruct 0x234f9a0";
}
// XP2 pending 0x234f9b0
void c6::trade_effects::AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234f9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute
// XP2 pending 0x2432470
c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute::~AdjustPlayerTradeRouteDestinationYieldForAllyRoute() {
    throw "TODO: reconstruct 0x2432470";
}
// XP2 pending 0x249eb10
c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute::AdjustPlayerTradeRouteDestinationYieldForAllyRoute() {
    throw "TODO: reconstruct 0x249eb10";
}
// XP2 pending 0x2350df0
const char * c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() {
    throw "TODO: reconstruct 0x2350df0";
}
// XP2 pending 0x2350e00
void c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2350e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute
// XP2 pending 0x2432490
c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::~AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute() {
    throw "TODO: reconstruct 0x2432490";
}
// XP2 pending 0x249f0b0
c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute() {
    throw "TODO: reconstruct 0x249f0b0";
}
// XP2 pending 0x2350f70
const char * c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName() {
    throw "TODO: reconstruct 0x2350f70";
}
// XP2 pending 0x2350f80
void c6::trade_effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2350f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute
// XP2 pending 0x24324b0
c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute::~AdjustPlayerTradeRouteOriginYieldForAllyRoute() {
    throw "TODO: reconstruct 0x24324b0";
}
// XP2 pending 0x249f650
c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute::AdjustPlayerTradeRouteOriginYieldForAllyRoute() {
    throw "TODO: reconstruct 0x249f650";
}
// XP2 pending 0x23510f0
const char * c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName() {
    throw "TODO: reconstruct 0x23510f0";
}
// XP2 pending 0x2351100
void c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute
// XP2 pending 0x24324d0
c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::~AdjustPlayerTradeRouteOriginYieldForSuzerainRoute() {
    throw "TODO: reconstruct 0x24324d0";
}
// XP2 pending 0x249fbf0
c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute() {
    throw "TODO: reconstruct 0x249fbf0";
}
// XP2 pending 0x2351270
const char * c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() {
    throw "TODO: reconstruct 0x2351270";
}
// XP2 pending 0x2351280
void c6::trade_effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier
// XP2 pending 0x2436370
c6::trade_effects::AdjustPlayerTradeRouteYieldModifier::~AdjustPlayerTradeRouteYieldModifier() {
    throw "TODO: reconstruct 0x2436370";
}
// XP2 pending 0x25906f0
c6::trade_effects::AdjustPlayerTradeRouteYieldModifier::AdjustPlayerTradeRouteYieldModifier() {
    throw "TODO: reconstruct 0x25906f0";
}
// XP2 pending 0x23a8000
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a8000";
}
// XP2 pending 0x23a8010
void c6::trade_effects::AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower
// XP2 pending 0x2432510
c6::trade_effects::AdjustPlayerTradeRouteYieldPerFollower::~AdjustPlayerTradeRouteYieldPerFollower() {
    throw "TODO: reconstruct 0x2432510";
}
// XP2 pending 0x24a06f0
c6::trade_effects::AdjustPlayerTradeRouteYieldPerFollower::AdjustPlayerTradeRouteYieldPerFollower() {
    throw "TODO: reconstruct 0x24a06f0";
}
// XP2 pending 0x23514d0
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerFollower::GetTypeName() {
    throw "TODO: reconstruct 0x23514d0";
}
// XP2 pending 0x23514e0
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23514e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity
// XP2 pending 0x2432530
c6::trade_effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::~AdjustPlayerTradeRouteYieldPerImprovementInTargetCity() {
    throw "TODO: reconstruct 0x2432530";
}
// XP2 pending 0x24a0c60
c6::trade_effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity() {
    throw "TODO: reconstruct 0x24a0c60";
}
// XP2 pending 0x2351660
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName() {
    throw "TODO: reconstruct 0x2351660";
}
// XP2 pending 0x2351670
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile
// XP2 pending 0x2432550
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPathTile::~AdjustPlayerTradeRouteYieldPerPathTile() {
    throw "TODO: reconstruct 0x2432550";
}
// XP2 pending 0x24a11f0
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPathTile::AdjustPlayerTradeRouteYieldPerPathTile() {
    throw "TODO: reconstruct 0x24a11f0";
}
// XP2 pending 0x2351910
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName() {
    throw "TODO: reconstruct 0x2351910";
}
// XP2 pending 0x2351920
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity
// XP2 pending 0x2432570
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity::~AdjustPlayerTradeRouteYieldPerPostInForeignCity() {
    throw "TODO: reconstruct 0x2432570";
}
// XP2 pending 0x24a1760
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity::AdjustPlayerTradeRouteYieldPerPostInForeignCity() {
    throw "TODO: reconstruct 0x24a1760";
}
// XP2 pending 0x2351aa0
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeName() {
    throw "TODO: reconstruct 0x2351aa0";
}
// XP2 pending 0x2351ab0
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity
// XP2 pending 0x2432590
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity::~AdjustPlayerTradeRouteYieldPerPostInOwnCity() {
    throw "TODO: reconstruct 0x2432590";
}
// XP2 pending 0x24a1cc0
c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity::AdjustPlayerTradeRouteYieldPerPostInOwnCity() {
    throw "TODO: reconstruct 0x24a1cc0";
}
// XP2 pending 0x2351c20
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName() {
    throw "TODO: reconstruct 0x2351c20";
}
// XP2 pending 0x2351c30
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic
// XP2 pending 0x2438140
c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic() {
    throw "TODO: reconstruct 0x2438140";
}
// XP2 pending 0x2607c80
c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic() {
    throw "TODO: reconstruct 0x2607c80";
}
// XP2 pending 0x23d5940
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x23d5940";
}
// XP2 pending 0x23d5950
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d5950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational
// XP2 pending 0x2438160
c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational() {
    throw "TODO: reconstruct 0x2438160";
}
// XP2 pending 0x26081e0
c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational() {
    throw "TODO: reconstruct 0x26081e0";
}
// XP2 pending 0x23d5bf0
const char * c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x23d5bf0";
}
// XP2 pending 0x23d5c00
void c6::trade_effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d5c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteCapacity
// XP2 pending 0x2432a70
c6::trade_effects::AdjustTradeRouteCapacity::~AdjustTradeRouteCapacity() {
    throw "TODO: reconstruct 0x2432a70";
}
// XP2 pending 0x24ad4c0
c6::trade_effects::AdjustTradeRouteCapacity::AdjustTradeRouteCapacity() {
    throw "TODO: reconstruct 0x24ad4c0";
}
// XP2 pending 0x23547d0
const char * c6::trade_effects::AdjustTradeRouteCapacity::GetTypeName() {
    throw "TODO: reconstruct 0x23547d0";
}
// XP2 pending 0x23547e0
void c6::trade_effects::AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23547e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYield
// XP2 pending 0x2432ad0
c6::trade_effects::AdjustTradeRouteYield::~AdjustTradeRouteYield() {
    throw "TODO: reconstruct 0x2432ad0";
}
// XP2 pending 0x24ae510
c6::trade_effects::AdjustTradeRouteYield::AdjustTradeRouteYield() {
    throw "TODO: reconstruct 0x24ae510";
}
// XP2 pending 0x2354a80
const char * c6::trade_effects::AdjustTradeRouteYield::GetTypeName() {
    throw "TODO: reconstruct 0x2354a80";
}
// XP2 pending 0x2354a90
void c6::trade_effects::AdjustTradeRouteYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldChange
// XP2 pending 0x2436430
c6::trade_effects::AdjustTradeRouteYieldChange::~AdjustTradeRouteYieldChange() {
    throw "TODO: reconstruct 0x2436430";
}
// XP2 pending 0x2592770
c6::trade_effects::AdjustTradeRouteYieldChange::AdjustTradeRouteYieldChange() {
    throw "TODO: reconstruct 0x2592770";
}
// XP2 pending 0x23a88e0
const char * c6::trade_effects::AdjustTradeRouteYieldChange::GetTypeName() {
    throw "TODO: reconstruct 0x23a88e0";
}
// XP2 pending 0x23a88f0
void c6::trade_effects::AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a88f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldForDomestic
// XP2 pending 0x2432af0
c6::trade_effects::AdjustTradeRouteYieldForDomestic::~AdjustTradeRouteYieldForDomestic() {
    throw "TODO: reconstruct 0x2432af0";
}
// XP2 pending 0x24aeac0
c6::trade_effects::AdjustTradeRouteYieldForDomestic::AdjustTradeRouteYieldForDomestic() {
    throw "TODO: reconstruct 0x24aeac0";
}
// XP2 pending 0x2354c00
const char * c6::trade_effects::AdjustTradeRouteYieldForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x2354c00";
}
// XP2 pending 0x2354c10
void c6::trade_effects::AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldForInternational
// XP2 pending 0x2432b10
c6::trade_effects::AdjustTradeRouteYieldForInternational::~AdjustTradeRouteYieldForInternational() {
    throw "TODO: reconstruct 0x2432b10";
}
// XP2 pending 0x24af070
c6::trade_effects::AdjustTradeRouteYieldForInternational::AdjustTradeRouteYieldForInternational() {
    throw "TODO: reconstruct 0x24af070";
}
// XP2 pending 0x2354db0
const char * c6::trade_effects::AdjustTradeRouteYieldForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x2354db0";
}
// XP2 pending 0x2354dc0
void c6::trade_effects::AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldFromOthers
// XP2 pending 0x2432b30
c6::trade_effects::AdjustTradeRouteYieldFromOthers::~AdjustTradeRouteYieldFromOthers() {
    throw "TODO: reconstruct 0x2432b30";
}
// XP2 pending 0x24af610
c6::trade_effects::AdjustTradeRouteYieldFromOthers::AdjustTradeRouteYieldFromOthers() {
    throw "TODO: reconstruct 0x24af610";
}
// XP2 pending 0x2354f60
const char * c6::trade_effects::AdjustTradeRouteYieldFromOthers::GetTypeName() {
    throw "TODO: reconstruct 0x2354f60";
}
// XP2 pending 0x2354f70
void c6::trade_effects::AdjustTradeRouteYieldFromOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic
// XP2 pending 0x2432b50
c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::~AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic() {
    throw "TODO: reconstruct 0x2432b50";
}
// XP2 pending 0x24afbb0
c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic() {
    throw "TODO: reconstruct 0x24afbb0";
}
// XP2 pending 0x23550e0
const char * c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName() {
    throw "TODO: reconstruct 0x23550e0";
}
// XP2 pending 0x23550f0
void c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23550f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational
// XP2 pending 0x2436450
c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::~AdjustTradeRouteYieldPerSpecialtyDistrictForInternational() {
    throw "TODO: reconstruct 0x2436450";
}
// XP2 pending 0x2592d20
c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational() {
    throw "TODO: reconstruct 0x2592d20";
}
// XP2 pending 0x23a8bc0
const char * c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() {
    throw "TODO: reconstruct 0x23a8bc0";
}
// XP2 pending 0x23a8bd0
void c6::trade_effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteYieldToOthers
// XP2 pending 0x2436470
c6::trade_effects::AdjustTradeRouteYieldToOthers::~AdjustTradeRouteYieldToOthers() {
    throw "TODO: reconstruct 0x2436470";
}
// XP2 pending 0x25932d0
c6::trade_effects::AdjustTradeRouteYieldToOthers::AdjustTradeRouteYieldToOthers() {
    throw "TODO: reconstruct 0x25932d0";
}
// XP2 pending 0x23a8d40
const char * c6::trade_effects::AdjustTradeRouteYieldToOthers::GetTypeName() {
    throw "TODO: reconstruct 0x23a8d40";
}
// XP2 pending 0x23a8d50
void c6::trade_effects::AdjustTradeRouteYieldToOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityRoadToCapital
// XP2 pending 0x24343b0
c6::trade_effects::GrantCityRoadToCapital::~GrantCityRoadToCapital() {
    throw "TODO: reconstruct 0x24343b0";
}
// XP2 pending 0x24e2f00
c6::trade_effects::GrantCityRoadToCapital::GrantCityRoadToCapital() {
    throw "TODO: reconstruct 0x24e2f00";
}
// XP2 pending 0x2369cb0
const char * c6::trade_effects::GrantCityRoadToCapital::GetTypeName() {
    throw "TODO: reconstruct 0x2369cb0";
}
// XP2 pending 0x2369cc0
void c6::trade_effects::GrantCityRoadToCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityTradingPost
// XP2 pending 0x24343d0
c6::trade_effects::GrantCityTradingPost::~GrantCityTradingPost() {
    throw "TODO: reconstruct 0x24343d0";
}
// XP2 pending 0x24e3440
c6::trade_effects::GrantCityTradingPost::GrantCityTradingPost() {
    throw "TODO: reconstruct 0x24e3440";
}
// XP2 pending 0x2369d60
const char * c6::trade_effects::GrantCityTradingPost::GetTypeName() {
    throw "TODO: reconstruct 0x2369d60";
}
// XP2 pending 0x2369d70
void c6::trade_effects::GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRouteInRadius
// XP2 pending 0x261fa80
c6::trade_effects::GrantRouteInRadius::GrantRouteInRadius() {
    throw "TODO: reconstruct 0x261fa80";
}
// XP2 pending 0x2438bc0
c6::trade_effects::GrantRouteInRadius::~GrantRouteInRadius() {
    throw "TODO: reconstruct 0x2438bc0";
}
// XP2 pending 0x23dd170
const char * c6::trade_effects::GrantRouteInRadius::GetTypeName() {
    throw "TODO: reconstruct 0x23dd170";
}
// XP2 pending 0x23dd180
void c6::trade_effects::GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dd180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TradeRouteDisable
// XP2 pending 0x2438c60
c6::trade_effects::TradeRouteDisable::~TradeRouteDisable() {
    throw "TODO: reconstruct 0x2438c60";
}
// XP2 pending 0x2621740
c6::trade_effects::TradeRouteDisable::TradeRouteDisable() {
    throw "TODO: reconstruct 0x2621740";
}
// XP2 pending 0x23dd900
const char * c6::trade_effects::TradeRouteDisable::GetTypeName() {
    throw "TODO: reconstruct 0x23dd900";
}
// XP2 pending 0x23dd910
void c6::trade_effects::TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dd910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustForbidLandRoute
// XP2 pending 0x2431ca0
c6::trade_effects::AdjustForbidLandRoute::~AdjustForbidLandRoute() {
    throw "TODO: reconstruct 0x2431ca0";
}
// XP2 pending 0x248aa60
c6::trade_effects::AdjustForbidLandRoute::AdjustForbidLandRoute() {
    throw "TODO: reconstruct 0x248aa60";
}
// XP2 pending 0x234c500
const char * c6::trade_effects::AdjustForbidLandRoute::GetTypeName() {
    throw "TODO: reconstruct 0x234c500";
}
// XP2 pending 0x234c510
void c6::trade_effects::AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteWaterRange
// XP2 pending 0x2432ab0
c6::trade_effects::AdjustTradeRouteWaterRange::~AdjustTradeRouteWaterRange() {
    throw "TODO: reconstruct 0x2432ab0";
}
// XP2 pending 0x24adf80
c6::trade_effects::AdjustTradeRouteWaterRange::AdjustTradeRouteWaterRange() {
    throw "TODO: reconstruct 0x24adf80";
}
// XP2 pending 0x23549a0
const char * c6::trade_effects::AdjustTradeRouteWaterRange::GetTypeName() {
    throw "TODO: reconstruct 0x23549a0";
}
// XP2 pending 0x23549b0
void c6::trade_effects::AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23549b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv
// XP2 pending 0x2431cc0
c6::trade_effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::~AdjustFreeCivicBoostFirstTradingPostEachCiv() {
    throw "TODO: reconstruct 0x2431cc0";
}
// XP2 pending 0x248afc0
c6::trade_effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::AdjustFreeCivicBoostFirstTradingPostEachCiv() {
    throw "TODO: reconstruct 0x248afc0";
}
// XP2 pending 0x234c5f0
const char * c6::trade_effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() {
    throw "TODO: reconstruct 0x234c5f0";
}
// XP2 pending 0x234c600
void c6::trade_effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv
// XP2 pending 0x2431d00
c6::trade_effects::AdjustFreeTechBoostFirstTradingPostEachCiv::~AdjustFreeTechBoostFirstTradingPostEachCiv() {
    throw "TODO: reconstruct 0x2431d00";
}
// XP2 pending 0x248ba80
c6::trade_effects::AdjustFreeTechBoostFirstTradingPostEachCiv::AdjustFreeTechBoostFirstTradingPostEachCiv() {
    throw "TODO: reconstruct 0x248ba80";
}
// XP2 pending 0x234c7d0
const char * c6::trade_effects::AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() {
    throw "TODO: reconstruct 0x234c7d0";
}
// XP2 pending 0x234c7e0
void c6::trade_effects::AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c7e0";
}
#endif // XP2 scaffold
