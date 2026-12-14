#include "c6/trade_effects/trade_effects.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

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

namespace c6::trade_effects {

// XP2 pending 0x2347c10
const char * AdjustCityStateTradeRouteDistrictYield::GetTypeName() {
    /* XP2 assembly
    0x2347c10: lea    rax,[rip+0xb4f8d8]        # 2e974ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1dbf>
    0x2347c17: ret
    */
    ::xp2::unimplemented(0x2347c10);
}

// XP2 pending 0x2347c20
void AdjustCityStateTradeRouteDistrictYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347c20: ret
    */
    ::xp2::unimplemented(0x2347c20);
}

// XP2 pending 0x24314c0
void AdjustCityStateTradeRouteDistrictYield::Destruct() {
    /* XP2 assembly
    0x24314c0: push   rbx
    0x24314c1: mov    rbx,rdi
    0x24314c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314c9: mov    rdi,rbx
    0x24314cc: pop    rbx
    0x24314cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24314c0);
}

// XP2 pending 0x2478f50
void AdjustCityStateTradeRouteDistrictYield::Construct() {
    /* XP2 assembly
    0x2478f50: push   rbx
    0x2478f51: mov    rbx,rdi
    0x2478f54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2478f59: mov    rax,QWORD PTR [rip+0x168edf8]        # 3b07d58 <vtable for GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield+0xcc620>
    0x2478f60: add    rax,0x10
    0x2478f64: mov    QWORD PTR [rbx],rax
    0x2478f67: pop    rbx
    0x2478f68: ret
    */
    ::xp2::unimplemented(0x2478f50);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2347d90
const char * AdjustCityStateTradeRouteFlatYield::GetTypeName() {
    /* XP2 assembly
    0x2347d90: lea    rax,[rip+0xb4f78c]        # 2e97523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1df3>
    0x2347d97: ret
    */
    ::xp2::unimplemented(0x2347d90);
}

// XP2 pending 0x2347da0
void AdjustCityStateTradeRouteFlatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347da0: ret
    */
    ::xp2::unimplemented(0x2347da0);
}

// XP2 pending 0x24314e0
void AdjustCityStateTradeRouteFlatYield::Destruct() {
    /* XP2 assembly
    0x24314e0: push   rbx
    0x24314e1: mov    rbx,rdi
    0x24314e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314e9: mov    rdi,rbx
    0x24314ec: pop    rbx
    0x24314ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24314e0);
}

// XP2 pending 0x24794b0
void AdjustCityStateTradeRouteFlatYield::Construct() {
    /* XP2 assembly
    0x24794b0: push   rbx
    0x24794b1: mov    rbx,rdi
    0x24794b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24794b9: mov    rax,QWORD PTR [rip+0x169aa38]        # 3b13ef8 <vtable for GameEffects::Effects::AdjustCityStateTradeRouteFlatYield+0xd8720>
    0x24794c0: add    rax,0x10
    0x24794c4: mov    QWORD PTR [rbx],rax
    0x24794c7: pop    rbx
    0x24794c8: ret
    */
    ::xp2::unimplemented(0x24794b0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348030
const char * AdjustCityTradeRouteYieldForDomestic::GetTypeName() {
    /* XP2 assembly
    0x2348030: lea    rax,[rip+0xb4f51c]        # 2e97553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e23>
    0x2348037: ret
    */
    ::xp2::unimplemented(0x2348030);
}

// XP2 pending 0x2348040
void AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348040: ret
    */
    ::xp2::unimplemented(0x2348040);
}

// XP2 pending 0x2431520
void AdjustCityTradeRouteYieldForDomestic::Destruct() {
    /* XP2 assembly
    0x2431520: push   rbx
    0x2431521: mov    rbx,rdi
    0x2431524: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431529: mov    rdi,rbx
    0x243152c: pop    rbx
    0x243152d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431520);
}

// XP2 pending 0x2479f70
void AdjustCityTradeRouteYieldForDomestic::Construct() {
    /* XP2 assembly
    0x2479f70: push   rbx
    0x2479f71: mov    rbx,rdi
    0x2479f74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2479f79: mov    rax,QWORD PTR [rip+0x1697f58]        # 3b11ed8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic+0xd65c0>
    0x2479f80: add    rax,0x10
    0x2479f84: mov    QWORD PTR [rbx],rax
    0x2479f87: pop    rbx
    0x2479f88: ret
    */
    ::xp2::unimplemented(0x2479f70);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23481b0
const char * AdjustCityTradeRouteYieldForInternational::GetTypeName() {
    /* XP2 assembly
    0x23481b0: lea    rax,[rip+0xb4f3ce]        # 2e97585 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e55>
    0x23481b7: ret
    */
    ::xp2::unimplemented(0x23481b0);
}

// XP2 pending 0x23481c0
void AdjustCityTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23481c0: ret
    */
    ::xp2::unimplemented(0x23481c0);
}

// XP2 pending 0x2431540
void AdjustCityTradeRouteYieldForInternational::Destruct() {
    /* XP2 assembly
    0x2431540: push   rbx
    0x2431541: mov    rbx,rdi
    0x2431544: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431549: mov    rdi,rbx
    0x243154c: pop    rbx
    0x243154d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431540);
}

// XP2 pending 0x247a4d0
void AdjustCityTradeRouteYieldForInternational::Construct() {
    /* XP2 assembly
    0x247a4d0: push   rbx
    0x247a4d1: mov    rbx,rdi
    0x247a4d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247a4d9: mov    rax,QWORD PTR [rip+0x16a2400]        # 3b1c8e0 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldForInternational+0xe0f28>
    0x247a4e0: add    rax,0x10
    0x247a4e4: mov    QWORD PTR [rbx],rax
    0x247a4e7: pop    rbx
    0x247a4e8: ret
    */
    ::xp2::unimplemented(0x247a4d0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348330
const char * AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348330: lea    rax,[rip+0xac9e49]        # 2e12180 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6d0>
    0x2348337: ret
    */
    ::xp2::unimplemented(0x2348330);
}

// XP2 pending 0x2348340
void AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348340: ret
    */
    ::xp2::unimplemented(0x2348340);
}

// XP2 pending 0x2431560
void AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Destruct() {
    /* XP2 assembly
    0x2431560: push   rbx
    0x2431561: mov    rbx,rdi
    0x2431564: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431569: mov    rdi,rbx
    0x243156c: pop    rbx
    0x243156d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431560);
}

// XP2 pending 0x247aa60
void AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Construct() {
    /* XP2 assembly
    0x247aa60: push   rbx
    0x247aa61: mov    rbx,rdi
    0x247aa64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247aa69: mov    rax,QWORD PTR [rip+0x169e988]        # 3b193f8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational+0xdd9a0>
    0x247aa70: add    rax,0x10
    0x247aa74: mov    QWORD PTR [rbx],rax
    0x247aa77: add    rbx,0xc
    0x247aa7b: mov    rdi,rbx
    0x247aa7e: pop    rbx
    0x247aa7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x247aa60);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23484b0
const char * AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23484b0: lea    rax,[rip+0xb4f105]        # 2e975bc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e8c>
    0x23484b7: ret
    */
    ::xp2::unimplemented(0x23484b0);
}

// XP2 pending 0x23484c0
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23484c0: ret
    */
    ::xp2::unimplemented(0x23484c0);
}

// XP2 pending 0x2431580
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Destruct() {
    /* XP2 assembly
    0x2431580: push   rbx
    0x2431581: mov    rbx,rdi
    0x2431584: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431589: mov    rdi,rbx
    0x243158c: pop    rbx
    0x243158d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431580);
}

// XP2 pending 0x247afd0
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Construct() {
    /* XP2 assembly
    0x247afd0: push   rbx
    0x247afd1: mov    rbx,rdi
    0x247afd4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247afd9: mov    rax,QWORD PTR [rip+0x169cfc8]        # 3b17fa8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic+0xdc4b0>
    0x247afe0: add    rax,0x10
    0x247afe4: mov    QWORD PTR [rbx],rax
    0x247afe7: pop    rbx
    0x247afe8: ret
    */
    ::xp2::unimplemented(0x247afd0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348630
const char * AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348630: lea    rax,[rip+0xac9ba0]        # 2e121d7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x727>
    0x2348637: ret
    */
    ::xp2::unimplemented(0x2348630);
}

// XP2 pending 0x2348640
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348640: ret
    */
    ::xp2::unimplemented(0x2348640);
}

// XP2 pending 0x24315a0
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Destruct() {
    /* XP2 assembly
    0x24315a0: push   rbx
    0x24315a1: mov    rbx,rdi
    0x24315a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315a9: mov    rdi,rbx
    0x24315ac: pop    rbx
    0x24315ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24315a0);
}

// XP2 pending 0x247b530
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Construct() {
    /* XP2 assembly
    0x247b530: push   rbx
    0x247b531: mov    rbx,rdi
    0x247b534: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247b539: mov    rax,QWORD PTR [rip+0x169de08]        # 3b19348 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational+0xdd7b0>
    0x247b540: add    rax,0x10
    0x247b544: mov    QWORD PTR [rbx],rax
    0x247b547: pop    rbx
    0x247b548: ret
    */
    ::xp2::unimplemented(0x247b530);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23487b0
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23487b0: lea    rax,[rip+0xb4ee5a]        # 2e97611 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1ee1>
    0x23487b7: ret
    */
    ::xp2::unimplemented(0x23487b0);
}

// XP2 pending 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23487c0: ret
    */
    ::xp2::unimplemented(0x23487c0);
}

// XP2 pending 0x24315c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Destruct() {
    /* XP2 assembly
    0x24315c0: push   rbx
    0x24315c1: mov    rbx,rdi
    0x24315c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315c9: mov    rdi,rbx
    0x24315cc: pop    rbx
    0x24315cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24315c0);
}

// XP2 pending 0x247ba90
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Construct() {
    /* XP2 assembly
    0x247ba90: push   rbx
    0x247ba91: mov    rbx,rdi
    0x247ba94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247ba99: mov    rax,QWORD PTR [rip+0x16a3428]        # 3b1eec8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic+0xe3290>
    0x247baa0: add    rax,0x10
    0x247baa4: mov    QWORD PTR [rbx],rax
    0x247baa7: pop    rbx
    0x247baa8: ret
    */
    ::xp2::unimplemented(0x247ba90);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348930
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348930: lea    rax,[rip+0xb4ed25]        # 2e9765c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f2c>
    0x2348937: ret
    */
    ::xp2::unimplemented(0x2348930);
}

// XP2 pending 0x2348940
void AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348940: ret
    */
    ::xp2::unimplemented(0x2348940);
}

// XP2 pending 0x24315e0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Destruct() {
    /* XP2 assembly
    0x24315e0: push   rbx
    0x24315e1: mov    rbx,rdi
    0x24315e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315e9: mov    rdi,rbx
    0x24315ec: pop    rbx
    0x24315ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24315e0);
}

// XP2 pending 0x247c020
void AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Construct() {
    /* XP2 assembly
    0x247c020: push   rbx
    0x247c021: mov    rbx,rdi
    0x247c024: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247c029: mov    rax,QWORD PTR [rip+0x1691950]        # 3b0d980 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational+0xd1ca8>
    0x247c030: add    rax,0x10
    0x247c034: mov    QWORD PTR [rbx],rax
    0x247c037: add    rbx,0xc
    0x247c03b: mov    rdi,rbx
    0x247c03e: pop    rbx
    0x247c03f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x247c020);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348ab0
const char * AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348ab0: lea    rax,[rip+0xb4ebf5]        # 2e976ac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f7c>
    0x2348ab7: ret
    */
    ::xp2::unimplemented(0x2348ab0);
}

// XP2 pending 0x2348ac0
void AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348ac0: ret
    */
    ::xp2::unimplemented(0x2348ac0);
}

// XP2 pending 0x2431600
void AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Destruct() {
    /* XP2 assembly
    0x2431600: push   rbx
    0x2431601: mov    rbx,rdi
    0x2431604: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431609: mov    rdi,rbx
    0x243160c: pop    rbx
    0x243160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431600);
}

// XP2 pending 0x247c5c0
void AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Construct() {
    /* XP2 assembly
    0x247c5c0: push   rbx
    0x247c5c1: mov    rbx,rdi
    0x247c5c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247c5c9: mov    rax,QWORD PTR [rip+0x1694d38]        # 3b11308 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational+0xd5590>
    0x247c5d0: add    rax,0x10
    0x247c5d4: mov    QWORD PTR [rbx],rax
    0x247c5d7: add    rbx,0xc
    0x247c5db: mov    rdi,rbx
    0x247c5de: pop    rbx
    0x247c5df: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x247c5c0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2348c30
const char * AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348c30: lea    rax,[rip+0xb4eac6]        # 2e976fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1fcd>
    0x2348c37: ret
    */
    ::xp2::unimplemented(0x2348c30);
}

// XP2 pending 0x2348c40
void AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348c40: ret
    */
    ::xp2::unimplemented(0x2348c40);
}

// XP2 pending 0x2431620
void AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Destruct() {
    /* XP2 assembly
    0x2431620: push   rbx
    0x2431621: mov    rbx,rdi
    0x2431624: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431629: mov    rdi,rbx
    0x243162c: pop    rbx
    0x243162d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431620);
}

// XP2 pending 0x247cb60
void AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Construct() {
    /* XP2 assembly
    0x247cb60: push   rbx
    0x247cb61: mov    rbx,rdi
    0x247cb64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247cb69: mov    rax,QWORD PTR [rip+0x168ca78]        # 3b095e8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational+0xcd7d0>
    0x247cb70: add    rax,0x10
    0x247cb74: mov    QWORD PTR [rbx],rax
    0x247cb77: add    rbx,0xc
    0x247cb7b: mov    rdi,rbx
    0x247cb7e: pop    rbx
    0x247cb7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x247cb60);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2349050
const char * AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() {
    /* XP2 assembly
    0x2349050: lea    rax,[rip+0xb4e6fa]        # 2e97751 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2021>
    0x2349057: ret
    */
    ::xp2::unimplemented(0x2349050);
}

// XP2 pending 0x2349060
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349060: ret
    */
    ::xp2::unimplemented(0x2349060);
}

// XP2 pending 0x2431690
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::Destruct() {
    /* XP2 assembly
    0x2431690: push   rbx
    0x2431691: mov    rbx,rdi
    0x2431694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431699: mov    rdi,rbx
    0x243169c: pop    rbx
    0x243169d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431690);
}

// XP2 pending 0x247d6d0
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::Construct() {
    /* XP2 assembly
    0x247d6d0: push   rbx
    0x247d6d1: mov    rbx,rdi
    0x247d6d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247d6d9: mov    rax,QWORD PTR [rip+0x169bb00]        # 3b191e0 <vtable for GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough+0xdd288>
    0x247d6e0: add    rax,0x10
    0x247d6e4: mov    QWORD PTR [rbx],rax
    0x247d6e7: pop    rbx
    0x247d6e8: ret
    */
    ::xp2::unimplemented(0x247d6d0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23496b0
const char * AdjustCityYieldPerMajorTradePartner::GetTypeName() {
    /* XP2 assembly
    0x23496b0: lea    rax,[rip+0xb4e10a]        # 2e977c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2091>
    0x23496b7: ret
    */
    ::xp2::unimplemented(0x23496b0);
}

// XP2 pending 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23496c0: ret
    */
    ::xp2::unimplemented(0x23496c0);
}

// XP2 pending 0x2431740
void AdjustCityYieldPerMajorTradePartner::Destruct() {
    /* XP2 assembly
    0x2431740: push   rbx
    0x2431741: mov    rbx,rdi
    0x2431744: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431749: mov    rdi,rbx
    0x243174c: pop    rbx
    0x243174d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431740);
}

// XP2 pending 0x247ed20
void AdjustCityYieldPerMajorTradePartner::Construct() {
    /* XP2 assembly
    0x247ed20: push   rbx
    0x247ed21: mov    rbx,rdi
    0x247ed24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247ed29: mov    rax,QWORD PTR [rip+0x168ad00]        # 3b09a30 <vtable for GameEffects::Effects::AdjustCityYieldPerMajorTradePartner+0xcd858>
    0x247ed30: add    rax,0x10
    0x247ed34: mov    QWORD PTR [rbx],rax
    0x247ed37: add    rbx,0x8
    0x247ed3b: mov    rdi,rbx
    0x247ed3e: pop    rbx
    0x247ed3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x247ed20);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234c500
const char * AdjustForbidLandRoute::GetTypeName() {
    /* XP2 assembly
    0x234c500: lea    rax,[rip+0xb4b6d4]        # 2e97bdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24ab>
    0x234c507: ret
    */
    ::xp2::unimplemented(0x234c500);
}

// XP2 pending 0x234c510
void AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c510: ret
    */
    ::xp2::unimplemented(0x234c510);
}

// XP2 pending 0x2431ca0
void AdjustForbidLandRoute::Destruct() {
    /* XP2 assembly
    0x2431ca0: push   rbx
    0x2431ca1: mov    rbx,rdi
    0x2431ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ca9: mov    rdi,rbx
    0x2431cac: pop    rbx
    0x2431cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431ca0);
}

// XP2 pending 0x248aa60
void AdjustForbidLandRoute::Construct() {
    /* XP2 assembly
    0x248aa60: push   rbx
    0x248aa61: mov    rbx,rdi
    0x248aa64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248aa69: mov    rax,QWORD PTR [rip+0x1685270]        # 3b0fce0 <vtable for GameEffects::Effects::AdjustForbidLandRoute+0xd2538>
    0x248aa70: add    rax,0x10
    0x248aa74: mov    QWORD PTR [rbx],rax
    0x248aa77: pop    rbx
    0x248aa78: ret
    */
    ::xp2::unimplemented(0x248aa60);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234c5f0
const char * AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() {
    /* XP2 assembly
    0x234c5f0: lea    rax,[rip+0xb4b604]        # 2e97bfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24cb>
    0x234c5f7: ret
    */
    ::xp2::unimplemented(0x234c5f0);
}

// XP2 pending 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c600: ret
    */
    ::xp2::unimplemented(0x234c600);
}

// XP2 pending 0x2431cc0
void AdjustFreeCivicBoostFirstTradingPostEachCiv::Destruct() {
    /* XP2 assembly
    0x2431cc0: push   rbx
    0x2431cc1: mov    rbx,rdi
    0x2431cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431cc9: mov    rdi,rbx
    0x2431ccc: pop    rbx
    0x2431ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431cc0);
}

// XP2 pending 0x248afc0
void AdjustFreeCivicBoostFirstTradingPostEachCiv::Construct() {
    /* XP2 assembly
    0x248afc0: push   rbx
    0x248afc1: mov    rbx,rdi
    0x248afc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248afc9: mov    rax,QWORD PTR [rip+0x167d6f8]        # 3b086c8 <vtable for GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv+0xcae80>
    0x248afd0: add    rax,0x10
    0x248afd4: mov    QWORD PTR [rbx],rax
    0x248afd7: pop    rbx
    0x248afd8: ret
    */
    ::xp2::unimplemented(0x248afc0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234c7d0
const char * AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() {
    /* XP2 assembly
    0x234c7d0: lea    rax,[rip+0xb4b489]        # 2e97c60 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2530>
    0x234c7d7: ret
    */
    ::xp2::unimplemented(0x234c7d0);
}

// XP2 pending 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c7e0: ret
    */
    ::xp2::unimplemented(0x234c7e0);
}

// XP2 pending 0x2431d00
void AdjustFreeTechBoostFirstTradingPostEachCiv::Destruct() {
    /* XP2 assembly
    0x2431d00: push   rbx
    0x2431d01: mov    rbx,rdi
    0x2431d04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d09: mov    rdi,rbx
    0x2431d0c: pop    rbx
    0x2431d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2431d00);
}

// XP2 pending 0x248ba80
void AdjustFreeTechBoostFirstTradingPostEachCiv::Construct() {
    /* XP2 assembly
    0x248ba80: push   rbx
    0x248ba81: mov    rbx,rdi
    0x248ba84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248ba89: mov    rax,QWORD PTR [rip+0x1686a60]        # 3b124f0 <vtable for GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv+0xd4b68>
    0x248ba90: add    rax,0x10
    0x248ba94: mov    QWORD PTR [rbx],rax
    0x248ba97: pop    rbx
    0x248ba98: ret
    */
    ::xp2::unimplemented(0x248ba80);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234ecb0
const char * AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234ecb0: lea    rax,[rip+0xb49386]        # 2e9803d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x290d>
    0x234ecb7: ret
    */
    ::xp2::unimplemented(0x234ecb0);
}

// XP2 pending 0x234ecc0
void AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ecc0: ret
    */
    ::xp2::unimplemented(0x234ecc0);
}

// XP2 pending 0x2432120
// XP2 pending 0x2432150
void AdjustPlayerInternationalTradeRouteYieldModifier::Destruct() {
    /* XP2 assembly
    0x2432120: push   rbx
    0x2432121: mov    rbx,rdi
    0x2432124: mov    rax,QWORD PTR [rip+0x16d4bc5]        # 3b06cf0 <vtable for GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier+0xc7eb8>
    0x243212b: add    rax,0x10
    0x243212f: mov    QWORD PTR [rbx],rax
    0x2432132: lea    rdi,[rbx+0x20]
    0x2432136: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243213b: lea    rdi,[rbx+0x8]
    0x243213f: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2432144: mov    rdi,rbx
    0x2432147: pop    rbx
    0x2432148: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432150: push   rbx
    0x2432151: mov    rbx,rdi
    0x2432154: call   1e2efe0 <GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier()@plt>
    0x2432159: mov    rdi,rbx
    0x243215c: pop    rbx
    0x243215d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432120);
}

// XP2 pending 0x2496d20
void AdjustPlayerInternationalTradeRouteYieldModifier::Construct() {
    /* XP2 assembly
    0x2496d20: push   r15
    0x2496d22: push   r14
    0x2496d24: push   rbx
    0x2496d25: mov    rbx,rdi
    0x2496d28: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2496d2d: mov    rax,QWORD PTR [rip+0x166ffbc]        # 3b06cf0 <vtable for GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier+0xc7eb8>
    0x2496d34: add    rax,0x10
    0x2496d38: mov    QWORD PTR [rbx],rax
    0x2496d3b: lea    r14,[rbx+0x8]
    0x2496d3f: mov    rdi,r14
    0x2496d42: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2496d47: lea    rdi,[rbx+0x20]
    0x2496d4b: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2496d50: pop    rbx
    0x2496d51: pop    r14
    0x2496d53: pop    r15
    0x2496d55: ret
    0x2496d56: mov    r15,rax
    0x2496d59: mov    rdi,r14
    0x2496d5c: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2496d61: jmp    2496d66
    0x2496d63: mov    r15,rax
    0x2496d66: mov    rdi,rbx
    0x2496d69: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2496d6e: mov    rdi,r15
    0x2496d71: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2496d20);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234efd0
const char * AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() {
    /* XP2 assembly
    0x234efd0: lea    rax,[rip+0xb490a4]        # 2e9807b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x294b>
    0x234efd7: ret
    */
    ::xp2::unimplemented(0x234efd0);
}

// XP2 pending 0x234efe0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234efe0: ret
    */
    ::xp2::unimplemented(0x234efe0);
}

// XP2 pending 0x2432170
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Destruct() {
    /* XP2 assembly
    0x2432170: push   rbx
    0x2432171: mov    rbx,rdi
    0x2432174: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432179: mov    rdi,rbx
    0x243217c: pop    rbx
    0x243217d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432170);
}

// XP2 pending 0x24972c0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Construct() {
    /* XP2 assembly
    0x24972c0: push   rbx
    0x24972c1: mov    rbx,rdi
    0x24972c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24972c9: mov    rax,QWORD PTR [rip+0x1670b30]        # 3b07e00 <vtable for GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity+0xc8f28>
    0x24972d0: add    rax,0x10
    0x24972d4: mov    QWORD PTR [rbx],rax
    0x24972d7: pop    rbx
    0x24972d8: ret
    */
    ::xp2::unimplemented(0x24972c0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x234f9a0
const char * AdjustPlayerProgressDiffTradeBonus::GetTypeName() {
    /* XP2 assembly
    0x234f9a0: lea    rax,[rip+0xb488bd]        # 2e98264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b34>
    0x234f9a7: ret
    */
    ::xp2::unimplemented(0x234f9a0);
}

// XP2 pending 0x234f9b0
void AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f9b0: ret
    */
    ::xp2::unimplemented(0x234f9b0);
}

// XP2 pending 0x24322b0
void AdjustPlayerProgressDiffTradeBonus::Destruct() {
    /* XP2 assembly
    0x24322b0: push   rbx
    0x24322b1: mov    rbx,rdi
    0x24322b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24322b9: mov    rdi,rbx
    0x24322bc: pop    rbx
    0x24322bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24322b0);
}

// XP2 pending 0x249a880
void AdjustPlayerProgressDiffTradeBonus::Construct() {
    /* XP2 assembly
    0x249a880: push   rbx
    0x249a881: mov    rbx,rdi
    0x249a884: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249a889: mov    rax,QWORD PTR [rip+0x1685878]        # 3b20108 <vtable for GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus+0xe0bf0>
    0x249a890: add    rax,0x10
    0x249a894: mov    QWORD PTR [rbx],rax
    0x249a897: pop    rbx
    0x249a898: ret
    */
    ::xp2::unimplemented(0x249a880);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2350df0
const char * AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() {
    /* XP2 assembly
    0x2350df0: lea    rax,[rip+0xac1e7e]        # 2e12c75 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c5>
    0x2350df7: ret
    */
    ::xp2::unimplemented(0x2350df0);
}

// XP2 pending 0x2350e00
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350e00: ret
    */
    ::xp2::unimplemented(0x2350e00);
}

// XP2 pending 0x2432470
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Destruct() {
    /* XP2 assembly
    0x2432470: push   rbx
    0x2432471: mov    rbx,rdi
    0x2432474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432479: mov    rdi,rbx
    0x243247c: pop    rbx
    0x243247d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432470);
}

// XP2 pending 0x249eb10
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Construct() {
    /* XP2 assembly
    0x249eb10: push   rbx
    0x249eb11: mov    rbx,rdi
    0x249eb14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249eb19: mov    rax,QWORD PTR [rip+0x167a670]        # 3b19190 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute+0xd9508>
    0x249eb20: add    rax,0x10
    0x249eb24: mov    QWORD PTR [rbx],rax
    0x249eb27: add    rbx,0xc
    0x249eb2b: mov    rdi,rbx
    0x249eb2e: pop    rbx
    0x249eb2f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x249eb10);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2350f70
const char * AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName() {
    /* XP2 assembly
    0x2350f70: lea    rax,[rip+0xb47448]        # 2e983bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c8f>
    0x2350f77: ret
    */
    ::xp2::unimplemented(0x2350f70);
}

// XP2 pending 0x2350f80
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350f80: ret
    */
    ::xp2::unimplemented(0x2350f80);
}

// XP2 pending 0x2432490
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Destruct() {
    /* XP2 assembly
    0x2432490: push   rbx
    0x2432491: mov    rbx,rdi
    0x2432494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432499: mov    rdi,rbx
    0x243249c: pop    rbx
    0x243249d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432490);
}

// XP2 pending 0x249f0b0
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Construct() {
    /* XP2 assembly
    0x249f0b0: push   rbx
    0x249f0b1: mov    rbx,rdi
    0x249f0b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249f0b9: mov    rax,QWORD PTR [rip+0x167a668]        # 3b19728 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute+0xd9a00>
    0x249f0c0: add    rax,0x10
    0x249f0c4: mov    QWORD PTR [rbx],rax
    0x249f0c7: add    rbx,0xc
    0x249f0cb: mov    rdi,rbx
    0x249f0ce: pop    rbx
    0x249f0cf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x249f0b0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23510f0
const char * AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName() {
    /* XP2 assembly
    0x23510f0: lea    rax,[rip+0xac1bc0]        # 2e12cb7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1207>
    0x23510f7: ret
    */
    ::xp2::unimplemented(0x23510f0);
}

// XP2 pending 0x2351100
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351100: ret
    */
    ::xp2::unimplemented(0x2351100);
}

// XP2 pending 0x24324b0
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::Destruct() {
    /* XP2 assembly
    0x24324b0: push   rbx
    0x24324b1: mov    rbx,rdi
    0x24324b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324b9: mov    rdi,rbx
    0x24324bc: pop    rbx
    0x24324bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24324b0);
}

// XP2 pending 0x249f650
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::Construct() {
    /* XP2 assembly
    0x249f650: push   rbx
    0x249f651: mov    rbx,rdi
    0x249f654: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249f659: mov    rax,QWORD PTR [rip+0x167caf0]        # 3b1c150 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute+0xdc388>
    0x249f660: add    rax,0x10
    0x249f664: mov    QWORD PTR [rbx],rax
    0x249f667: add    rbx,0xc
    0x249f66b: mov    rdi,rbx
    0x249f66e: pop    rbx
    0x249f66f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x249f650);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2351270
const char * AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() {
    /* XP2 assembly
    0x2351270: lea    rax,[rip+0xb4718e]        # 2e98405 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2cd5>
    0x2351277: ret
    */
    ::xp2::unimplemented(0x2351270);
}

// XP2 pending 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351280: ret
    */
    ::xp2::unimplemented(0x2351280);
}

// XP2 pending 0x24324d0
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Destruct() {
    /* XP2 assembly
    0x24324d0: push   rbx
    0x24324d1: mov    rbx,rdi
    0x24324d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324d9: mov    rdi,rbx
    0x24324dc: pop    rbx
    0x24324dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24324d0);
}

// XP2 pending 0x249fbf0
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Construct() {
    /* XP2 assembly
    0x249fbf0: push   rbx
    0x249fbf1: mov    rbx,rdi
    0x249fbf4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249fbf9: mov    rax,QWORD PTR [rip+0x167fb90]        # 3b1f790 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute+0xdf928>
    0x249fc00: add    rax,0x10
    0x249fc04: mov    QWORD PTR [rbx],rax
    0x249fc07: add    rbx,0xc
    0x249fc0b: mov    rdi,rbx
    0x249fc0e: pop    rbx
    0x249fc0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x249fbf0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23a8000
const char * AdjustPlayerTradeRouteYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x23a8000: lea    rax,[rip+0xaf6ca2]        # 2e9eca9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9579>
    0x23a8007: ret
    */
    ::xp2::unimplemented(0x23a8000);
}

// XP2 pending 0x23a8010
void AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8010: ret
    */
    ::xp2::unimplemented(0x23a8010);
}

// XP2 pending 0x2436370
void AdjustPlayerTradeRouteYieldModifier::Destruct() {
    /* XP2 assembly
    0x2436370: push   rbx
    0x2436371: mov    rbx,rdi
    0x2436374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436379: mov    rdi,rbx
    0x243637c: pop    rbx
    0x243637d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436370);
}

// XP2 pending 0x25906f0
void AdjustPlayerTradeRouteYieldModifier::Construct() {
    /* XP2 assembly
    0x25906f0: push   rbx
    0x25906f1: mov    rbx,rdi
    0x25906f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25906f9: mov    rax,QWORD PTR [rip+0x157f920]        # 3b10020 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier+0xbcca8>
    0x2590700: add    rax,0x10
    0x2590704: mov    QWORD PTR [rbx],rax
    0x2590707: pop    rbx
    0x2590708: ret
    */
    ::xp2::unimplemented(0x25906f0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23514d0
const char * AdjustPlayerTradeRouteYieldPerFollower::GetTypeName() {
    /* XP2 assembly
    0x23514d0: lea    rax,[rip+0xb46f6f]        # 2e98446 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d16>
    0x23514d7: ret
    */
    ::xp2::unimplemented(0x23514d0);
}

// XP2 pending 0x23514e0
void AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23514e0: ret
    */
    ::xp2::unimplemented(0x23514e0);
}

// XP2 pending 0x2432510
void AdjustPlayerTradeRouteYieldPerFollower::Destruct() {
    /* XP2 assembly
    0x2432510: push   rbx
    0x2432511: mov    rbx,rdi
    0x2432514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432519: mov    rdi,rbx
    0x243251c: pop    rbx
    0x243251d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432510);
}

// XP2 pending 0x24a06f0
void AdjustPlayerTradeRouteYieldPerFollower::Construct() {
    /* XP2 assembly
    0x24a06f0: push   rbx
    0x24a06f1: mov    rbx,rdi
    0x24a06f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a06f9: mov    rax,QWORD PTR [rip+0x167b8a8]        # 3b1bfa8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower+0xdc000>
    0x24a0700: add    rax,0x10
    0x24a0704: mov    QWORD PTR [rbx],rax
    0x24a0707: add    rbx,0x8
    0x24a070b: mov    rdi,rbx
    0x24a070e: pop    rbx
    0x24a070f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24a06f0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2351660
const char * AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName() {
    /* XP2 assembly
    0x2351660: lea    rax,[rip+0xb46e13]        # 2e9847a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d4a>
    0x2351667: ret
    */
    ::xp2::unimplemented(0x2351660);
}

// XP2 pending 0x2351670
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351670: ret
    */
    ::xp2::unimplemented(0x2351670);
}

// XP2 pending 0x2432530
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Destruct() {
    /* XP2 assembly
    0x2432530: push   rbx
    0x2432531: mov    rbx,rdi
    0x2432534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432539: mov    rdi,rbx
    0x243253c: pop    rbx
    0x243253d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432530);
}

// XP2 pending 0x24a0c60
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Construct() {
    /* XP2 assembly
    0x24a0c60: push   rbx
    0x24a0c61: mov    rbx,rdi
    0x24a0c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a0c69: mov    rax,QWORD PTR [rip+0x167e6d8]        # 3b1f348 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity+0xdf300>
    0x24a0c70: add    rax,0x10
    0x24a0c74: mov    QWORD PTR [rbx],rax
    0x24a0c77: pop    rbx
    0x24a0c78: ret
    */
    ::xp2::unimplemented(0x24a0c60);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2351910
const char * AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName() {
    /* XP2 assembly
    0x2351910: lea    rax,[rip+0xb46ba9]        # 2e984c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d90>
    0x2351917: ret
    */
    ::xp2::unimplemented(0x2351910);
}

// XP2 pending 0x2351920
void AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351920: ret
    */
    ::xp2::unimplemented(0x2351920);
}

// XP2 pending 0x2432550
void AdjustPlayerTradeRouteYieldPerPathTile::Destruct() {
    /* XP2 assembly
    0x2432550: push   rbx
    0x2432551: mov    rbx,rdi
    0x2432554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432559: mov    rdi,rbx
    0x243255c: pop    rbx
    0x243255d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432550);
}

// XP2 pending 0x24a11f0
void AdjustPlayerTradeRouteYieldPerPathTile::Construct() {
    /* XP2 assembly
    0x24a11f0: push   rbx
    0x24a11f1: mov    rbx,rdi
    0x24a11f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a11f9: mov    rax,QWORD PTR [rip+0x1670ed8]        # 3b120d8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile+0xd1ff0>
    0x24a1200: add    rax,0x10
    0x24a1204: mov    QWORD PTR [rbx],rax
    0x24a1207: add    rbx,0x8
    0x24a120b: mov    rdi,rbx
    0x24a120e: pop    rbx
    0x24a120f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24a11f0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2351aa0
const char * AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeName() {
    /* XP2 assembly
    0x2351aa0: lea    rax,[rip+0xb46a4e]        # 2e984f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2dc5>
    0x2351aa7: ret
    */
    ::xp2::unimplemented(0x2351aa0);
}

// XP2 pending 0x2351ab0
void AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351ab0: ret
    */
    ::xp2::unimplemented(0x2351ab0);
}

// XP2 pending 0x2432570
void AdjustPlayerTradeRouteYieldPerPostInForeignCity::Destruct() {
    /* XP2 assembly
    0x2432570: push   rbx
    0x2432571: mov    rbx,rdi
    0x2432574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432579: mov    rdi,rbx
    0x243257c: pop    rbx
    0x243257d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432570);
}

// XP2 pending 0x24a1760
void AdjustPlayerTradeRouteYieldPerPostInForeignCity::Construct() {
    /* XP2 assembly
    0x24a1760: push   rbx
    0x24a1761: mov    rbx,rdi
    0x24a1764: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a1769: mov    rax,QWORD PTR [rip+0x166d3f8]        # 3b0eb68 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity+0xce9e0>
    0x24a1770: add    rax,0x10
    0x24a1774: mov    QWORD PTR [rbx],rax
    0x24a1777: pop    rbx
    0x24a1778: ret
    */
    ::xp2::unimplemented(0x24a1760);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2351c20
const char * AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName() {
    /* XP2 assembly
    0x2351c20: lea    rax,[rip+0xb4690e]        # 2e98535 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e05>
    0x2351c27: ret
    */
    ::xp2::unimplemented(0x2351c20);
}

// XP2 pending 0x2351c30
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351c30: ret
    */
    ::xp2::unimplemented(0x2351c30);
}

// XP2 pending 0x2432590
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::Destruct() {
    /* XP2 assembly
    0x2432590: push   rbx
    0x2432591: mov    rbx,rdi
    0x2432594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432599: mov    rdi,rbx
    0x243259c: pop    rbx
    0x243259d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432590);
}

// XP2 pending 0x24a1cc0
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::Construct() {
    /* XP2 assembly
    0x24a1cc0: push   rbx
    0x24a1cc1: mov    rbx,rdi
    0x24a1cc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a1cc9: mov    rax,QWORD PTR [rip+0x1666760]        # 3b08430 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity+0xc8208>
    0x24a1cd0: add    rax,0x10
    0x24a1cd4: mov    QWORD PTR [rbx],rax
    0x24a1cd7: pop    rbx
    0x24a1cd8: ret
    */
    ::xp2::unimplemented(0x24a1cc0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23d5940
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23d5940: lea    rax,[rip+0xacdcdf]        # 2ea3626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdef6>
    0x23d5947: ret
    */
    ::xp2::unimplemented(0x23d5940);
}

// XP2 pending 0x23d5950
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5950: ret
    */
    ::xp2::unimplemented(0x23d5950);
}

// XP2 pending 0x2438140
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Destruct() {
    /* XP2 assembly
    0x2438140: push   rbx
    0x2438141: mov    rbx,rdi
    0x2438144: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438149: mov    rdi,rbx
    0x243814c: pop    rbx
    0x243814d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438140);
}

// XP2 pending 0x2607c80
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Construct() {
    /* XP2 assembly
    0x2607c80: push   rbx
    0x2607c81: mov    rbx,rdi
    0x2607c84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2607c89: mov    rax,QWORD PTR [rip+0x15159f0]        # 3b1d680 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic+0xc1598>
    0x2607c90: add    rax,0x10
    0x2607c94: mov    QWORD PTR [rbx],rax
    0x2607c97: pop    rbx
    0x2607c98: ret
    */
    ::xp2::unimplemented(0x2607c80);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23d5bf0
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() {
    /* XP2 assembly
    0x23d5bf0: lea    rax,[rip+0xacda6f]        # 2ea3666 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf36>
    0x23d5bf7: ret
    */
    ::xp2::unimplemented(0x23d5bf0);
}

// XP2 pending 0x23d5c00
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5c00: ret
    */
    ::xp2::unimplemented(0x23d5c00);
}

// XP2 pending 0x2438160
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Destruct() {
    /* XP2 assembly
    0x2438160: push   rbx
    0x2438161: mov    rbx,rdi
    0x2438164: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438169: mov    rdi,rbx
    0x243816c: pop    rbx
    0x243816d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438160);
}

// XP2 pending 0x26081e0
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Construct() {
    /* XP2 assembly
    0x26081e0: push   rbx
    0x26081e1: mov    rbx,rdi
    0x26081e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26081e9: mov    rax,QWORD PTR [rip+0x150ab08]        # 3b12cf8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational+0xb6b70>
    0x26081f0: add    rax,0x10
    0x26081f4: mov    QWORD PTR [rbx],rax
    0x26081f7: pop    rbx
    0x26081f8: ret
    */
    ::xp2::unimplemented(0x26081e0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23547d0
const char * AdjustTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23547d0: lea    rax,[rip+0xabe7cf]        # 2e12fa6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14f6>
    0x23547d7: ret
    */
    ::xp2::unimplemented(0x23547d0);
}

// XP2 pending 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23547e0: ret
    */
    ::xp2::unimplemented(0x23547e0);
}

// XP2 pending 0x2432a70
void AdjustTradeRouteCapacity::Destruct() {
    /* XP2 assembly
    0x2432a70: push   rbx
    0x2432a71: mov    rbx,rdi
    0x2432a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a79: mov    rdi,rbx
    0x2432a7c: pop    rbx
    0x2432a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432a70);
}

// XP2 pending 0x24ad4c0
void AdjustTradeRouteCapacity::Construct() {
    /* XP2 assembly
    0x24ad4c0: push   rbx
    0x24ad4c1: mov    rbx,rdi
    0x24ad4c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ad4c9: mov    rax,QWORD PTR [rip+0x1668900]        # 3b15dd0 <vtable for GameEffects::Effects::AdjustTradeRouteCapacity+0xd4738>
    0x24ad4d0: add    rax,0x10
    0x24ad4d4: mov    QWORD PTR [rbx],rax
    0x24ad4d7: pop    rbx
    0x24ad4d8: ret
    */
    ::xp2::unimplemented(0x24ad4c0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23548b0
const char * AdjustTradeRouteCapacityOnMeeting::GetTypeName() {
    /* XP2 assembly
    0x23548b0: lea    rax,[rip+0xb44052]        # 2e98909 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31d9>
    0x23548b7: ret
    */
    ::xp2::unimplemented(0x23548b0);
}

// XP2 pending 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23548c0: ret
    */
    ::xp2::unimplemented(0x23548c0);
}

// XP2 pending 0x2432a90
void AdjustTradeRouteCapacityOnMeeting::Destruct() {
    /* XP2 assembly
    0x2432a90: push   rbx
    0x2432a91: mov    rbx,rdi
    0x2432a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a99: mov    rdi,rbx
    0x2432a9c: pop    rbx
    0x2432a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432a90);
}

// XP2 pending 0x24ada20
void AdjustTradeRouteCapacityOnMeeting::Construct() {
    /* XP2 assembly
    0x24ada20: push   rbx
    0x24ada21: mov    rbx,rdi
    0x24ada24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ada29: mov    rax,QWORD PTR [rip+0x165d878]        # 3b0b2a8 <vtable for GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting+0xc9b70>
    0x24ada30: add    rax,0x10
    0x24ada34: mov    QWORD PTR [rbx],rax
    0x24ada37: pop    rbx
    0x24ada38: ret
    */
    ::xp2::unimplemented(0x24ada20);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23549a0
const char * AdjustTradeRouteWaterRange::GetTypeName() {
    /* XP2 assembly
    0x23549a0: lea    rax,[rip+0xb43f97]        # 2e9893e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x320e>
    0x23549a7: ret
    */
    ::xp2::unimplemented(0x23549a0);
}

// XP2 pending 0x23549b0
void AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23549b0: ret
    */
    ::xp2::unimplemented(0x23549b0);
}

// XP2 pending 0x2432ab0
void AdjustTradeRouteWaterRange::Destruct() {
    /* XP2 assembly
    0x2432ab0: push   rbx
    0x2432ab1: mov    rbx,rdi
    0x2432ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ab9: mov    rdi,rbx
    0x2432abc: pop    rbx
    0x2432abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432ab0);
}

// XP2 pending 0x24adf80
void AdjustTradeRouteWaterRange::Construct() {
    /* XP2 assembly
    0x24adf80: push   rbx
    0x24adf81: mov    rbx,rdi
    0x24adf84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24adf89: mov    rax,QWORD PTR [rip+0x165a880]        # 3b08810 <vtable for GameEffects::Effects::AdjustTradeRouteWaterRange+0xc7038>
    0x24adf90: add    rax,0x10
    0x24adf94: mov    QWORD PTR [rbx],rax
    0x24adf97: pop    rbx
    0x24adf98: ret
    */
    ::xp2::unimplemented(0x24adf80);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2354a80
const char * AdjustTradeRouteYield::GetTypeName() {
    /* XP2 assembly
    0x2354a80: lea    rax,[rip+0xabe572]        # 2e12ff9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1549>
    0x2354a87: ret
    */
    ::xp2::unimplemented(0x2354a80);
}

// XP2 pending 0x2354a90
void AdjustTradeRouteYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354a90: ret
    */
    ::xp2::unimplemented(0x2354a90);
}

// XP2 pending 0x2432ad0
void AdjustTradeRouteYield::Destruct() {
    /* XP2 assembly
    0x2432ad0: push   rbx
    0x2432ad1: mov    rbx,rdi
    0x2432ad4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ad9: mov    rdi,rbx
    0x2432adc: pop    rbx
    0x2432add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432ad0);
}

// XP2 pending 0x24ae510
void AdjustTradeRouteYield::Construct() {
    /* XP2 assembly
    0x24ae510: push   rbx
    0x24ae511: mov    rbx,rdi
    0x24ae514: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ae519: mov    rax,QWORD PTR [rip+0x165aa50]        # 3b08f70 <vtable for GameEffects::Effects::AdjustTradeRouteYield+0xc76f8>
    0x24ae520: add    rax,0x10
    0x24ae524: mov    QWORD PTR [rbx],rax
    0x24ae527: add    rbx,0xc
    0x24ae52b: mov    rdi,rbx
    0x24ae52e: pop    rbx
    0x24ae52f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24ae510);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23a88e0
const char * AdjustTradeRouteYieldChange::GetTypeName() {
    /* XP2 assembly
    0x23a88e0: lea    rax,[rip+0xa6a732]        # 2e13019 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1569>
    0x23a88e7: ret
    */
    ::xp2::unimplemented(0x23a88e0);
}

// XP2 pending 0x23a88f0
void AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a88f0: push   r15
    0x23a88f2: push   r14
    0x23a88f4: push   rbx
    0x23a88f5: mov    rbx,rdi
    0x23a88f8: lea    rsi,[rip+0xaf02b7]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a88ff: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a8904: lea    rsi,[rip+0xbd7be1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a890b: mov    rdi,rax
    0x23a890e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8913: mov    rdi,rax
    0x23a8916: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23a891b: lea    rsi,[rip+0xa62600]        # 2e0af22 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x182>
    0x23a8922: mov    rdi,rbx
    0x23a8925: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a892a: lea    r14,[rip+0xaef6b2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a8931: mov    rdi,rax
    0x23a8934: mov    rsi,r14
    0x23a8937: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a893c: lea    r15,[rip+0xaf07ad]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23a8943: mov    rdi,rax
    0x23a8946: mov    rsi,r15
    0x23a8949: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a894e: lea    rsi,[rip+0xa625c0]        # 2e0af15 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x175>
    0x23a8955: mov    rdi,rbx
    0x23a8958: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a895d: mov    rdi,rax
    0x23a8960: mov    rsi,r14
    0x23a8963: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8968: mov    rdi,rax
    0x23a896b: mov    rsi,r15
    0x23a896e: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a8973: lea    rsi,[rip+0xaee79a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23a897a: mov    rdi,rbx
    0x23a897d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a8982: lea    rsi,[rip+0xaefd54]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23a8989: mov    rdi,rax
    0x23a898c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a8991: lea    rsi,[rip+0xaefd4e]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23a8998: mov    rdi,rax
    0x23a899b: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23a89a0: mov    rdi,rax
    0x23a89a3: pop    rbx
    0x23a89a4: pop    r14
    0x23a89a6: pop    r15
    0x23a89a8: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    ::xp2::unimplemented(0x23a88f0);
}

// XP2 pending 0x2436430
void AdjustTradeRouteYieldChange::Destruct() {
    /* XP2 assembly
    0x2436430: push   rbx
    0x2436431: mov    rbx,rdi
    0x2436434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436439: mov    rdi,rbx
    0x243643c: pop    rbx
    0x243643d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436430);
}

// XP2 pending 0x2592770
void AdjustTradeRouteYieldChange::Construct() {
    /* XP2 assembly
    0x2592770: push   rbx
    0x2592771: mov    rbx,rdi
    0x2592774: call   1fb6310 <GameEffects::Effects::TradeRouteEffect::TradeRouteEffect()@plt>
    0x2592779: mov    rax,QWORD PTR [rip+0x15790b0]        # 3b0b830 <vtable for GameEffects::Effects::AdjustTradeRouteYieldChange+0xb80f8>
    0x2592780: add    rax,0x10
    0x2592784: mov    QWORD PTR [rbx],rax
    0x2592787: pop    rbx
    0x2592788: ret
    */
    ::xp2::unimplemented(0x2592770);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2354c00
const char * AdjustTradeRouteYieldForDomestic::GetTypeName() {
    /* XP2 assembly
    0x2354c00: lea    rax,[rip+0xabe439]        # 2e13040 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1590>
    0x2354c07: ret
    */
    ::xp2::unimplemented(0x2354c00);
}

// XP2 pending 0x2354c10
void AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354c10: ret
    */
    ::xp2::unimplemented(0x2354c10);
}

// XP2 pending 0x2432af0
void AdjustTradeRouteYieldForDomestic::Destruct() {
    /* XP2 assembly
    0x2432af0: push   rbx
    0x2432af1: mov    rbx,rdi
    0x2432af4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432af9: mov    rdi,rbx
    0x2432afc: pop    rbx
    0x2432afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432af0);
}

// XP2 pending 0x24aeac0
void AdjustTradeRouteYieldForDomestic::Construct() {
    /* XP2 assembly
    0x24aeac0: push   rbx
    0x24aeac1: mov    rbx,rdi
    0x24aeac4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24aeac9: mov    rax,QWORD PTR [rip+0x1664b00]        # 3b135d0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldForDomestic+0xd1cb8>
    0x24aead0: add    rax,0x10
    0x24aead4: mov    QWORD PTR [rbx],rax
    0x24aead7: add    rbx,0xc
    0x24aeadb: mov    rdi,rbx
    0x24aeade: pop    rbx
    0x24aeadf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24aeac0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2354db0
const char * AdjustTradeRouteYieldForInternational::GetTypeName() {
    /* XP2 assembly
    0x2354db0: lea    rax,[rip+0xabe2b6]        # 2e1306d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15bd>
    0x2354db7: ret
    */
    ::xp2::unimplemented(0x2354db0);
}

// XP2 pending 0x2354dc0
void AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354dc0: ret
    */
    ::xp2::unimplemented(0x2354dc0);
}

// XP2 pending 0x2432b10
void AdjustTradeRouteYieldForInternational::Destruct() {
    /* XP2 assembly
    0x2432b10: push   rbx
    0x2432b11: mov    rbx,rdi
    0x2432b14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b19: mov    rdi,rbx
    0x2432b1c: pop    rbx
    0x2432b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432b10);
}

// XP2 pending 0x24af070
void AdjustTradeRouteYieldForInternational::Construct() {
    /* XP2 assembly
    0x24af070: push   rbx
    0x24af071: mov    rbx,rdi
    0x24af074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24af079: mov    rax,QWORD PTR [rip+0x166f4f8]        # 3b1e578 <vtable for GameEffects::Effects::AdjustTradeRouteYieldForInternational+0xdcbc0>
    0x24af080: add    rax,0x10
    0x24af084: mov    QWORD PTR [rbx],rax
    0x24af087: add    rbx,0xc
    0x24af08b: mov    rdi,rbx
    0x24af08e: pop    rbx
    0x24af08f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24af070);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2354f60
const char * AdjustTradeRouteYieldFromOthers::GetTypeName() {
    /* XP2 assembly
    0x2354f60: lea    rax,[rip+0xb43a0e]        # 2e98975 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3245>
    0x2354f67: ret
    */
    ::xp2::unimplemented(0x2354f60);
}

// XP2 pending 0x2354f70
void AdjustTradeRouteYieldFromOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354f70: ret
    */
    ::xp2::unimplemented(0x2354f70);
}

// XP2 pending 0x2432b30
void AdjustTradeRouteYieldFromOthers::Destruct() {
    /* XP2 assembly
    0x2432b30: push   rbx
    0x2432b31: mov    rbx,rdi
    0x2432b34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b39: mov    rdi,rbx
    0x2432b3c: pop    rbx
    0x2432b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432b30);
}

// XP2 pending 0x24af610
void AdjustTradeRouteYieldFromOthers::Construct() {
    /* XP2 assembly
    0x24af610: push   rbx
    0x24af611: mov    rbx,rdi
    0x24af614: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24af619: mov    rax,QWORD PTR [rip+0x1658ac0]        # 3b080e0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldFromOthers+0xc6688>
    0x24af620: add    rax,0x10
    0x24af624: mov    QWORD PTR [rbx],rax
    0x24af627: add    rbx,0xc
    0x24af62b: mov    rdi,rbx
    0x24af62e: pop    rbx
    0x24af62f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24af610);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23550e0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23550e0: lea    rax,[rip+0xb438ba]        # 2e989a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3271>
    0x23550e7: ret
    */
    ::xp2::unimplemented(0x23550e0);
}

// XP2 pending 0x23550f0
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23550f0: ret
    */
    ::xp2::unimplemented(0x23550f0);
}

// XP2 pending 0x2432b50
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Destruct() {
    /* XP2 assembly
    0x2432b50: push   rbx
    0x2432b51: mov    rbx,rdi
    0x2432b54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b59: mov    rdi,rbx
    0x2432b5c: pop    rbx
    0x2432b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2432b50);
}

// XP2 pending 0x24afbb0
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Construct() {
    /* XP2 assembly
    0x24afbb0: push   rbx
    0x24afbb1: mov    rbx,rdi
    0x24afbb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24afbb9: mov    rax,QWORD PTR [rip+0x1664e10]        # 3b149d0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic+0xd2ed8>
    0x24afbc0: add    rax,0x10
    0x24afbc4: mov    QWORD PTR [rbx],rax
    0x24afbc7: add    rbx,0xc
    0x24afbcb: mov    rdi,rbx
    0x24afbce: pop    rbx
    0x24afbcf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24afbb0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23a8bc0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() {
    /* XP2 assembly
    0x23a8bc0: lea    rax,[rip+0xaf61cd]        # 2e9ed94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9664>
    0x23a8bc7: ret
    */
    ::xp2::unimplemented(0x23a8bc0);
}

// XP2 pending 0x23a8bd0
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8bd0: ret
    */
    ::xp2::unimplemented(0x23a8bd0);
}

// XP2 pending 0x2436450
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Destruct() {
    /* XP2 assembly
    0x2436450: push   rbx
    0x2436451: mov    rbx,rdi
    0x2436454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436459: mov    rdi,rbx
    0x243645c: pop    rbx
    0x243645d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436450);
}

// XP2 pending 0x2592d20
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Construct() {
    /* XP2 assembly
    0x2592d20: push   rbx
    0x2592d21: mov    rbx,rdi
    0x2592d24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2592d29: mov    rax,QWORD PTR [rip+0x1583548]        # 3b16278 <vtable for GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational+0xc2a80>
    0x2592d30: add    rax,0x10
    0x2592d34: mov    QWORD PTR [rbx],rax
    0x2592d37: add    rbx,0xc
    0x2592d3b: mov    rdi,rbx
    0x2592d3e: pop    rbx
    0x2592d3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x2592d20);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23a8d40
const char * AdjustTradeRouteYieldToOthers::GetTypeName() {
    /* XP2 assembly
    0x23a8d40: lea    rax,[rip+0xa6a358]        # 2e1309f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15ef>
    0x23a8d47: ret
    */
    ::xp2::unimplemented(0x23a8d40);
}

// XP2 pending 0x23a8d50
void AdjustTradeRouteYieldToOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8d50: ret
    */
    ::xp2::unimplemented(0x23a8d50);
}

// XP2 pending 0x2436470
void AdjustTradeRouteYieldToOthers::Destruct() {
    /* XP2 assembly
    0x2436470: push   rbx
    0x2436471: mov    rbx,rdi
    0x2436474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436479: mov    rdi,rbx
    0x243647c: pop    rbx
    0x243647d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2436470);
}

// XP2 pending 0x25932d0
void AdjustTradeRouteYieldToOthers::Construct() {
    /* XP2 assembly
    0x25932d0: push   rbx
    0x25932d1: mov    rbx,rdi
    0x25932d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25932d9: mov    rax,QWORD PTR [rip+0x1585370]        # 3b18650 <vtable for GameEffects::Effects::AdjustTradeRouteYieldToOthers+0xc4db8>
    0x25932e0: add    rax,0x10
    0x25932e4: mov    QWORD PTR [rbx],rax
    0x25932e7: add    rbx,0xc
    0x25932eb: mov    rdi,rbx
    0x25932ee: pop    rbx
    0x25932ef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x25932d0);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2369cb0
const char * GrantCityRoadToCapital::GetTypeName() {
    /* XP2 assembly
    0x2369cb0: lea    rax,[rip+0xb31131]        # 2e9ade8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56b8>
    0x2369cb7: ret
    */
    ::xp2::unimplemented(0x2369cb0);
}

// XP2 pending 0x2369cc0
void GrantCityRoadToCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369cc0: ret
    */
    ::xp2::unimplemented(0x2369cc0);
}

// XP2 pending 0x24343b0
void GrantCityRoadToCapital::Destruct() {
    /* XP2 assembly
    0x24343b0: push   rbx
    0x24343b1: mov    rbx,rdi
    0x24343b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343b9: mov    rdi,rbx
    0x24343bc: pop    rbx
    0x24343bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24343b0);
}

// XP2 pending 0x24e2f00
void GrantCityRoadToCapital::Construct() {
    /* XP2 assembly
    0x24e2f00: push   rbx
    0x24e2f01: mov    rbx,rdi
    0x24e2f04: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e2f09: mov    rax,QWORD PTR [rip+0x163b690]        # 3b1e5a0 <vtable for GameEffects::Effects::GrantCityRoadToCapital+0xd6828>
    0x24e2f10: add    rax,0x10
    0x24e2f14: mov    QWORD PTR [rbx],rax
    0x24e2f17: pop    rbx
    0x24e2f18: ret
    */
    ::xp2::unimplemented(0x24e2f00);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x2369d60
const char * GrantCityTradingPost::GetTypeName() {
    /* XP2 assembly
    0x2369d60: lea    rax,[rip+0xb310a3]        # 2e9ae0a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56da>
    0x2369d67: ret
    */
    ::xp2::unimplemented(0x2369d60);
}

// XP2 pending 0x2369d70
void GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369d70: ret
    */
    ::xp2::unimplemented(0x2369d70);
}

// XP2 pending 0x24343d0
void GrantCityTradingPost::Destruct() {
    /* XP2 assembly
    0x24343d0: push   rbx
    0x24343d1: mov    rbx,rdi
    0x24343d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343d9: mov    rdi,rbx
    0x24343dc: pop    rbx
    0x24343dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x24343d0);
}

// XP2 pending 0x24e3440
void GrantCityTradingPost::Construct() {
    /* XP2 assembly
    0x24e3440: push   rbx
    0x24e3441: mov    rbx,rdi
    0x24e3444: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e3449: mov    rax,QWORD PTR [rip+0x162a6a8]        # 3b0daf8 <vtable for GameEffects::Effects::GrantCityTradingPost+0xc5ce0>
    0x24e3450: add    rax,0x10
    0x24e3454: mov    QWORD PTR [rbx],rax
    0x24e3457: pop    rbx
    0x24e3458: ret
    */
    ::xp2::unimplemented(0x24e3440);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23dd170
const char * GrantRouteInRadius::GetTypeName() {
    /* XP2 assembly
    0x23dd170: lea    rax,[rip+0xac73cb]        # 2ea4542 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee12>
    0x23dd177: ret
    */
    ::xp2::unimplemented(0x23dd170);
}

// XP2 pending 0x23dd180
void GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd180: ret
    */
    ::xp2::unimplemented(0x23dd180);
}

// XP2 pending 0x2438bc0
void GrantRouteInRadius::Destruct() {
    /* XP2 assembly
    0x2438bc0: push   rbx
    0x2438bc1: mov    rbx,rdi
    0x2438bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438bc9: mov    rdi,rbx
    0x2438bcc: pop    rbx
    0x2438bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438bc0);
}

// XP2 pending 0x261fa80
void GrantRouteInRadius::Construct() {
    /* XP2 assembly
    0x261fa80: push   rbx
    0x261fa81: mov    rbx,rdi
    0x261fa84: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x261fa89: mov    rax,QWORD PTR [rip+0x14fec48]        # 3b1e6d8 <vtable for GameEffects::Effects::GrantRouteInRadius+0xbf8c0>
    0x261fa90: add    rax,0x10
    0x261fa94: mov    QWORD PTR [rbx],rax
    0x261fa97: pop    rbx
    0x261fa98: ret
    */
    ::xp2::unimplemented(0x261fa80);
}

} // namespace c6::trade_effects

namespace c6::trade_effects {

// XP2 pending 0x23dd900
const char * TradeRouteDisable::GetTypeName() {
    /* XP2 assembly
    0x23dd900: lea    rax,[rip+0xac6d0c]        # 2ea4613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeee3>
    0x23dd907: ret
    */
    ::xp2::unimplemented(0x23dd900);
}

// XP2 pending 0x23dd910
void TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd910: ret
    */
    ::xp2::unimplemented(0x23dd910);
}

// XP2 pending 0x2438c60
void TradeRouteDisable::Destruct() {
    /* XP2 assembly
    0x2438c60: push   rbx
    0x2438c61: mov    rbx,rdi
    0x2438c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c69: mov    rdi,rbx
    0x2438c6c: pop    rbx
    0x2438c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2438c60);
}

// XP2 pending 0x2621740
void TradeRouteDisable::Construct() {
    /* XP2 assembly
    0x2621740: push   rbx
    0x2621741: mov    rbx,rdi
    0x2621744: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2621749: mov    rax,QWORD PTR [rip+0x14f1b48]        # 3b13298 <vtable for GameEffects::Effects::TradeRouteDisable+0xb4170>
    0x2621750: add    rax,0x10
    0x2621754: mov    QWORD PTR [rbx],rax
    0x2621757: pop    rbx
    0x2621758: ret
    */
    ::xp2::unimplemented(0x2621740);
}

} // namespace c6::trade_effects
