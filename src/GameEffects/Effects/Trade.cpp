#include "GameEffects/Effects/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <algorithm>

namespace Simulation::TradeEffects {
namespace {
using PlayerEffects::AsInt;

Int whole(Int amount) {
    return static_cast<Int>(static_cast<std::uint32_t>(amount) << 8);
}

Int negative(Int amount) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c520
bool AdjustForbidLandRoute::Initialize(const GameEffects::ArgumentProcessor& args) {
    domestic = args.GetBooleanValue("Domestic", false);
    return true;
}

// Linux XP2 RVA 0x234c580
bool AdjustForbidLandRoute::Apply(GameCore::Player::Trade& player) const {
    if (domestic) player.AddForbidLandRouteDomestic();
    else player.AddForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5b0
bool AdjustForbidLandRoute::Remove(GameCore::Player::Trade& player) const {
    if (domestic) player.RemoveForbidLandRouteDomestic();
    else player.RemoveForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5e0
bool AdjustForbidLandRoute::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23548d0
bool AdjustTradeRouteCapacityOnMeeting::Initialize(const GameEffects::ArgumentProcessor& args) {
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354950
bool AdjustTradeRouteCapacityOnMeeting::Apply(GameCore::Player::Trade& player) const {
    player.ChangeTradeRouteCapacityIncreaseOnMeeting(amount);
    return true;
}

// Linux XP2 RVA 0x2354970
bool AdjustTradeRouteCapacityOnMeeting::Remove(GameCore::Player::Trade& player) const {
    player.ChangeTradeRouteCapacityIncreaseOnMeeting(Simulation::TradeEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x2354990
bool AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23549c0
bool AdjustTradeRouteWaterRange::Initialize(const GameEffects::ArgumentProcessor& args) {
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354a40
bool AdjustTradeRouteWaterRange::Apply(GameCore::Player::Trade& player) const {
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
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Initialize(const GameEffects::ArgumentProcessor& args) {
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c690
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Apply(GameCore::Player::Trade& player) const {
    player.ChangeFreeCivicBoostFirstTradingPostEachCiv(amount);
    return true;
}

// Linux XP2 RVA 0x234c6b0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Remove(GameCore::Player::Trade& player) const {
    player.ChangeFreeCivicBoostFirstTradingPostEachCiv(Simulation::TradeEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x234c6d0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x234c7f0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(const GameEffects::ArgumentProcessor& args) {
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c870
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Apply(GameCore::Player::Trade& player) const {
    player.ChangeFreeTechBoostFirstTradingPostEachCiv(amount);
    return true;
}

// Linux XP2 RVA 0x234c890
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Remove(GameCore::Player::Trade& player) const {
    player.ChangeFreeTechBoostFirstTradingPostEachCiv(Simulation::TradeEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x234c8b0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23547f0
bool AdjustTradeRouteCapacity::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2354870
bool AdjustTradeRouteCapacity::Apply(GameCore::Player::Trade& player, const GameCore::Trade::Manager& game) const {
    player.ChangeCapacity(game, amount);
    return true;
}

// Linux XP2 RVA 0x2354890
bool AdjustTradeRouteCapacity::Remove(GameCore::Player::Trade& player, const GameCore::Trade::Manager& game) const {
    player.ChangeCapacity(game, Simulation::TradeEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dd920
bool TradeRouteDisable::Initialize(const Simulation::TradeEffects::Arguments& args) {
    majors = args.international_majors;
    minors = args.international_minors;
    domestic = args.domestic;
    return true;
}

// Linux XP2 RVA 0x23dd9e0
bool TradeRouteDisable::Apply(GameCore::Player::Trade& player, GameCore::Trade::Manager& game) const {
    if (majors) player.ChangeInternationalMajorsTradeDisabledCount(game, 1);
    if (minors) player.ChangeInternationalMinorsTradeDisabledCount(game, 1);
    if (domestic) player.ChangeDomesticTradeDisabledCount(game, 1);
    return true;
}

// Linux XP2 RVA 0x23dda50
bool TradeRouteDisable::Remove(GameCore::Player::Trade& player, GameCore::Trade::Manager& game) const {
    if (majors) player.ChangeInternationalMajorsTradeDisabledCount(game, -1);
    if (minors) player.ChangeInternationalMinorsTradeDisabledCount(game, -1);
    if (domestic) player.ChangeDomesticTradeDisabledCount(game, -1);
    return true;
}

// Linux XP2 RVA 0x2369cd0
bool GrantCityRoadToCapital::Apply(const GameCore::City::Instance& city, GameCore::Trade::Manager& trade,
                                   GameCore::Map::Route::Builder& routes) const {
    const auto& world = routes.map.build.game;
    const auto& game = world.grants.game;
    const auto owner = city.GetOwner();
    if (!game.map) return false;
    for (const auto id : game.players.at(owner).city_order) {
        const auto& candidate = world.players.at(owner).cities.at(id);
        if (!candidate.IsCapital()) continue;
        routes.PlaceRouteForPlayer(trade, &city.GetTrade(), &candidate.GetTrade(), city.GetOwner());
        break;
    }
    return false;
}

// Linux XP2 RVA 0x2369d40
bool GrantCityRoadToCapital::Remove() const { return false; }

// Linux XP2 RVA 0x2369d50
bool GrantCityRoadToCapital::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2369d80
bool GrantCityTradingPost::Apply(GameCore::City::Instance& city, GameCore::Trade::Manager* game) const {
    city.EditTrade().SetHasConstructedTradingPost(city.GetOwner(), true, game);
    return false;
}

// Linux XP2 RVA 0x2369dc0
bool GrantCityTradingPost::Remove() const { return false; }

// Linux XP2 RVA 0x2369dd0
bool GrantCityTradingPost::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23dd190
bool GrantRouteInRadius::Initialize(const Simulation::TradeEffects::Arguments& args) {
    radius = Simulation::PlayerEffects::AsInt(args.radius_q8);
    route = args.route;
    return true;
}

// Linux XP2 RVA 0x23dd250
bool GrantRouteInRadius::Apply(const GameCore::Map::IInstance::Plot* center, GameCore::Map::Route::Builder& routes) const {
    if (static_cast<unsigned>(route) >= routes.definitions.size()) return true;
    const Simulation::TradeEffects::Int value = routes.definitions[route].GetPlacementValue();
    if (!center) return true;
    auto& build = routes.map.build;
    const auto& rules = build.yields;
    for (Simulation::TradeEffects::Int dr = -radius; dr <= radius; ++dr) {
        for (Simulation::TradeEffects::Int dq = -radius; dq <= radius; ++dq) {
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
bool AdjustCityTradeRouteYieldForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348110
bool AdjustCityTradeRouteYieldForDomestic::Apply(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x2348160
bool AdjustCityTradeRouteYieldForDomestic::Remove(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x23481d0
bool AdjustCityTradeRouteYieldForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348290
bool AdjustCityTradeRouteYieldForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x23482e0
bool AdjustCityTradeRouteYieldForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x2348350
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348410
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348460
bool AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return true;
}

// Linux XP2 RVA 0x23484d0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348590
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x23485e0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x2348650
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348710
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x2348760
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x23487d0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348890
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x23488e0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x2348950
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348a10
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348a60
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return true;
}

// Linux XP2 RVA 0x2348ad0
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348b90
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348be0
bool AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return true;
}

// Linux XP2 RVA 0x2348c50
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2348d10
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2348d60
bool AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return true;
}

// Linux XP2 RVA 0x2349070
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349130
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(amount)));
    return true;
}

// Linux XP2 RVA 0x2349180
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::whole(-amount)));
    return true;
}

// Linux XP2 RVA 0x23496d0
bool AdjustCityYieldPerMajorTradePartner::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2349790
bool AdjustCityYieldPerMajorTradePartner::Apply(GameCore::City::Trade& target) const {
    target.ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23497e0
bool AdjustCityYieldPerMajorTradePartner::Remove(GameCore::City::Trade& target) const {
    target.ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return true;
}

// Linux XP2 RVA 0x2354f80
bool AdjustTradeRouteYieldFromOthers::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2355040
bool AdjustTradeRouteYieldFromOthers::Apply(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2355090
bool AdjustTradeRouteYieldFromOthers::Remove(GameCore::City::Trade& target) const {
    target.ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return false;
}

// Linux XP2 RVA 0x23a8d60
bool AdjustTradeRouteYieldToOthers::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    domestic = args.domestic;
    return true;
}

// Linux XP2 RVA 0x23a8e50
bool AdjustTradeRouteYieldToOthers::Apply(GameCore::City::Trade& target) const {
    if (domestic) target.ChangeFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    else target.ChangeFlatYieldBonusToOthers(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a8ec0
bool AdjustTradeRouteYieldToOthers::Remove(GameCore::City::Trade& target) const {
    if (domestic) target.ChangeFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    else target.ChangeFlatYieldBonusToOthers(GameCore::YieldTypes{yield}, GameCore::FixedPoint::FromRaw(Simulation::TradeEffects::negative(amount_q8)));
    return false;
}

// Linux XP2 RVA 0x23a89b0
bool AdjustTradeRouteYieldChange::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    destination = args.affect_destination;
    origin = args.affect_origin;
    yield = args.yield;
    return yield != -1 && (destination || origin);
}

// Linux XP2 RVA 0x23a8ae0
bool AdjustTradeRouteYieldChange::Apply(GameCore::Trade::Route& target) const {
    if (origin) target.AdjustOriginYieldAmount(yield, Simulation::TradeEffects::whole(amount));
    if (destination) target.AdjustDestinationYieldAmount(yield, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x23a8b50
bool AdjustTradeRouteYieldChange::Remove(GameCore::Trade::Route& target) const {
    if (origin) target.AdjustOriginYieldAmount(yield, Simulation::TradeEffects::whole(-amount));
    if (destination) target.AdjustDestinationYieldAmount(yield, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2347c30
bool AdjustCityStateTradeRouteDistrictYield::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2347cf0
bool AdjustCityStateTradeRouteDistrictYield::Apply(GameCore::Player::Trade& target) const {
    target.ChangeCityStateDistrictTradeRouteBonus(yield, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x2347d40
bool AdjustCityStateTradeRouteDistrictYield::Remove(GameCore::Player::Trade& target) const {
    target.ChangeCityStateDistrictTradeRouteBonus(yield, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2347db0
bool AdjustCityStateTradeRouteFlatYield::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2347e70
bool AdjustCityStateTradeRouteFlatYield::Apply(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForCityState(yield, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x2347ec0
bool AdjustCityStateTradeRouteFlatYield::Remove(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForCityState(yield, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2354aa0
bool AdjustTradeRouteYield::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = Simulation::TradeEffects::whole(Simulation::PlayerEffects::AsInt(args.amount_q8));
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354b60
bool AdjustTradeRouteYield::Apply(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonus(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354bb0
bool AdjustTradeRouteYield::Remove(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonus(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2354c20
bool AdjustTradeRouteYieldForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = Simulation::TradeEffects::whole(Simulation::PlayerEffects::AsInt(args.amount_q8));
    intercontinental = args.intercontinental;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354d10
bool AdjustTradeRouteYieldForDomestic::Apply(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, intercontinental, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354d60
bool AdjustTradeRouteYieldForDomestic::Remove(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForDomestic(yield, intercontinental, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2354dd0
bool AdjustTradeRouteYieldForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    intercontinental = args.intercontinental;
    amount_q8 = Simulation::TradeEffects::whole(Simulation::PlayerEffects::AsInt(args.amount_q8));
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2354ec0
bool AdjustTradeRouteYieldForInternational::Apply(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, intercontinental, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2354f10
bool AdjustTradeRouteYieldForInternational::Remove(GameCore::Player::Trade& target) const {
    target.ChangeFlatYieldBonusForInternational(yield, intercontinental, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2355100
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23551c0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Apply(GameCore::Player::Trade& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForDomestic(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2355210
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Remove(GameCore::Player::Trade& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForDomestic(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23a8be0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a8ca0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Apply(GameCore::Player::Trade& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForInternational(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a8cf0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Remove(GameCore::Player::Trade& target) const {
    target.ChangePerSpecialtyDistrictYieldBonusForInternational(yield, Simulation::TradeEffects::negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2350e10
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2350ed0
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Apply(GameCore::Player::Trade& target) const {
    target.ChangeDestinationYieldForAllyRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2350f20
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Remove(GameCore::Player::Trade& target) const {
    target.ChangeDestinationYieldForAllyRoute(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2350f90
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351050
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Apply(GameCore::Player::Trade& target) const {
    target.ChangeDestinationYieldForSuzerainRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23510a0
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Remove(GameCore::Player::Trade& target) const {
    target.ChangeDestinationYieldForSuzerainRoute(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2351110
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23511d0
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Apply(GameCore::Player::Trade& target) const {
    target.ChangeOriginYieldForAllyRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x2351220
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Remove(GameCore::Player::Trade& target) const {
    target.ChangeOriginYieldForAllyRoute(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x2351290
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351350
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Apply(GameCore::Player::Trade& target) const {
    target.ChangeOriginYieldForSuzerainRoute(yield, amount_q8);
    return false;
}

// Linux XP2 RVA 0x23513a0
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Remove(GameCore::Player::Trade& target) const {
    target.ChangeOriginYieldForSuzerainRoute(yield, Simulation::TradeEffects::negative(amount_q8));
    return false;
}

// Linux XP2 RVA 0x23514f0
bool AdjustPlayerTradeRouteYieldPerFollower::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23515b0
bool AdjustPlayerTradeRouteYieldPerFollower::Apply(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerFollower(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2351600
bool AdjustPlayerTradeRouteYieldPerFollower::Remove(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerFollower(yield, Simulation::TradeEffects::negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2351930
bool AdjustPlayerTradeRouteYieldPerPathTile::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount_q8 = args.amount_q8;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23519f0
bool AdjustPlayerTradeRouteYieldPerPathTile::Apply(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerPathTile(yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x2351a40
bool AdjustPlayerTradeRouteYieldPerPathTile::Remove(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerPathTile(yield, Simulation::TradeEffects::negative(amount_q8));
    return true;
}

// Linux XP2 RVA 0x2351ac0
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351b80
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Apply(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerTradingPostInForeignCity(yield, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351bd0
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Remove(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerTradingPostInForeignCity(yield, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2351c40
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2351d00
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Apply(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerTradingPostInOwnCity(yield, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351d50
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Remove(GameCore::Player::Trade& target) const {
    target.ChangeYieldPerTradingPostInOwnCity(yield, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x234f9c0
bool AdjustPlayerProgressDiffTradeBonus::Initialize(Simulation::TradeEffects::Int tech_civics_per_yield_q8) {
    divisor = Simulation::PlayerEffects::AsInt(tech_civics_per_yield_q8);
    return true;
}

// Linux XP2 RVA 0x234fa40
bool AdjustPlayerProgressDiffTradeBonus::Apply(GameCore::Player::Trade& target) const {
    target.ChangeYieldBonusForProgressDifference(divisor);
    return true;
}

// Linux XP2 RVA 0x234fa60
bool AdjustPlayerProgressDiffTradeBonus::Remove(GameCore::Player::Trade& target) const {
    target.ChangeYieldBonusForProgressDifference(-divisor);
    return true;
}

// Linux XP2 RVA 0x234eff0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x234f0e0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Apply(GameCore::Player::Trade& target) const {
    target.ChangeInternationalYieldPerImprovementAtOrigin(yield, improvement, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x234f130
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Remove(GameCore::Player::Trade& target) const {
    target.ChangeInternationalYieldPerImprovementAtOrigin(yield, improvement, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x2351680
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23517d0
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Apply(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerImprovementAtDestination(yield, improvement, Simulation::TradeEffects::whole(amount));
    if (origin) target.ChangeOriginYieldPerImprovementAtDestination(yield, improvement, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x2351870
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Remove(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerImprovementAtDestination(yield, improvement, Simulation::TradeEffects::whole(-amount));
    if (origin) target.ChangeOriginYieldPerImprovementAtDestination(yield, improvement, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23d5960
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d5ab0
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Apply(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForDomestic(yield, terrain, Simulation::TradeEffects::whole(amount));
    if (origin) target.ChangeOriginYieldPerTerrainForDomestic(yield, terrain, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x23d5b50
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Remove(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForDomestic(yield, terrain, Simulation::TradeEffects::whole(-amount));
    if (origin) target.ChangeOriginYieldPerTerrainForDomestic(yield, terrain, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23d5c10
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d5d60
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Apply(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForInternational(yield, terrain, Simulation::TradeEffects::whole(amount));
    if (origin) target.ChangeOriginYieldPerTerrainForInternational(yield, terrain, Simulation::TradeEffects::whole(amount));
    return true;
}

// Linux XP2 RVA 0x23d5e00
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Remove(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldPerTerrainForInternational(yield, terrain, Simulation::TradeEffects::whole(-amount));
    if (origin) target.ChangeOriginYieldPerTerrainForInternational(yield, terrain, Simulation::TradeEffects::whole(-amount));
    return true;
}

// Linux XP2 RVA 0x23a8020
bool AdjustPlayerTradeRouteYieldModifier::Initialize(const Simulation::TradeEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    origin = args.origin;
    destination = args.destination;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23a8130
bool AdjustPlayerTradeRouteYieldModifier::Apply(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldModifier(yield, Simulation::TradeEffects::whole(amount) / 100);
    if (origin) target.ChangeOriginYieldModifier(yield, Simulation::TradeEffects::whole(amount) / 100);
    return true;
}

// Linux XP2 RVA 0x23a8200
bool AdjustPlayerTradeRouteYieldModifier::Remove(GameCore::Player::Trade& target) const {
    if (destination) target.ChangeDestinationYieldModifier(yield, Simulation::TradeEffects::whole(-amount) / 100);
    if (origin) target.ChangeOriginYieldModifier(yield, Simulation::TradeEffects::whole(-amount) / 100);
    return true;
}

// Linux XP2 RVA 0x2496d20
AdjustPlayerInternationalTradeRouteYieldModifier::AdjustPlayerInternationalTradeRouteYieldModifier() = default;

// Linux XP2 RVA 0x234ecd0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    ArgumentProcessor::ArgumentIndexList yields;
    const auto end = args.GetDefinitionIndices("YieldType", GameCore::Definitions::GetYieldDefinitions(), yields);
    m_Yields.clear();
    m_Yields.reserve(yields.size());
    for (auto it = yields.begin(); it != end; ++it)
        m_Yields.push_back(GameCore::YieldTypes(*it));

    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_Amounts.push_back(GameCore::FixedPoint::FromRaw(*it));
    return true;
}

// Linux XP2 RVA 0x234ee10
bool AdjustPlayerInternationalTradeRouteYieldModifier::Apply(PlayerReference player) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i >= m_Amounts.size()) continue;
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalYieldModifier(static_cast<int>(m_Yields[i]), m_Amounts[i].GetRaw() / 100);
    }
    return true;
}

// Linux XP2 RVA 0x234eef0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Remove(PlayerReference player) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i >= m_Amounts.size()) continue;
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalYieldModifier(static_cast<int>(m_Yields[i]),
            Simulation::TradeEffects::negative(m_Amounts[i].GetRaw()) / 100);
    }
    return true;
}

// Linux XP2 RVA 0x2347c10
const char* AdjustCityStateTradeRouteDistrictYield::GetTypeName() { return "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_DISTRICT_YIELD"; }

// Linux XP2 RVA 0x2347c20
void AdjustCityStateTradeRouteDistrictYield::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2347d90
const char* AdjustCityStateTradeRouteFlatYield::GetTypeName() { return "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_FLAT_YIELD"; }

// Linux XP2 RVA 0x2347da0
void AdjustCityStateTradeRouteFlatYield::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348030
const char* AdjustCityTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2348040
void AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23481b0
const char* AdjustCityTradeRouteYieldForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23481c0
void AdjustCityTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348330
const char* AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_LUXURY_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348340
void AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23484b0
const char* AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23484c0
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348630
const char* AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348640
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23487b0
const char* AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_BONUS_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348930
const char* AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_BONUS_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348940
void AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348ab0
const char* AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_LUXURY_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348ac0
void AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348c30
const char* AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_STRATEGIC_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348c40
void AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2349050
const char* AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_FROM_FOREIGN_TRADE_ROUTES_PASSING_THROUGH"; }

// Linux XP2 RVA 0x2349060
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23496b0
const char* AdjustCityYieldPerMajorTradePartner::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_MAJOR_TRADE_PARTNER"; }

// Linux XP2 RVA 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234c500
const char* AdjustForbidLandRoute::GetTypeName() { return "EFFECT_ADJUST_FORBID_LAND_ROUTE"; }

// Linux XP2 RVA 0x234c510
void AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234c5f0
const char* AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234c7d0
const char* AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234ecb0
const char* AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234ecc0
void AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234efd0
const char* AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_ORIGIN_CITY"; }

// Linux XP2 RVA 0x234efe0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234f9a0
const char* AdjustPlayerProgressDiffTradeBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROGRESS_DIFF_TRADE_BONUS"; }

// Linux XP2 RVA 0x234f9b0
void AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2350df0
const char* AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE"; }

// Linux XP2 RVA 0x2350e00
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2350f70
const char* AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2350f80
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23510f0
const char* AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE"; }

// Linux XP2 RVA 0x2351100
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351270
const char* AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23a8000
const char* AdjustPlayerTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a8010
void AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23514d0
const char* AdjustPlayerTradeRouteYieldPerFollower::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_FOLLOWER"; }

// Linux XP2 RVA 0x23514e0
void AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351660
const char* AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_TARGET_CITY"; }

// Linux XP2 RVA 0x2351670
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351910
const char* AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_PATH_TILE"; }

// Linux XP2 RVA 0x2351920
void AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351aa0
const char* AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_POST_IN_FOREIGN_CITY"; }

// Linux XP2 RVA 0x2351ab0
void AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351c20
const char* AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_POST_IN_OWN_CITY"; }

// Linux XP2 RVA 0x2351c30
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23d5940
const char* AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23d5950
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23d5bf0
const char* AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23d5c00
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23547d0
const char* AdjustTradeRouteCapacity::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23548b0
const char* AdjustTradeRouteCapacityOnMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_CAPACITY_ON_MEETING"; }

// Linux XP2 RVA 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23549a0
const char* AdjustTradeRouteWaterRange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_WATER_RANGE"; }

// Linux XP2 RVA 0x23549b0
void AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2354a80
const char* AdjustTradeRouteYield::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD"; }

// Linux XP2 RVA 0x2354a90
void AdjustTradeRouteYield::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23a88e0
const char* AdjustTradeRouteYieldChange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a88f0
void AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("AffectDestination")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("AffectOrigin")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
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

// Linux XP2 RVA 0x2354c00
const char* AdjustTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2354c10
void AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2354db0
const char* AdjustTradeRouteYieldForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2354dc0
void AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2354f60
const char* AdjustTradeRouteYieldFromOthers::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FROM_OTHERS"; }

// Linux XP2 RVA 0x2354f70
void AdjustTradeRouteYieldFromOthers::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23550e0
const char* AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23550f0
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23a8bc0
const char* AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23a8bd0
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23a8d40
const char* AdjustTradeRouteYieldToOthers::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS"; }

// Linux XP2 RVA 0x23a8d50
void AdjustTradeRouteYieldToOthers::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2369cb0
const char* GrantCityRoadToCapital::GetTypeName() { return "EFFECT_GRANT_CITY_ROAD_TO_CAPITAL"; }

// Linux XP2 RVA 0x2369cc0
void GrantCityRoadToCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2369d60
const char* GrantCityTradingPost::GetTypeName() { return "EFFECT_GRANT_CITY_TRADING_POST"; }

// Linux XP2 RVA 0x2369d70
void GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23dd170
const char* GrantRouteInRadius::GetTypeName() { return "EFFECT_GRANT_ROUTE_IN_RADIUS"; }

// Linux XP2 RVA 0x23dd180
void GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23dd900
const char* TradeRouteDisable::GetTypeName() { return "EFFECT_TRADE_ROUTE_DISABLE"; }

// Linux XP2 RVA 0x23dd910
void TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo&) {}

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

} // namespace GameEffects::Effects
