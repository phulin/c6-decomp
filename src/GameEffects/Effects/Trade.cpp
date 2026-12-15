#include "GameEffects/Effects/Trade.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <algorithm>

namespace Simulation::TradeEffects {
namespace {
Int negative(Int amount) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

}

namespace GameEffects::Effects {
namespace {
GameCore::Trade::Manager* TradeManager(PlayerReference player) {
    auto* upkeep = player->active_upkeep();
    return upkeep && upkeep->trade ? &upkeep->trade->manager : nullptr;
}
} // namespace

// Linux XP2 RVA 0x234c520
bool AdjustForbidLandRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Domestic = args.GetBooleanValue("Domestic", false);
    return true;
}

// Linux XP2 RVA 0x234c580
bool AdjustForbidLandRoute::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (m_Domestic) trade->AddForbidLandRouteDomestic();
    else trade->AddForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5b0
bool AdjustForbidLandRoute::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (m_Domestic) trade->RemoveForbidLandRouteDomestic();
    else trade->RemoveForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5e0
bool AdjustForbidLandRoute::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23548d0
bool AdjustTradeRouteCapacityOnMeeting::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354950
bool AdjustTradeRouteCapacityOnMeeting::Apply(PlayerReference player) {
    player->EditTrade()->ChangeTradeRouteCapacityIncreaseOnMeeting(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354970
bool AdjustTradeRouteCapacityOnMeeting::Remove(PlayerReference player) {
    player->EditTrade()->ChangeTradeRouteCapacityIncreaseOnMeeting(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2354990
bool AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23549c0
bool AdjustTradeRouteWaterRange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354a40
bool AdjustTradeRouteWaterRange::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeExtraWaterRangeRefuel(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354a60
bool AdjustTradeRouteWaterRange::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x2354a70
bool AdjustTradeRouteWaterRange::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234c610
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c690
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Apply(PlayerReference player) {
    player->EditTrade()->ChangeFreeCivicBoostFirstTradingPostEachCiv(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c6b0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Remove(PlayerReference player) {
    player->EditTrade()->ChangeFreeCivicBoostFirstTradingPostEachCiv(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234c6d0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x234c7f0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c870
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Apply(PlayerReference player) {
    player->EditTrade()->ChangeFreeTechBoostFirstTradingPostEachCiv(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c890
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Remove(PlayerReference player) {
    player->EditTrade()->ChangeFreeTechBoostFirstTradingPostEachCiv(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234c8b0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23547f0
bool AdjustTradeRouteCapacity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354870
bool AdjustTradeRouteCapacity::Apply(PlayerReference player) {
    player->EditTrade()->ChangeOutgoingRouteCapacity(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354890
bool AdjustTradeRouteCapacity::Remove(PlayerReference player) {
    player->EditTrade()->ChangeOutgoingRouteCapacity(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dd920
bool TradeRouteDisable::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_DisableInternationalMajor = args.GetBooleanValue("InternationalMajors", false);
    m_DisableInternationalMinor = args.GetBooleanValue("InternationalMinors", false);
    m_DisableDomestic = args.GetBooleanValue("Domestic", false);
    return true;
}

// Linux XP2 RVA 0x23dd9e0
bool TradeRouteDisable::Apply(PlayerReference player) {
    auto* manager = TradeManager(player);
    if (!manager && (m_DisableInternationalMajor || m_DisableInternationalMinor || m_DisableDomestic)) return false;
    if (m_DisableInternationalMajor) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalMajorsTradeDisabledCount(*manager, 1);
    }
    if (m_DisableInternationalMinor) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalMinorsTradeDisabledCount(*manager, 1);
    }
    if (m_DisableDomestic) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDomesticTradeDisabledCount(*manager, 1);
    }
    return true;
}

// Linux XP2 RVA 0x23dda50
bool TradeRouteDisable::Remove(PlayerReference player) {
    auto* manager = TradeManager(player);
    if (!manager && (m_DisableInternationalMajor || m_DisableInternationalMinor || m_DisableDomestic)) return false;
    if (m_DisableInternationalMajor) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalMajorsTradeDisabledCount(*manager, -1);
    }
    if (m_DisableInternationalMinor) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeInternationalMinorsTradeDisabledCount(*manager, -1);
    }
    if (m_DisableDomestic) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDomesticTradeDisabledCount(*manager, -1);
    }
    return true;
}

// Linux XP2 RVA 0x2369cd0
bool GrantCityRoadToCapital::Apply(CityReference city) {
    const auto owner = city->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(owner));
    auto* trade = TradeManager(&player);
    if (!trade || !trade->city_roster) return false;
    auto* map = trade->city_roster->grants.game.EditMap();
    if (!map) return false;
    const auto* capital = Simulation::Elimination::World::GetCapitalCity(player, *trade->city_roster, owner);
    if (capital) {
        auto* routes = map->GetRouteBuilder();
        if (routes) routes->PlaceRouteForPlayer(*trade, &city->GetTrade(), &capital->GetTrade(), city->GetOwner());
    }
    return false;
}

// Linux XP2 RVA 0x2369d40
bool GrantCityRoadToCapital::Remove(CityReference) {
    return false;
}

// Linux XP2 RVA 0x2369d50
bool GrantCityRoadToCapital::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2369d80
bool GrantCityTradingPost::Apply(CityReference city) {
    auto& trade = city->EditTrade();
    const auto owner = city->GetOwner();
    auto& player = GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes(owner));
    trade.SetHasConstructedTradingPost(owner, true, TradeManager(&player));
    return false;
}

// Linux XP2 RVA 0x2369dc0
bool GrantCityTradingPost::Remove(CityReference) {
    return false;
}

// Linux XP2 RVA 0x2369dd0
bool GrantCityTradingPost::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23dd190
bool GrantRouteInRadius::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iRadius = GameCore::FixedPoint::AsInt(args.GetNumericValue("Radius", 0));
    m_eRoute = GameCore::RouteTypes(
        args.GetDefinitionIndex("RouteType", GameCore::Definitions::GetRouteDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23dd250
bool GrantRouteInRadius::Apply(const ModifierObjectReference& object, int) {
    const auto& definitions = GameCore::Definitions::GetRouteDefinitions();
    const auto* definition = definitions.Find(static_cast<unsigned>(m_eRoute));
    if (!definition) return true;
    const int value = definition->GetPlacementValue();
    auto* subject = object ? object->QueryInterface<IPlotInterface>() : nullptr;
    auto* center = subject ? subject->GetPlot() : nullptr;
    if (!center) return true;
    auto& map = center->EditMap();
    const auto location = center->plot.GetLocation();
    for (int dr = -m_iRadius; dr <= m_iRadius; ++dr) {
        for (int dq = -m_iRadius; dq <= m_iRadius; ++dq) {
            const auto& rules = map.build.yields;
            const auto* plot = map.grid.EditPlotFromDeltaWithRangeCheck(location, dq, dr, m_iRadius);
            if (!plot) continue;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.impassable) continue;
            if (tile.IsWater(rules.defs)) {
                const auto& city = map.build.game.plots.at(plot->index);
                if (!city.HasCityAttributes() || !city.AreAllDomainsValid(4)) continue;
            }
            auto* routes = map.GetRouteBuilder();
            if (!routes) return true;
            const auto old = routes->map.routes.at(plot->index).GetRouteType();
            if (old != -1) {
                const auto* existing = definitions.Find(old);
                if (!existing || existing->GetPlacementValue() >= value) continue;
            }
            routes->SetRouteType(plot, static_cast<int>(m_eRoute), rules.plots.at(center->plot.index).GetOwner());
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dd450
bool GrantRouteInRadius::Remove(const ModifierObjectReference&, int) {
    return false;
}

// Linux XP2 RVA 0x2348050
bool AdjustCityTradeRouteYieldForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348110
bool AdjustCityTradeRouteYieldForDomestic::Apply(CityReference city) {
    city->EditTrade().ChangeFlatYieldBonusForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2348160
bool AdjustCityTradeRouteYieldForDomestic::Remove(CityReference city) {
    city->EditTrade().ChangeFlatYieldBonusForDomestic(m_YieldType, GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x23481d0
bool AdjustCityTradeRouteYieldForInternational::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348290
bool AdjustCityTradeRouteYieldForInternational::Apply(CityReference city) {
    city->EditTrade().ChangeFlatYieldBonusForInternational(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23482e0
bool AdjustCityTradeRouteYieldForInternational::Remove(CityReference city) {
    city->EditTrade().ChangeFlatYieldBonusForInternational(m_YieldType, GameCore::FixedPoint(-m_Amount));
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
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348590
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Apply(CityReference city) {
    city->EditTrade().ChangeYieldPerDestinationStrategicResourceForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23485e0
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Remove(CityReference city) {
    city->EditTrade().ChangeYieldPerDestinationStrategicResourceForDomestic(m_YieldType, GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x2348650
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348710
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Apply(CityReference city) {
    city->EditTrade().ChangeYieldPerDestinationStrategicResourceForInternational(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2348760
bool AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Remove(CityReference city) {
    city->EditTrade().ChangeYieldPerDestinationStrategicResourceForInternational(m_YieldType, GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x23487d0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348890
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Apply(CityReference city) {
    city->EditTrade().ChangeYieldPerLocalBonusResourceForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23488e0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Remove(CityReference city) {
    city->EditTrade().ChangeYieldPerLocalBonusResourceForDomestic(m_YieldType, GameCore::FixedPoint(-m_Amount));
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
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349130
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Apply(CityReference city) {
    city->EditTrade().ChangeYieldFromForeignRoutesPassingThrough(m_eYield, GameCore::FixedPoint(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2349180
bool AdjustCityYieldFromForeignTradeRoutesPassingThrough::Remove(CityReference city) {
    city->EditTrade().ChangeYieldFromForeignRoutesPassingThrough(m_eYield, GameCore::FixedPoint(-m_iAmount));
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
bool AdjustTradeRouteYieldChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_AffectDestination = args.GetBooleanValue("AffectDestination", false);
    m_AffectOrigin = args.GetBooleanValue("AffectOrigin", false);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return m_Yield != GameCore::YieldTypes(-1) && (m_AffectDestination || m_AffectOrigin);
}

// Linux XP2 RVA 0x23a8ae0
bool AdjustTradeRouteYieldChange::Apply(GameCore::Trade::Route& route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(static_cast<int>(m_Yield), GameCore::FixedPoint(m_Amount).GetRaw());
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(static_cast<int>(m_Yield), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a8b50
bool AdjustTradeRouteYieldChange::Remove(GameCore::Trade::Route& route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(static_cast<int>(m_Yield), GameCore::FixedPoint(-m_Amount).GetRaw());
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(static_cast<int>(m_Yield), GameCore::FixedPoint(-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2347c30
bool AdjustCityStateTradeRouteDistrictYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2347cf0
bool AdjustCityStateTradeRouteDistrictYield::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeCityStateDistrictTradeRouteBonus(static_cast<int>(m_eYieldType), GameCore::FixedPoint(m_iAmount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2347d40
bool AdjustCityStateTradeRouteDistrictYield::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeCityStateDistrictTradeRouteBonus(static_cast<int>(m_eYieldType), GameCore::FixedPoint(-m_iAmount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2347db0
bool AdjustCityStateTradeRouteFlatYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2347e70
bool AdjustCityStateTradeRouteFlatYield::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForCityState(static_cast<int>(m_eYieldType), GameCore::FixedPoint(m_iAmount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2347ec0
bool AdjustCityStateTradeRouteFlatYield::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForCityState(static_cast<int>(m_eYieldType), GameCore::FixedPoint(-m_iAmount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2354aa0
bool AdjustTradeRouteYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2354b60
bool AdjustTradeRouteYield::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonus(static_cast<int>(m_Yield), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2354bb0
bool AdjustTradeRouteYield::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonus(static_cast<int>(m_Yield), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2354c20
bool AdjustTradeRouteYieldForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Intercontinental = args.GetBooleanValue("Intercontinental", false);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2354d10
bool AdjustTradeRouteYieldForDomestic::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForDomestic(static_cast<int>(m_Yield), m_Intercontinental, m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2354d60
bool AdjustTradeRouteYieldForDomestic::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForDomestic(static_cast<int>(m_Yield), m_Intercontinental, (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2354dd0
bool AdjustTradeRouteYieldForInternational::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Intercontinental = args.GetBooleanValue("Intercontinental", false);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2354ec0
bool AdjustTradeRouteYieldForInternational::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForInternational(static_cast<int>(m_Yield), m_Intercontinental, m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2354f10
bool AdjustTradeRouteYieldForInternational::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeFlatYieldBonusForInternational(static_cast<int>(m_Yield), m_Intercontinental, (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2355100
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23551c0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangePerSpecialtyDistrictYieldBonusForDomestic(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2355210
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangePerSpecialtyDistrictYieldBonusForDomestic(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x23a8be0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a8ca0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangePerSpecialtyDistrictYieldBonusForInternational(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a8cf0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangePerSpecialtyDistrictYieldBonusForInternational(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2350e10
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2350ed0
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeDestinationYieldForAllyRoute(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2350f20
bool AdjustPlayerTradeRouteDestinationYieldForAllyRoute::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeDestinationYieldForAllyRoute(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2350f90
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351050
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeDestinationYieldForSuzerainRoute(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x23510a0
bool AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeDestinationYieldForSuzerainRoute(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2351110
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23511d0
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeOriginYieldForAllyRoute(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x2351220
bool AdjustPlayerTradeRouteOriginYieldForAllyRoute::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeOriginYieldForAllyRoute(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x2351290
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351350
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeOriginYieldForSuzerainRoute(static_cast<int>(m_YieldType), m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x23513a0
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeOriginYieldForSuzerainRoute(static_cast<int>(m_YieldType), (-m_Amount).GetRaw());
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
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351b80
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeYieldPerTradingPostInForeignCity(static_cast<int>(m_YieldType), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2351bd0
bool AdjustPlayerTradeRouteYieldPerPostInForeignCity::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeYieldPerTradingPostInForeignCity(static_cast<int>(m_YieldType), GameCore::FixedPoint(-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2351c40
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351d00
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeYieldPerTradingPostInOwnCity(static_cast<int>(m_YieldType), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2351d50
bool AdjustPlayerTradeRouteYieldPerPostInOwnCity::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeYieldPerTradingPostInOwnCity(static_cast<int>(m_YieldType), GameCore::FixedPoint(-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x234f9c0
bool AdjustPlayerProgressDiffTradeBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iTechCivicsPerYield = GameCore::FixedPoint::AsInt(args.GetNumericValue("TechCivicsPerYield", 0));
    return true;
}

// Linux XP2 RVA 0x234fa40
bool AdjustPlayerProgressDiffTradeBonus::Apply(PlayerReference player) {
    player->EditTrade()->ChangeYieldBonusForProgressDifference(m_iTechCivicsPerYield);
    return true;
}

// Linux XP2 RVA 0x234fa60
bool AdjustPlayerProgressDiffTradeBonus::Remove(PlayerReference player) {
    player->EditTrade()->ChangeYieldBonusForProgressDifference(static_cast<int>(0u - m_iTechCivicsPerYield));
    return true;
}

// Linux XP2 RVA 0x234eff0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234f0e0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Apply(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeInternationalYieldPerImprovementAtOrigin(
        static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x234f130
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Remove(PlayerReference player) {
    auto* trade = player->EditTrade();
    if (!trade) return false;
    trade->ChangeInternationalYieldPerImprovementAtOrigin(
        static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2351680
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23517d0
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Apply(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerImprovementAtDestination(
            static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerImprovementAtDestination(
            static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x2351870
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Remove(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerImprovementAtDestination(
            static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerImprovementAtDestination(
            static_cast<int>(m_YieldType), static_cast<int>(m_ImprovementType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23d5960
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d5ab0
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Apply(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerTerrainForDomestic(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerTerrainForDomestic(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23d5b50
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::Remove(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerTerrainForDomestic(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerTerrainForDomestic(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23d5c10
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d5d60
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Apply(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerTerrainForInternational(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerTerrainForInternational(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23d5e00
bool AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::Remove(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldPerTerrainForInternational(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldPerTerrainForInternational(
            static_cast<int>(m_YieldType), static_cast<int>(m_TerrainType), GameCore::FixedPoint(-m_Amount).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23a8020
bool AdjustPlayerTradeRouteYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a8130
bool AdjustPlayerTradeRouteYieldModifier::Apply(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldModifier(static_cast<int>(m_YieldType), (GameCore::FixedPoint(m_Amount) / 100).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldModifier(static_cast<int>(m_YieldType), (GameCore::FixedPoint(m_Amount) / 100).GetRaw());
    }
    return true;
}

// Linux XP2 RVA 0x23a8200
bool AdjustPlayerTradeRouteYieldModifier::Remove(PlayerReference player) {
    if (b_AffectsDestination) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeDestinationYieldModifier(static_cast<int>(m_YieldType), (GameCore::FixedPoint(-m_Amount) / 100).GetRaw());
    }
    if (b_AffectsOrigin) {
        auto* trade = player->EditTrade();
        if (!trade) return false;
        trade->ChangeOriginYieldModifier(static_cast<int>(m_YieldType), (GameCore::FixedPoint(-m_Amount) / 100).GetRaw());
    }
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

// Linux XP2 RVA 0x2347d90
const char* AdjustCityStateTradeRouteFlatYield::GetTypeName() { return "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_FLAT_YIELD"; }

// Linux XP2 RVA 0x2347da0
void AdjustCityStateTradeRouteFlatYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2348030
const char* AdjustCityTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2348040
void AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23481b0
const char* AdjustCityTradeRouteYieldForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23481c0
void AdjustCityTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2348630
const char* AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2348640
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23487b0
const char* AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_BONUS_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234c5f0
const char* AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c7d0
const char* AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234ecb0
const char* AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234ecc0
void AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234efd0
const char* AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_ORIGIN_CITY"; }

// Linux XP2 RVA 0x234efe0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f9a0
const char* AdjustPlayerProgressDiffTradeBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROGRESS_DIFF_TRADE_BONUS"; }

// Linux XP2 RVA 0x234f9b0
void AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350df0
const char* AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE"; }

// Linux XP2 RVA 0x2350e00
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350f70
const char* AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2350f80
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23510f0
const char* AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE"; }

// Linux XP2 RVA 0x2351100
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2351270
const char* AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a8000
const char* AdjustPlayerTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a8010
void AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2351c20
const char* AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_POST_IN_OWN_CITY"; }

// Linux XP2 RVA 0x2351c30
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5940
const char* AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23d5950
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5bf0
const char* AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_TERRAIN_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23d5c00
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23547d0
const char* AdjustTradeRouteCapacity::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23548b0
const char* AdjustTradeRouteCapacityOnMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_CAPACITY_ON_MEETING"; }

// Linux XP2 RVA 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23549a0
const char* AdjustTradeRouteWaterRange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_WATER_RANGE"; }

// Linux XP2 RVA 0x23549b0
void AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2354a80
const char* AdjustTradeRouteYield::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD"; }

// Linux XP2 RVA 0x2354a90
void AdjustTradeRouteYield::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2354c00
const char* AdjustTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2354c10
void AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2354db0
const char* AdjustTradeRouteYieldForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2354dc0
void AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x23a8bc0
const char* AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23a8bd0
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x2369d60
const char* GrantCityTradingPost::GetTypeName() { return "EFFECT_GRANT_CITY_TRADING_POST"; }

// Linux XP2 RVA 0x2369d70
void GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dd170
const char* GrantRouteInRadius::GetTypeName() { return "EFFECT_GRANT_ROUTE_IN_RADIUS"; }

// Linux XP2 RVA 0x23dd180
void GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dd900
const char* TradeRouteDisable::GetTypeName() { return "EFFECT_TRADE_ROUTE_DISABLE"; }

// Linux XP2 RVA 0x23dd910
void TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
