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
