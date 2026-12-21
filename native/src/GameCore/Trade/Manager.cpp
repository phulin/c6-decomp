#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Trade/CityRouteInfo.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/PathTransportationFeatures.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "String/BasicT.inl"

// Linux XP2 RVA 0x2c066b0
bool GameCore::Trade::Manager::IsInstantRoadPlacement(GameCore::PlayerTypes) const { return false; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c051d0
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c051f0
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c05210
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2c054f0
// Linux XP2 RVA 0x2c05570
Manager::~Manager() = default;

// Linux XP2 RVA 0x2c055e0
void Manager::InitializeLogging() const {
    ::String::Basic header("Turn, Event, Origin City, Destination City, Attached Resource, Origin Yields");
    Context::Globals::GetLogging()->SetLogFileName(
        0x8fb4f0c7u, L"Game_TradeManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x8fb4f0c7u, true);
}

// Linux XP2 RVA 0x2c05590
void Manager::Initialize(Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_iTotalRoutesCreated = 0;
    m_kGraph.Initialize();
    InitializeLogging();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2c058a0
void Manager::Uninitialize() {
    m_iTotalRoutesCreated = 0;
    m_kGraph.Uninitialize();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2c058e0
void Manager::UnsubscribeFromSignals() {
    if (!Context::Globals::EditGame()) return;
    m_onUnitDestroyed.Unsubscribe();
    m_onCityDestroyed.Unsubscribe();
    m_onPlayerDestroyed.Unsubscribe();
    m_onWarDeclared.Unsubscribe();
}

// Linux XP2 RVA 0x2c05930
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c05960
void Manager::DoTurn() {
    if (ClearTempRoutes()) Context::Globals::GetGame()->GetSignals().OnPotentialTradeRoutesCleared.Dispatch();
}

// Linux XP2 RVA 0x2c05990
uint Manager::ClearTempRoutes() {
    const uint count = static_cast<uint>(m_tempRoutes.size());
    m_tempRoutes.clear();
    return count;
}

// Linux XP2 RVA 0x2427e40
size_t Manager::CountTempRoutes() const {
    return m_tempRoutes.size();
}

// Linux XP2 RVA 0x2c0c890
void Manager::IterateTempRoutes(const std::function<void (const Route &)> & fnCallback) const {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) fnCallback(*route);
}

// Linux XP2 RVA 0x2c0ab70
Route & Manager::CreateTempRoute(Player::CityID originCity, Player::CityID destinationCity, ResourceTypes resourceType) {
    Route route;
    route.Initialize(-1, Context::Globals::GetGame()->GetCurrentGameTurn(), Player::UnitID(), originCity, destinationCity);
    m_tempRoutes.emplace_back(route);
    return m_tempRoutes.at(m_tempRoutes.size() - 1);
}

// Linux XP2 RVA 0x2c06540
void Manager::DestroyTempRoute(Route & toDestroy) {
    uint index = 0;
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetID() == toDestroy.GetID()) {
            m_tempRoutes[index] = m_tempRoutes.back();
            m_tempRoutes.pop_back();
            break;
        }
        ++index;
    }
}

// Linux XP2 RVA 0x2c064a0
Route * Manager::EditTempRoute(Player::CityID fromCity, Player::CityID toCity) {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetOriginCity() == fromCity && route->GetDestinationCity() == toCity) return &*route;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c0c8d0
const Route * Manager::GetTempRoute(Player::CityID fromCity, Player::CityID toCity) const {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetOriginCity() == fromCity && route->GetDestinationCity() == toCity) return &*route;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c66d40
void Manager::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateRoutes(fnCallback);
}

// Linux XP2 RVA 0x20e07c0
void Manager::IterateIncomingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateIncomingRoutes(city, fnCallback);
}

// Linux XP2 RVA 0x20e0820
void Manager::IterateOutgoingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateOutgoingRoutes(city, fnCallback);
}

// Linux XP2 RVA 0x2c0b670
FixedPoint Manager::CalculateYieldFromOutgoingRoutes(Player::CityID city, YieldTypes yield) const {
    return m_kGraph.CountOutgoingRoutesYield(city, yield);
}

// Linux XP2 RVA 0x2c0b6c0
FixedPoint Manager::CalculateYieldFromIncomingRoutes(Player::CityID city, YieldTypes yield) const {
    return m_kGraph.CountIncomingRoutesYield(city, yield);
}

// Linux XP2 RVA 0x2c06c10
bool Manager::HasOutgoingRoute(Player::CityID originCity, Player::CityID destinationCity) const {
    return m_kGraph.HasRouteToCity(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c0b900
bool Manager::HasOutgoingRoute(Player::CityID originCity, Player::CityID destinationCity, Player::UnitID traderUnit) const {
    return m_kGraph.HasRouteToCity(originCity, destinationCity, traderUnit);
}

// Linux XP2 RVA 0x2c0b970
int Manager::CountOutgoingRoutes(Player::CityID originCity) const {
    return m_kGraph.CountOutgoingRoutes(originCity);
}

// Linux XP2 RVA 0x2c0ba90
int Manager::CountIncomingRoutes(Player::CityID destinationCity) const {
    return m_kGraph.CountIncomingRoutes(destinationCity);
}

// Linux XP2 RVA 0x2430020
Route * Manager::EditRoute(Player::CityID fromCity, Player::CityID toCity) {
    return m_kGraph.EditRoute(fromCity, toCity);
}

// Linux XP2 RVA 0x2430070
const Route * Manager::GetRoute(Player::CityID fromCity, Player::CityID toCity) const {
    return m_kGraph.GetRoute(fromCity, toCity);
}

// Linux XP2 RVA 0x2c0bc20
bool Manager::HasActiveRoute(int plotIndex) const {
    return m_kGraph.HasActiveRoute(plotIndex);
}

// Linux XP2 RVA 0x2c0bc60
uint64 Manager::GetPlotRouteConnectivity(PlotCoord kPlot) const {
    return m_kGraph.GetPlotRouteConnectivity(kPlot);
}

// Linux XP2 RVA 0x2c08eb0
const PlotIndexArray * Manager::GetExistingPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return m_kGraph.GetPathToCity(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c0bc00
bool Manager::HasActiveRoute(const Map::Plot::Instance & plot) const {
    return HasActiveRoute(plot.GetIndex());
}

// Linux XP2 RVA 0x2c0bc30
bool Manager::HasActiveRoute(PlotCoord plotLocation) const {
    return HasActiveRoute(Context::Globals::GetMap()->GetPlotIndex(plotLocation));
}

// Linux XP2 RVA 0x2c061c0
bool Manager::HasExistingPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return GetExistingPath(originCity, destinationCity) != nullptr;
}

// Linux XP2 RVA 0x2c08110
bool Manager::HasAnyPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return HasExistingPath(originCity, destinationCity) || HasNewPath(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c07e00
bool Manager::CanStartRoute(Player::CityID originCity, Player::CityID destinationCity, bool ignoreCapacity) {
    return IsRouteAllowed(originCity, destinationCity, ignoreCapacity) && HasAnyPath(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c0c150
bool Manager::HasNewPath(Player::CityID originCity, Player::CityID destinationCity) const {
    if (!Context::Globals::GetMap()) return false;
    const auto* origin = City::CManager::GetCity(originCity);
    const auto* destination = City::CManager::GetCity(destinationCity);
    return origin && destination &&
           Movement::TestPath(originCity.GetOwner(), origin->GetLocation(), destination->GetLocation(), 0, nullptr);
}

// Linux XP2 RVA 0x2c0bc90
int Manager::BestPathConnectingValue(Player::CityID originCity, Player::CityID destinationCity) const {
    if (!Context::Globals::GetMap() || !HasExistingPath(originCity, destinationCity)) return 0;
    const auto* path = m_kGraph.GetPathToCity(originCity, destinationCity);
    return path ? CheckRoadAlongPath(*path) : 0;
}

// Linux XP2 RVA 0x2c08990
FixedPoint Manager::CalculateDestinationYieldFromPotentialRoute(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c089e0
FixedPoint Manager::CalculateOriginYieldFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield, ResourceTypes resourceType) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c08a30
FixedPoint Manager::CalculateDestinationYieldFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield, ResourceTypes resourceType) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c095b0
FixedPoint Manager::CalculateDestinationYieldFromPath(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c089a0
void Manager::CalculateDestinationYieldsFromPotentialRoute(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c089f0
void Manager::CalculateOriginYieldsFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields, ResourceTypes resourceType) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c08a40
void Manager::CalculateDestinationYieldsFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields, ResourceTypes resourceType) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c095c0
void Manager::CalculateDestinationYieldsFromPath(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c084a0
bool Manager::IsWaterRouteAllowed(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetUnits().CanEmbark(GetTraderUnitType());
}

// Linux XP2 RVA 0x2c08510
bool Manager::IsLandRouteAllowed(PlayerTypes originPlayer, int iX, int iY) const {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iX, iY);
    if (originPlayer == PlayerTypes::NO_PLAYER || !plot) return false;
    const auto& player = Context::Globals::GetPlayer(originPlayer);
    return plot->GetOwner() == originPlayer ? !player.GetTrade().IsForbidLandRouteDomestic()
                                            : !player.GetTrade().IsForbidLandRouteInternational();
}

// Linux XP2 RVA 0x2c08580
int Manager::GetLandTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetLandRangeRefuel();
}

// Linux XP2 RVA 0x2c085a0
int Manager::GetWaterTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetWaterRangeRefuel();
}

// Linux XP2 RVA 0x2c0bf20
FAutoArchive * Manager::CreateEdge(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    Context::Globals::GetGame();
    return Edit().m_kGraph.CreateEdge(archiveHeader, archiveData);
}

// Linux XP2 RVA 0x2c0bf50
bool Manager::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    Context::Globals::GetGame();
    return Edit().m_kGraph.DestroyEdge(destroyArchive);
}

// Linux XP2 RVA 0x2c0bf70
void Manager::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    Context::Globals::GetGame();
    Edit().m_kGraph.EdgeVertexesChanged(desyncedVariableBase);
}

// Linux XP2 RVA 0x2c07b10
void Manager::CleanupRemovedRoutes(const CityRouteInfoArray & removedRoutes, bool relocateTrader, RouteEndedReason reason) {
    for (const auto& route : removedRoutes) CleanupRemovedRoute(route, relocateTrader, reason);
}

// Linux XP2 RVA 0x2c070d0
void Manager::CancelRoute(Player::CityID originCity, Player::CityID destinationCity) {
    if (!HasOutgoingRoute(originCity, destinationCity)) return;
    CityRouteInfo removed;
    m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, removed);
    CleanupRemovedRoute(removed, true, RouteEndedReason::CANCELED);
}

// Linux XP2 RVA 0x2c07cb0
void Manager::DisableDomesticRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, disablePlayer, removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

// Linux XP2 RVA 0x2c0c690
void Manager::OnWarDeclared(Player::Instance * declaringPlayer, Player::Instance * receivingPlayer, WarTypes warType, bool) {
    if (!declaringPlayer || !receivingPlayer) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayerPair(declaringPlayer->GetID(), receivingPlayer->GetID(), removed);
    m_kGraph.RemoveRoutesByPlayerPair(receivingPlayer->GetID(), declaringPlayer->GetID(), removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::WAR_DECLARED);
}

// Linux XP2 RVA 0x2c0c600
void Manager::OnPlayerDestroyed(Player::Instance * player) {
    if (!player || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayer(player->GetID(), removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::PLAYER_DESTROYED);
}

// Linux XP2 RVA 0x2c0c1d0
void Manager::OnUnitDestroyed(Unit::Instance * unit) {
    if (!unit || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    const auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.IsScratch() || player.IsObserver()) return;
    if (!unit->GetDefinition() || !unit->GetDefinition()->IsMakeTradeRoute()) return;
    CityRouteInfo removed;
    m_kGraph.RemoveRouteByUnit(unit->GetComponentID(), removed);
    CleanupRemovedRoute(removed, false, RouteEndedReason::UNIT_DESTROYED);
}

// Linux XP2 RVA 0x2c0be40
int Manager::GetEarliestEndTurnForRoute(int startTurn) const {
    int end = startTurn + Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->TRADE_ROUTE_TURN_DURATION_BASE());
    const auto current = Game::Eras::Get().GetCurrentEra();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<unsigned>(current));
    if (era) {
        const auto* expansion = Definitions::GetEra_XP2Definitions().Find(era->GetEraTypeHash());
        if (expansion && expansion->GetTradeRouteMinimumEndTurnChange().IsValid())
            end += Rules::Economic::Get().AdjustForGameSpeed(expansion->GetTradeRouteMinimumEndTurnChange().Get());
    }
    return end > startTurn ? end : startTurn + 1;
}

// Linux XP2 RVA 0x2c084d0
UnitTypes Manager::GetTraderUnitType() const {
    const auto* trader = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_TRADER"));
    return trader ? static_cast<UnitTypes>(trader->GetCollectionIndex()) : UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2c0bd40
int Manager::CheckRoadAlongPath(const PlotIndexArray & pathPlots) const {
    if (pathPlots.empty()) return 0;
    const auto* map = Context::Globals::GetMap();
    if (!map) return 0;
    const auto& routes = Definitions::GetRouteDefinitions();
    int minimum = 0;
    bool found = false;
    for (int index : pathPlots) {
        const auto* plot = map->GetPlot(index);
        if (!plot) return 0;
        const auto route = plot->GetRouteType();
        if (route == RouteTypes::NO_ROUTE) return 0;
        const auto id = static_cast<unsigned>(route);
        if (!routes.At(id)) continue;
        const int value = routes.At(id)->GetPlacementValue();
        if (!found) {
            minimum = value;
            found = true;
        } else if (value < minimum) {
            minimum = value;
        }
    }
    return minimum;
}

// Linux XP2 RVA 0x2c0b710
bool Manager::HasAnyRoute(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    return CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0 || CountOutgoingRoutesTo(secondPlayer, firstPlayer) > 0;
}

// Linux XP2 RVA 0x2c0b8f0
bool Manager::HasRouteTo(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    return CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0;
}

// Linux XP2 RVA 0x2c0b740
int Manager::CountOutgoingRoutesTo(PlayerTypes originPlayer, PlayerTypes destinationPlayer) const {
    const auto& origin = Context::Globals::GetGame()->GetPlayer(originPlayer);
    const auto& destination = Context::Globals::GetGame()->GetPlayer(destinationPlayer);
    int count = 0;
    for (auto from = origin.GetCities().Begin(); from != origin.GetCities().End(); ++from)
        for (auto to = destination.GetCities().Begin(); to != destination.GetCities().End(); ++to)
            count += HasOutgoingRoute(from->GetComponentID(), to->GetComponentID());
    return count;
}

// Linux XP2 RVA 0x2c0b9a0
int Manager::CountOutgoingRoutesTo(Player::CityID originCity, PlayerTypes destinationPlayer) const {
    const auto& destination = Context::Globals::GetGame()->GetPlayer(destinationPlayer);
    int count = 0;
    for (auto to = destination.GetCities().Begin(); to != destination.GetCities().End(); ++to)
        count += HasOutgoingRoute(originCity, to->GetComponentID());
    return count;
}

// Linux XP2 RVA 0x2c08190
int Manager::CountOutgoingRoutes(PlayerTypes originPlayer) const {
    const auto& player = Context::Globals::GetGame()->GetPlayer(originPlayer);
    int count = 0;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city)
        if (city.data()->m_pObject) count += CountOutgoingRoutes(city->GetComponentID());
    return count;
}

// Linux XP2 RVA 0x2c0bb80
int Manager::CountOutgoingMajorTradingPartners(PlayerTypes originPlayer) const {
    if (originPlayer == PlayerTypes::NO_PLAYER) return 0;
    int count = 0;
    for (auto other : Player::Manager::GetInstance().GetAliveMajorIDs())
        if (other != originPlayer && CountOutgoingRoutesTo(originPlayer, other) > 0) ++count;
    return count;
}

// Linux XP2 RVA 0x2c0bac0
int Manager::CountOutgoingMajorTradingPartners(Player::CityID originCity) const {
    if (!originCity.IsValid()) return 0;
    int count = 0;
    for (auto other : Player::Manager::GetInstance().GetAliveMajorIDs())
        if (originCity.GetOwner() != other && CountOutgoingRoutesTo(originCity, other) > 0) ++count;
    return count;
}

// Linux XP2 RVA 0x2c06120
bool Manager::CanStartRouteWithResource(Player::CityID originCity, Player::CityID destinationCity, ResourceTypes resourceType) {
    if (!CanStartRoute(originCity, destinationCity, false)) return false;
    const auto* city = City::CManager::GetCity(originCity);
    Context::Globals::GetGame()->GetPlayer(originCity.GetOwner());
    return city && resourceType == ResourceTypes::NO_RESOURCE;
}

// Linux XP2 RVA 0x2c07d30
void Manager::UpdatePathsForIdleTrader(const Unit::Instance & traderUnit) {
    if (traderUnit.IsDelayedDeath() || !traderUnit.GetDefinition() ||
        !traderUnit.GetDefinition()->IsMakeTradeRoute() || traderUnit.GetTrade().IsOnActiveRoute()) return;
    const PlotCoord location = traderUnit.GetLocation();
    const auto* city = City::CManager::GetCityAt(location);
    if (city && city->GetOwner() == traderUnit.GetOwner()) m_kGraph.UpdatePathsFromCity(city->GetComponentID());
}

// Linux XP2 RVA 0x2c079e0
void Manager::DisableInternationalMajorsRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
        if (!other || other->GetID() == disablePlayer || !other->IsMajor()) continue;
        m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, other->GetID(), removed);
        m_kGraph.RemoveRoutesByPlayerPair(other->GetID(), disablePlayer, removed);
    }
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

// Linux XP2 RVA 0x2c07b80
void Manager::DisableInternationalMinorsRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
        if (!other || other->GetID() == disablePlayer || other->IsMajor()) continue;
        m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, other->GetID(), removed);
        m_kGraph.RemoveRoutesByPlayerPair(other->GetID(), disablePlayer, removed);
    }
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

} // namespace GameCore::Trade
