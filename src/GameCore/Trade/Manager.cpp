#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Game/GlobalParametersTrade.inl"
#include "GameCore/Game/TradeParameters.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/City/IInstance.inl"
#include "GameCore/City/IInstanceID.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "Types/BufferVector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Message/Functions.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Trade/CityRouteInfo.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/PathTransportationFeatures.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/InitializeOnUse.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/InitializeOnUse.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "String/BasicT.inl"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

// Linux XP2 RVA 0x2c066b0
bool GameCore::Trade::Manager::IsInstantRoadPlacement(GameCore::PlayerTypes) const { return false; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05290
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Trade_Manager.cpp",
        0x61, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x2c05300
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Trade::Manager"), AutoVariable::GetSyncManager()),
      m_iTotalRoutesCreated(AutoVariableString("m_iTotalRoutesCreated"), m_syncArchive, 0, false) {
    Player::ComponentID componentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_TRADEMANAGER);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2c05670
void Manager::SubscribeToSignals() {
    Game::Instance * pGame = Context::Globals::EditGame();
    if (!pGame) return;
    m_onUnitDestroyed = pGame->GetSignals().OnUnitDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnUnitDestroyed));
    m_onCityDestroyed = pGame->GetSignals().OnCityDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnCityDestroyed));
    m_onPlayerDestroyed = pGame->GetSignals().OnPlayerDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnPlayerDestroyed));
    m_onWarDeclared = pGame->GetSignals().OnWarDeclared.Subscribe(
        Message::Slot(this, &Manager::OnWarDeclared));
}

// Linux XP2 RVA 0x2c06c60
void Manager::CleanupRemovedRoute(const CityRouteInfo & removedRoute, bool relocateTrader,
                                  RouteEndedReason reason) {
    const Player::CityID & originCity = removedRoute.m_kOriginCity;
    const Player::CityID & destinationCity = removedRoute.m_kDestinationCity;
    if (!originCity.IsValid() || originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        !destinationCity.IsValid() || destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return;
    Player::Instance * pOwner = &Context::Globals::GetPlayer(originCity.GetOwner());
    const PlotIndexArray * pPath = m_kGraph.GetPathToCity(originCity, destinationCity);
    if (pPath) UpdateCitiesAlongPath(*pPath, originCity.GetOwner(), -1);
    LogRouteEnded(reason, originCity, destinationCity, removedRoute.m_kRoute);

    Context::Globals::GetGame()->GetSignals().OnResourceTraded.Dispatch(
        removedRoute.m_kRoute.GetResourceTypeAttached(), destinationCity, originCity);
    const Map::Instance & kMap = Map::GetInstance();
    const Player::UnitID traderUnit = removedRoute.m_kRoute.GetTraderUnit();
    PlotCoord originalTraderLocation;
    originalTraderLocation.SetInvalid();
    Unit::Instance * pTraderUnit = pOwner->GetUnits().Find(traderUnit.GetID());
    if (pTraderUnit) {
        originalTraderLocation = pTraderUnit->GetLocation();
        if (relocateTrader && originalTraderLocation.IsValid() && !pTraderUnit->IsDead() &&
            !pTraderUnit->IsDelayedDeath()) {
            PlotCoord preferredLocation;
            preferredLocation.SetInvalid();
            City::Instance * pOriginCity = pOwner->GetCities().Find(originCity.GetID());
            if (pOriginCity && !pOriginCity->IsDelayedDeath())
                preferredLocation = pOriginCity->GetLocation();
            RelocateTrader(pTraderUnit, preferredLocation);
        }
    }

    Player::Instance * pDestinationPlayer = &Context::Globals::GetPlayer(destinationCity.GetOwner());
    const bool successfulCompletion = reason == RouteEndedReason::EXPIRED;
    Context::Globals::GetGame()->GetSignals().OnTradeRouteEnded.Dispatch(
        pOwner, pDestinationPlayer, originCity, destinationCity, successfulCompletion);
    Reporting::Event::Send(Reporting::Event::Type(0x20f2116e), static_cast<int>(pOwner->GetID()));
    // XP2 requires the removed route to retain its path for reporting.
    for (int iPlot : *pPath) {
        const Map::Plot::Instance * pPlot = kMap.GetPlot(iPlot);
        if (pPlot && pPlot->IsRoute()) {
            Map::Route::Connections nConnectivityMask =
                Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pPlot, 0x3f);
            Reporting::Event::Send(Reporting::Event::Type(0x7b65ff2eu, 0xa5eea1c0u),
                                   pPlot->GetLocation(), nConnectivityMask.GetHighBits(),
                                   nConnectivityMask.GetLowBits());
        }
    }
    Reporting::Event::Send(Reporting::Event::Type(0x67e685cau), originalTraderLocation, static_cast<int>(pOwner->GetID()));
    Reporting::Event::Send(Reporting::Event::Type(0x5d706996u), originCity, destinationCity);
}

// Linux XP2 RVA 0x2c06420
void Manager::LogRouteStarted(Player::CityID originCity, Player::CityID destinationCity,
                              const Route & route) const {
    LogEvent("Route Started", originCity, destinationCity, route.toLogString().c_str());
}

// Linux XP2 RVA 0x2c0bf90
void Manager::LogRouteEnded(RouteEndedReason reason, Player::CityID originCity,
                            Player::CityID destinationCity, const Route & route) const {
    ::String::Basic sReason = "";
    switch (reason) {
    case RouteEndedReason::EXPIRED: sReason = "Expired"; break;
    case RouteEndedReason::CANCELED: sReason = "Canceled"; break;
    case RouteEndedReason::PLUNDERED: sReason = "Plundered"; break;
    case RouteEndedReason::UNIT_DESTROYED: sReason = "Unit Destroyed"; break;
    case RouteEndedReason::CITY_DESTROYED: sReason = "City Destroyed"; break;
    case RouteEndedReason::PLAYER_DESTROYED: sReason = "Player Destroyed"; break;
    case RouteEndedReason::WAR_DECLARED: sReason = "War Declared"; break;
    case RouteEndedReason::DISABLED_BY_EFFECT: sReason = "Disabled by Effect"; break;
    default: sReason = "UNKNOWN"; break;
    }
    ::String::Basic sEvent("");
    sEvent.Format("Route Ended (%s)", sReason.c_str());
    LogEvent(sEvent.c_str(), originCity, destinationCity, route.toLogString().c_str());
}

// Linux XP2 RVA 0x2c0c740
void Manager::LogEvent(const char * event, Player::CityID originCity,
                       Player::CityID destinationCity, const char * otherInfo) const {
    Interfaces::ILogFile1 * pLogFile = Context::Globals::GetLogging()->GetLogFile(0x8fb4f0c7u);
    if (!pLogFile || !pLogFile->IsEnabled()) return;
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    ::String::Basic line("");
    line.Format("%d, %s, %s, %s", currentTurn, event,
                pOriginCity ? pOriginCity->GetName() : "Invalid Origin City",
                pDestinationCity ? pDestinationCity->GetName() : "Invalid Dest City");
    if (otherInfo) {
        line.Append(",");
        line.Append(otherInfo);
    }
    pLogFile->Message(line.c_str());
}

// Linux XP2 RVA 0x2c05a00
void Manager::StartRoute(Unit::Instance & traderUnit, Player::CityID originCity,
                         Player::CityID destinationCity, ResourceTypes resourceType) {
    Player::Instance & originPlayer = Context::Globals::GetGame()->GetPlayer(originCity.GetOwner());
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    City::Instance * pDestinationCity = City::CManager::EditCity(destinationCity);
    if (pOriginCity && pDestinationCity && CanStartRouteWithResource(originCity, destinationCity, resourceType)) {
        if (!HasExistingPath(originCity, destinationCity)) {
            PlotIndexArray newPath;
            [[maybe_unused]] const bool foundNewPath = FindNewPath(originCity, destinationCity, newPath);
            m_kGraph.AddPathToCity(originCity, destinationCity, newPath);
        }

        Route tradeRoute;
        tradeRoute.Initialize(m_iTotalRoutesCreated++, Context::Globals::GetGame()->GetCurrentGameTurn(),
                              traderUnit.GetComponentID(), originCity, destinationCity);
        traderUnit.EditTrade().SetActiveRoute(originCity, destinationCity);
        if (resourceType != ResourceTypes::NO_RESOURCE) {
            const int resourceAmount = 1;
            tradeRoute.SetResourceAttached(resourceType, resourceAmount);
        }
        m_kGraph.AddRouteToCity(originCity, destinationCity, tradeRoute);
        LogRouteStarted(originCity, destinationCity, tradeRoute);

        Context::Globals::GetGame()->GetSignals().OnResourceTraded.Dispatch(resourceType, originCity, destinationCity);
        Route * rRoute = EditTempRoute(originCity, destinationCity);
        if (rRoute) {
            rRoute->SetFinalizing();
            Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteEnded.Dispatch(
                &originPlayer, &Context::Globals::GetGame()->GetPlayer(pDestinationCity->GetOwner()),
                originCity, destinationCity);
            DestroyTempRoute(*rRoute);
        }

        const PlotIndexArray * pPath = m_kGraph.GetPathToCity(originCity, destinationCity);
        if (pPath) {
            UpdateCitiesAlongPath(*pPath, originPlayer.GetID(), 1);
            if (IsInstantRoadPlacement(originPlayer.GetID()))
                PlaceRoadAlongPath(*pPath, originPlayer.GetID());
        }

        if (originPlayer.GetTrade().IsImmediateTradingPost()) {
            if (!pDestinationCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
                !pDestinationCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
                Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                    pDestinationCity, originPlayer);
                pDestinationCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_IMMEDIATELY_CREATED_SUMMARY");
                szSummary << pDestinationCity->GetName();
                Reporting::Notification::Send(originCity.GetOwner(), Reporting::Notification::Type(0xb2a63b95u),
                                              pDestinationCity->GetLocation(), szMessage, szSummary);
            }
        }

        Context::Globals::GetGame()->GetSignals().OnTradeRouteStarted.Dispatch(originCity, destinationCity);
        Reporting::Event::Send(Reporting::Event::Type(0x20f2116eu), static_cast<int>(originPlayer.GetID()));
        Reporting::Event::Send(Reporting::Event::Type(0x78932d93u), traderUnit.GetLocation(), static_cast<int>(originPlayer.GetID()));
        Reporting::Event::Send(Reporting::Event::Type(0x5d706996u), originCity, destinationCity);
    }
}

// Linux XP2 RVA 0x2c06210
bool Manager::FindNewPath(Player::CityID originCity, Player::CityID destinationCity,
                          PlotIndexArray & pathPlots) const {
    pathPlots.clear();
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return false;
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pOriginCity || !pDestinationCity) return false;

    bool success = false;
    const PlotIndexArray * pReversePath = m_kGraph.GetPathToCity(destinationCity, originCity);
    if (pReversePath) {
        for (auto reverseItr = pReversePath->rbegin(); reverseItr != pReversePath->rend(); ++reverseItr)
            pathPlots.push_back(*reverseItr);
        success = true;
    } else {
        Pathfinder::ResultNodeArray kReversePath;
        success = Movement::TestPath(originCity.GetOwner(), pOriginCity->GetLocation(),
                                     pDestinationCity->GetLocation(), 0, &kReversePath);
        if (success) {
            for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
                const Map::Plot::Instance * pPlot = pMap->GetPlot(kReversePath.at(i).GetLocation());
                if (pPlot) pathPlots.push_back(pPlot->GetIndex());
            }
        }
    }
    return success;
}

// Linux XP2 RVA 0x2c065d0
void Manager::UpdateCitiesAlongPath(const PlotIndexArray & pathPlots, PlayerTypes tradePlayer, int routeChange) {
    if (pathPlots.empty()) return;
    if (routeChange < -1 || routeChange > 1) routeChange = Utilities::Range(routeChange, -1, 1);
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int plotIndex : pathPlots) {
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot || !pPlot->IsCity()) continue;
        City::Instance * pCity = City::CManager::EditCityAt(static_cast<unsigned>(plotIndex));
        if (!pCity || pCity->GetOwner() == tradePlayer) continue;
        pCity->EditTrade().ChangeNumForeignRoutesPassingThrough(routeChange);
    }
}

// Linux XP2 RVA 0x2c06870
void Manager::ExpireRoute(Player::CityID originCity, Player::CityID destinationCity) {
    if (!HasOutgoingRoute(originCity, destinationCity)) return;
    CityRouteInfo expiredRoute;
    m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, expiredRoute);
    City::Instance * pOriginCity = City::CManager::EditCity(originCity);
    City::Instance * pDestinationCity = City::CManager::EditCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        if (!pOriginCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
            !pOriginCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
            Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                pOriginCity, Context::Globals::GetPlayer(originCity.GetOwner()));
            pOriginCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_SUMMARY");
            szSummary << pOriginCity->GetName();
            Reporting::Notification::Send(originCity.GetOwner(), Reporting::Notification::Type(0xb2a63b95u),
                                              pOriginCity->GetLocation(), szMessage, szSummary);
        }
        if (!pDestinationCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
            !pDestinationCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
            Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                pDestinationCity, Context::Globals::GetPlayer(originCity.GetOwner()));
            pDestinationCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_SUMMARY");
            szSummary << pDestinationCity->GetName();
            Reporting::Notification::Send(originCity.GetOwner(), Reporting::Notification::Type(0xb2a63b95u),
                                              pDestinationCity->GetLocation(), szMessage, szSummary);
        }
        CleanupRemovedRoute(expiredRoute, true, RouteEndedReason::EXPIRED);
    }
}

// Linux XP2 RVA 0x2c066c0
void Manager::PlaceRoadAlongPath(const PlotIndexArray & pathPlots, PlayerTypes tradePlayer) {
    if (pathPlots.empty()) return;
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int plotIndex : pathPlots) {
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot) continue;
        RouteTypes routeType = pMap->GetRouteBuilder().GetBestRouteToBuild(
            pPlot, tradePlayer, UnitTypes::NO_UNIT);
        if (routeType == RouteTypes::NO_ROUTE) continue;
        if (!pMap->GetRouteBuilder().CanHaveRoute(pPlot, routeType)) continue;
        if (pPlot->GetRouteType() != routeType || pPlot->IsRoutePillaged()) {
            Map::Route::Builder & routeBuilder = Map::EditInstance().GetRouteBuilder();
            Map::Plot::Instance * editPlot = Map::EditInstance().EditPlot(plotIndex);
            routeBuilder.SetRouteType(editPlot, routeType, tradePlayer);
        }
        if (!pPlot->IsRoute()) continue;
        Map::Route::Connections nConnectivityMask =
            Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pPlot, 0x3f);
        Reporting::Event::Type eventType(0x7b65ff2eu, 0xa5eea1c0u);
        const PlotCoord location = pPlot->GetLocation();
        const int highBits = nConnectivityMask.GetHighBits();
        const int lowBits = nConnectivityMask.GetLowBits();
        Reporting::Event::Send(eventType, location, highBits, lowBits);
    }
}

// Linux XP2 RVA 0x2c07e90
bool Manager::IsRouteAllowed(Player::CityID originCity, Player::CityID destinationCity, bool ignoreCapacity) {
    if (originCity == destinationCity) return false;
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pOriginCity || !pDestinationCity) return false;
    Player::Instance & originPlayer = Context::Globals::GetPlayer(originCity.GetPlayer());
    Player::Instance & destinationPlayer = Context::Globals::GetPlayer(destinationCity.GetPlayer());

    if (originCity.GetPlayer() == destinationCity.GetPlayer()) {
        if (originPlayer.GetTrade().IsDomesticTradeDisabled()) return false;
    } else {
        if (!originPlayer.GetDiplomacy().HasMet(destinationCity.GetPlayer())) return false;
        if (originPlayer.IsAtWarWith(destinationCity.GetPlayer())) return false;
        const bool bMajorCivInvolved = originPlayer.IsMajor() || destinationPlayer.IsMajor();
        const bool bMinorCivInvolved = !originPlayer.IsMajor() || !destinationPlayer.IsMajor();
        if (bMajorCivInvolved &&
            (originPlayer.GetTrade().IsInternationalMajorsTradeDisabled() ||
             destinationPlayer.GetTrade().IsInternationalMajorsTradeDisabled())) return false;
        if (bMinorCivInvolved &&
            (originPlayer.GetTrade().IsInternationalMinorsTradeDisabled() ||
             destinationPlayer.GetTrade().IsInternationalMinorsTradeDisabled())) return false;
    }

    const Map::Player::Visibility::Instance & visibility =
        Context::Globals::GetPlayerVisibility(originPlayer.GetID());
    if (!visibility.IsRevealed(pOriginCity->GetLocation())) return false;
    if (originPlayer.IsMajor() && !visibility.IsRevealed(pDestinationCity->GetLocation())) return false;
    if (HasOutgoingRoute(originCity, destinationCity)) return false;
    if (!ignoreCapacity &&
        CountOutgoingRoutes(originCity.GetPlayer()) >= originPlayer.GetTrade().GetOutgoingRouteCapacity())
        return false;
    return true;
}

// Linux XP2 RVA 0x2c08270
bool Manager::FindPotentialRouteDestinations(const Unit::Instance & traderUnit,
                                              PlotIndexFixedArray * pDestinations) {
    if (pDestinations) pDestinations->clear();
    const Definition::Unit * pUnitInfo =
        Definitions::GetUnitDefinitions().At(static_cast<uint>(traderUnit.GetType()));
    if (!pUnitInfo || !pUnitInfo->IsMakeTradeRoute()) return false;
    const Map::Plot::Instance * originPlot = traderUnit.GetPlot();
    if (!originPlot || !originPlot->IsCity()) return false;
    const Player::CityID originCity = originPlot->GetCityAttributes().GetWorkingCity();
    if (originCity.GetOwner() != traderUnit.GetOwner()) return false;
    for (Player::Instance * pkPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) continue;
        const Player::Cities & kPlayerCities = pkPlayer->GetCities();
        for (auto destinationCity = kPlayerCities.Begin(); destinationCity != kPlayerCities.End(); ++destinationCity) {
            if (!CanStartRoute(originCity, destinationCity->GetComponentID(), false)) continue;
            const Map::Plot::Instance * pDestinationPlot = destinationCity->GetPlot();
            if (pDestinationPlot) {
                if (!pDestinations) return true;
                pDestinations->push_back(static_cast<uint>(pDestinationPlot->GetIndex()));
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c085c0
FixedPoint Manager::CalculateOriginYieldFromPotentialRoute(Player::CityID originCity,
                                                            Player::CityID destinationCity,
                                                            YieldTypes yield) const {
    FixedPoint value(0);
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        const City::Districts & kOriginCityDistricts = pOriginCity->GetDistricts();
        const City::Districts & kDestinationCityDistricts = pDestinationCity->GetDistricts();
        const auto & districtTradeYields = Definitions::GetDistrict_TradeRouteYieldDefinitions();
        for (auto it = districtTradeYields.begin(); it != districtTradeYields.end(); ++it) {
            if ((*it)->GetYieldReference()->GetCollectionIndex() == static_cast<int>(yield)) {
                const auto district = static_cast<DistrictTypes>((*it)->GetDistrictReference()->GetCollectionIndex());
                value += FixedPoint(
                    kOriginCityDistricts.GetNumDistrictsOfType(district, true, false) * (*it)->GetYieldChangeAsOrigin());
                const int destinationDistricts = kDestinationCityDistricts.GetNumDistrictsOfType(district, true, false);
                if (domestic)
                    value += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsDomesticDestination());
                else
                    value += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsInternationalDestination());
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2c08780
void Manager::CalculateOriginYieldsFromPotentialRoute(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       FixedPointBufferVector * paYields) const {
    const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        const City::Districts & kOriginCityDistricts = pOriginCity->GetDistricts();
        const City::Districts & kDestinationCityDistricts = pDestinationCity->GetDistricts();
        const auto & districtTradeYields = Definitions::GetDistrict_TradeRouteYieldDefinitions();
        for (auto it = districtTradeYields.begin(); it != districtTradeYields.end(); ++it) {
            const auto yield = static_cast<YieldTypes>((*it)->GetYieldReference()->GetCollectionIndex());
            if (static_cast<uint>(yield) < uiYieldCount) {
                const auto district = static_cast<DistrictTypes>((*it)->GetDistrictReference()->GetCollectionIndex());
                (*paYields)[static_cast<int>(yield)] += FixedPoint(
                    kOriginCityDistricts.GetNumDistrictsOfType(district, true, false) * (*it)->GetYieldChangeAsOrigin());
                const int destinationDistricts = kDestinationCityDistricts.GetNumDistrictsOfType(district, true, false);
                if (domestic)
                    (*paYields)[static_cast<int>(yield)] += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsDomesticDestination());
                else
                    (*paYields)[static_cast<int>(yield)] += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsInternationalDestination());
            }
        }
    }
}

// Linux XP2 RVA 0x2c08f00
void Manager::CountTransportationFeaturesAlongPath(const PlotIndexArray & pathPlots,
                                                    PlayerTypes tradePlayer,
                                                    PathTransportationFeatures & transportationFeatures,
                                                    bool includeOrigin) const {
    if (pathPlots.empty()) return;
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int i = includeOrigin ? 0 : 1; i < static_cast<int>(pathPlots.size()); ++i) {
        const int plotIndex = pathPlots[static_cast<unsigned>(i)];
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot) continue;
        if (pPlot->IsCity()) {
            const City::Instance * pCity = City::CManager::GetCityAt(static_cast<unsigned>(plotIndex));
            if (pCity && pCity->GetTrade().HasActiveTradingPost(tradePlayer)) {
                if (pCity->GetOwner() == tradePlayer) ++transportationFeatures.ownTradingPosts;
                else ++transportationFeatures.foreignTradingPosts;
            }
        } else {
            if (pPlot->HasCityAttributes() &&
                pPlot->GetCityAttributes().IsDomainValid(DomainTypes(2)) &&
                pPlot->GetCityAttributes().IsDomainValid(DomainTypes(0)))
                ++transportationFeatures.multipleDomainFeatures;
        }
        if (i > 0) {
            const Map::Plot::Instance * pPreviousPlot = pMap->GetPlot(pathPlots[static_cast<unsigned>(i - 1)]);
            if (pPreviousPlot && pMap->GetPlotDistance(pPreviousPlot->GetLocation(), pPlot->GetLocation()) >= 2)
                ++transportationFeatures.portalUses;
        }
        if (pPlot->IsRoute() && !pPlot->IsRoutePillaged()) {
            const RouteTypes bestRoute = pMap->GetRouteBuilder().GetBestRoutePossibleInGame();
            if (bestRoute != RouteTypes::NO_ROUTE && bestRoute == pPlot->GetRouteType())
                ++transportationFeatures.bestRouteTiles;
        }
        if (pPlot->IsWater()) ++transportationFeatures.waterTiles;
    }
}

// Linux XP2 RVA 0x2c08a80
FixedPoint Manager::CalculateOriginYieldFromPath(Player::CityID originCity,
                                                  Player::CityID destinationCity,
                                                  YieldTypes yield) const {
    if (originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    int pathLength = 0;
    PathTransportationFeatures transportationFeatures;
    const PlotIndexArray *const pExistingPath = GetExistingPath(originCity, destinationCity);
    if (pExistingPath) {
        pathLength = static_cast<int>(pExistingPath->size());
        CountTransportationFeaturesAlongPath(*pExistingPath, originCity.GetOwner(), transportationFeatures, false);
    } else {
        PlotIndexArray newPath;
        if (FindNewPath(originCity, destinationCity, newPath)) {
            pathLength = static_cast<int>(newPath.size());
            CountTransportationFeaturesAlongPath(newPath, originCity.GetOwner(), transportationFeatures, false);
        }
    }

    const Player::Trade & originPlayerTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    FixedPoint value(0);
    value += originPlayerTrade.GetYieldPerTradingPostInForeignCity(yield) *
             FixedPoint(transportationFeatures.foreignTradingPosts);
    value += originPlayerTrade.GetYieldPerTradingPostInOwnCity(yield) *
             FixedPoint(transportationFeatures.ownTradingPosts);
    FixedPoint valueFromPathLength =
        originPlayerTrade.GetYieldPerPathTile(yield) * FixedPoint(pathLength);
    valueFromPathLength += originPlayerTrade.GetYieldPerPathTile(yield) / FixedPoint(2);
    value += FixedPoint(valueFromPathLength.Floor());
    if (pathLength > 0 && yield == YIELD_GOLD) {
        int transportationEfficiencyScore = transportationFeatures.CalculateTransportationEfficiencyScore();
        FixedPoint transportationEfficiencyRatio = FixedPoint(transportationEfficiencyScore) / FixedPoint(pathLength);
        transportationEfficiencyRatio =
            transportationEfficiencyRatio <
                    FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO())
                ? transportationEfficiencyRatio
                : FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO());
        if (transportationEfficiencyRatio > FixedPoint(0)) {
            FixedPoint baseGoldAmount =
                CalculateOriginYieldFromPotentialRoute(originCity, destinationCity, yield);
            FixedPoint modifiedGoldAmount = baseGoldAmount * transportationEfficiencyRatio;
            value += modifiedGoldAmount;
        }
    }
    return value;
}

// Linux XP2 RVA 0x2c09140
void Manager::CalculateOriginYieldsFromPath(Player::CityID originCity,
                                            Player::CityID destinationCity,
                                            FixedPointBufferVector * paYields) const {
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    if (originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return;
    int pathLength = 0;
    PathTransportationFeatures transportationFeatures;
    const PlotIndexArray *const pExistingPath = GetExistingPath(originCity, destinationCity);
    if (pExistingPath) {
        pathLength = static_cast<int>(pExistingPath->size());
        CountTransportationFeaturesAlongPath(*pExistingPath, originCity.GetOwner(), transportationFeatures, false);
    } else {
        PlotIndexArray newPath;
        if (FindNewPath(originCity, destinationCity, newPath)) {
            pathLength = static_cast<int>(newPath.size());
            CountTransportationFeaturesAlongPath(newPath, originCity.GetOwner(), transportationFeatures, false);
        }
    }

    const Player::Trade & originPlayerTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
        const YieldTypes yield = static_cast<YieldTypes>(uiYield);
        (*paYields)[uiYield] += originPlayerTrade.GetYieldPerTradingPostInForeignCity(yield) *
                                FixedPoint(transportationFeatures.foreignTradingPosts);
        (*paYields)[uiYield] += originPlayerTrade.GetYieldPerTradingPostInOwnCity(yield) *
                                FixedPoint(transportationFeatures.ownTradingPosts);
        FixedPoint valueFromPathLength =
            originPlayerTrade.GetYieldPerPathTile(yield) * FixedPoint(pathLength);
        valueFromPathLength += originPlayerTrade.GetYieldPerPathTile(yield) / FixedPoint(2);
        (*paYields)[uiYield] += FixedPoint(valueFromPathLength.Floor());
        if (pathLength > 0 && yield == YIELD_GOLD) {
            int transportationEfficiencyScore = transportationFeatures.CalculateTransportationEfficiencyScore();
            FixedPoint transportationEfficiencyRatio = FixedPoint(transportationEfficiencyScore) / FixedPoint(pathLength);
            transportationEfficiencyRatio =
                transportationEfficiencyRatio <
                        FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO())
                    ? transportationEfficiencyRatio
                    : FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO());
            if (transportationEfficiencyRatio > FixedPoint(0)) {
                const FixedPoint baseGoldAmount =
                    CalculateOriginYieldFromPotentialRoute(originCity, destinationCity, yield);
                const FixedPoint modifiedGoldAmount = baseGoldAmount * transportationEfficiencyRatio;
                (*paYields)[uiYield] += modifiedGoldAmount;
            }
        }
    }
}

// Linux XP2 RVA 0x2c0ab70
Route & Manager::CreateTempRoute(Player::CityID originCity, Player::CityID destinationCity, ResourceTypes resourceType) {
    Route route;
    route.Initialize(-1, Context::Globals::GetGame()->GetCurrentGameTurn(), Player::UnitID(), originCity, destinationCity);
    m_tempRoutes.emplace_back(route);
    return m_tempRoutes.at(m_tempRoutes.size() - 1);
}

// Linux XP2 RVA 0x2c09600
FixedPoint Manager::CalculateOriginYieldFromModifiers(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       YieldTypes yield, ResourceTypes resourceType,
                                                       bool includeTempRoute) {
    if (yield != static_cast<YieldTypes>(-1)) {
        const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
        auto * storage = static_cast<FixedPoint *>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount));
        FixedPointBufferVector aYields(storage, uiYieldCount);
        CalculateOriginYieldsFromModifiers(originCity, destinationCity, &aYields, resourceType,
                                           includeTempRoute, yield);
        const FixedPoint result = aYields[static_cast<int>(yield)];
        return result;
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c096f0
void Manager::CalculateOriginYieldsFromModifiers(Player::CityID originCity,
                                                  Player::CityID destinationCity,
                                                  FixedPointBufferVector * paYields,
                                                  ResourceTypes resourceType,
                                                  bool includeTempRoute,
                                                  YieldTypes onlyYield) {
    const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity && pOriginCity->GetPlot() && pDestinationCity->GetPlot()) {
        Player::Instance & originOwner = Context::Globals::GetPlayer(originCity.GetOwner());
        Player::Instance & destinationOwner = Context::Globals::GetPlayer(destinationCity.GetOwner());
        const Player::Trade & originPlayerTrade = originOwner.GetTrade();
        const Player::Trade & destinationPlayerTrade = destinationOwner.GetTrade();
        const City::Trade & originCityTrade = pOriginCity->GetTrade();
        const City::Trade & destinationCityTrade = pDestinationCity->GetTrade();

        const auto initDestinationCityNumDistricts = [pDestinationCity]() {
            return pDestinationCity->GetDistricts().GetNumDistricts(true, true, false, true, false);
        };
        InitializeOnUse<int> varDestinationCityNumDistricts(initDestinationCityNumDistricts);
        const auto initDestinationCityNumLocalStrategicResources = [pDestinationCity]() {
            return pDestinationCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_STRATEGIC);
        };
        InitializeOnUse<int> varDestinationCityNumLocalStrategicResources(
            initDestinationCityNumLocalStrategicResources);
        const auto initDestinationCityNumLocalLuxuryResources = [pDestinationCity]() {
            return pDestinationCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_LUXURY);
        };
        InitializeOnUse<int> varDestinationCityNumLocalLuxuryResources(
            initDestinationCityNumLocalLuxuryResources);
        const auto initOriginCityNumDistricts = [pOriginCity]() {
            return pOriginCity->GetDistricts().GetNumDistricts(true, true, false, true, false);
        };
        InitializeOnUse<int> varOriginCityNumDistricts(initOriginCityNumDistricts);
        const auto initOriginCityNumLocalBonusResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_BONUS);
        };
        InitializeOnUse<int> varOriginCityNumLocalBonusResources(initOriginCityNumLocalBonusResources);
        const auto initOriginCityNumLocalLuxuryResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_LUXURY);
        };
        InitializeOnUse<int> varOriginCityNumLocalLuxuryResources(initOriginCityNumLocalLuxuryResources);
        const auto initOriginCityNumLocalStrategicResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_STRATEGIC);
        };
        InitializeOnUse<int> varOriginCityNumLocalStrategicResources(
            initOriginCityNumLocalStrategicResources);

        const bool bCityOwnersAllied = destinationOwner.GetDiplomacy().HasAllied(originCity.GetOwner());
        const bool bCityOwnersSuzerain =
            destinationOwner.GetInfluence().GetSuzerain() == originCity.GetOwner() ||
            originOwner.GetInfluence().GetSuzerain() == destinationCity.GetOwner();
        const bool bIntercontinental = pOriginCity->GetPlot()->GetContinentType() !=
                                       pDestinationCity->GetPlot()->GetContinentType();

        Route * rRoute = nullptr;
        if (includeTempRoute) {
            rRoute = EditRoute(originCity, destinationCity);
            if (!rRoute) rRoute = EditTempRoute(originCity, destinationCity);
            if (!rRoute) {
                rRoute = &CreateTempRoute(originCity, destinationCity, resourceType);
                Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteStarted.Dispatch(
                    originCity, destinationCity);
            }
        }

        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
            const YieldTypes yield = static_cast<YieldTypes>(uiYield);
            if (onlyYield != static_cast<YieldTypes>(-1) && yield != onlyYield) continue;
            FixedPoint value = originPlayerTrade.GetFlatYieldBonus(yield);
            if (domestic) {
                value += originPlayerTrade.GetFlatYieldBonusForDomestic(yield, false);
                value += originPlayerTrade.GetPerSpecialtyDistrictYieldBonusForDomestic(yield) *
                         FixedPoint(varDestinationCityNumDistricts.Get());
                if (bIntercontinental)
                    value += originPlayerTrade.GetFlatYieldBonusForDomestic(yield, true);
                value += originCityTrade.GetFlatYieldBonusForDomestic(yield);
                value += destinationCityTrade.GetFlatYieldBonusToOthersForDomestic(yield);
                const FixedPoint localBonusYield =
                    originCityTrade.GetYieldPerLocalBonusResourceForDomestic(yield);
                if (localBonusYield > FixedPoint(0))
                    value += localBonusYield * FixedPoint(varOriginCityNumLocalBonusResources.Get());
                const FixedPoint destinationStrategicYield =
                    originCityTrade.GetYieldPerDestinationStrategicResourceForDomestic(yield);
                if (destinationStrategicYield > FixedPoint(0))
                    value += destinationStrategicYield *
                             FixedPoint(varDestinationCityNumLocalStrategicResources.Get());
                if (originPlayerTrade.GetYieldPerFollower(yield) > FixedPoint(0) &&
                    originPlayerTrade.GetYieldPerFollowerReligion() != ReligionTypes::NO_RELIGION) {
                    value += originPlayerTrade.GetYieldPerFollower(yield) *
                        FixedPoint(pOriginCity->GetReligion().GetNumFollowers(
                            originPlayerTrade.GetYieldPerFollowerReligion()));
                }
                const uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot &&
                        pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() ==
                            pDestinationCity->GetID()) {
                        if (pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                            value += originPlayerTrade.GetOriginYieldPerImprovementAtDestination(
                                yield, pDestinationPlot->GetImprovementType());
                        }
                    }
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID()) {
                        if (pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                            value += originPlayerTrade.GetOriginYieldPerTerrainForDomestic(
                                yield, pOriginPlot->GetTerrainType());
                        }
                    }
                }
            } else {
                value += originPlayerTrade.GetFlatYieldBonusForInternational(yield, false);
                value += originPlayerTrade.GetPerSpecialtyDistrictYieldBonusForInternational(yield) *
                         FixedPoint(varDestinationCityNumDistricts.Get());
                value += originPlayerTrade.GetYieldBonusForProgressDifference(
                    yield, destinationCity.GetOwner());
                value += destinationPlayerTrade.GetFlatYieldBonusToOthers(yield);
                const FixedPoint flatYieldBonusToOthers =
                    destinationCityTrade.GetFlatYieldBonusToOthers(yield);
                if (destinationOwner.IsMinor() &&
                    destinationOwner.GetMinorCivBonus() != MinorCivBonusTypes::NO_MINOR_CIV_BONUS) {
                    const FixedPoint congressBonus(Player::Congress::Get(originOwner.GetID())
                        .GetSendTradeRouteByBonusTypeModifier(destinationOwner.GetMinorCivBonus()));
                    if (congressBonus > FixedPoint(0) && flatYieldBonusToOthers > FixedPoint(0)) {
                        const FixedPoint modifier = flatYieldBonusToOthers *
                            (FixedPoint(100) + congressBonus) / FixedPoint(100);
                        value += modifier;
                    }
                } else {
                    value += flatYieldBonusToOthers;
                }
                if (bIntercontinental)
                    value += originPlayerTrade.GetFlatYieldBonusForInternational(yield, true);
                if (originOwner.GetCulture().IsDominantOver(destinationOwner.GetID())) {
                    if (yield == YIELD_GOLD)
                        value += FixedPoint(Context::Globals::GetParameters()->
                            TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE());
                    value += originPlayerTrade.GetFlatYieldBonusForCulturalDominance(yield);
                }
                value += originCityTrade.GetFlatYieldBonusForInternational(yield);
                const FixedPoint localBonusYield =
                    originCityTrade.GetYieldPerLocalBonusResourceForInternational(yield);
                if (localBonusYield > FixedPoint(0))
                    value += localBonusYield * FixedPoint(varOriginCityNumLocalBonusResources.Get());
                const FixedPoint destinationLuxuryYield =
                    originCityTrade.GetYieldPerDestinationLuxuryResourceForInternational(yield);
                if (destinationLuxuryYield > FixedPoint(0))
                    value += destinationLuxuryYield *
                             FixedPoint(varDestinationCityNumLocalLuxuryResources.Get());
                const FixedPoint destinationStrategicYield =
                    originCityTrade.GetYieldPerDestinationStrategicResourceForInternational(yield);
                if (destinationStrategicYield > FixedPoint(0))
                    value += destinationStrategicYield *
                             FixedPoint(varDestinationCityNumLocalStrategicResources.Get());
                const FixedPoint localLuxuryYield =
                    originCityTrade.GetYieldPerLocalLuxuryResourceForInternational(yield);
                if (localLuxuryYield > FixedPoint(0))
                    value += localLuxuryYield * FixedPoint(varOriginCityNumLocalLuxuryResources.Get());
                const FixedPoint localStrategicYield =
                    originCityTrade.GetYieldPerLocalStrategicResourceForInternational(yield);
                if (localStrategicYield > FixedPoint(0))
                    value += localStrategicYield * FixedPoint(varOriginCityNumLocalStrategicResources.Get());
                if (destinationOwner.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
                    FixedPoint cityStateDistrictYield =
                        originPlayerTrade.GetCityStateDistrictTradeRouteBonus(yield);
                    cityStateDistrictYield *= FixedPoint(varOriginCityNumDistricts.Get());
                    value += cityStateDistrictYield;
                    const FixedPoint cityStateFlatYield = originPlayerTrade.GetFlatYieldBonusForCityState(yield);
                    value += cityStateFlatYield;
                }
                if (originPlayerTrade.GetYieldPerFollower(yield) > FixedPoint(0) &&
                    originPlayerTrade.GetYieldPerFollowerReligion() != ReligionTypes::NO_RELIGION) {
                    value += originPlayerTrade.GetYieldPerFollower(yield) *
                        FixedPoint(pOriginCity->GetReligion().GetNumFollowers(
                            originPlayerTrade.GetYieldPerFollowerReligion()));
                }
                if (bCityOwnersAllied) value += originPlayerTrade.GetOriginYieldForAllyRoute(yield);
                if (bCityOwnersSuzerain) value += originPlayerTrade.GetOriginYieldForSuzerainRoute(yield);

                const uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot &&
                        pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() ==
                            pDestinationCity->GetID()) {
                        if (pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                            value += originPlayerTrade.GetOriginYieldPerImprovementAtDestination(
                                yield, pDestinationPlot->GetImprovementType());
                        }
                    }
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID()) {
                        if (pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                            value += originPlayerTrade.GetOriginYieldPerTerrainForInternational(
                                yield, pOriginPlot->GetTerrainType());
                        }
                    }
                }

                const uint iNumOriginPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumOriginPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot &&
                        pOriginPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += originPlayerTrade.GetInternationalYieldPerImprovementAtOrigin(
                            yield, pOriginPlot->GetImprovementType());
                    }
                }
            }
            if (rRoute) value += rRoute->GetOriginYieldBonus(yield);
            (*paYields)[uiYield] = value;
        }
    } else {
        const Player::Instance * pOriginOwner =
            Player::Manager::GetInstance().GetValidPlayer(originCity.GetOwner());
        if (pOriginOwner) {
            const Player::Trade & originPlayerTrade = pOriginOwner->GetTrade();
            for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                if (onlyYield == static_cast<YieldTypes>(-1) ||
                    uiYield == static_cast<uint>(onlyYield))
                    (*paYields)[uiYield] = originPlayerTrade.GetFlatYieldBonus(
                        static_cast<YieldTypes>(uiYield));
            }
        } else {
            paYields->assign(uiYieldCount, FixedPoint(0));
        }
    }
}

// Linux XP2 RVA 0x2c0ac80
FixedPoint Manager::CalculateDestinationYieldFromModifiers(Player::CityID originCity,
                                                            Player::CityID destinationCity,
                                                            YieldTypes yield, ResourceTypes resourceType,
                                                            bool includeTempRoute) {
    if (yield == static_cast<YieldTypes>(-1)) return FixedPoint(0);
    const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    auto * storage = static_cast<FixedPoint *>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount));
    FixedPointBufferVector aYields(storage, uiYieldCount);
    CalculateDestinationYieldsFromModifiers(originCity, destinationCity, &aYields, resourceType,
                                            includeTempRoute, yield);
    return aYields[static_cast<int>(yield)];
}

// Linux XP2 RVA 0x2c0ad70
void Manager::CalculateDestinationYieldsFromModifiers(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       FixedPointBufferVector * paYields,
                                                       ResourceTypes resourceType,
                                                       bool includeTempRoute,
                                                       YieldTypes onlyYield) {
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));

    bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        Player::Instance & originOwner = Context::Globals::GetPlayer(originCity.GetOwner());
        Player::Instance & destinationOwner = Context::Globals::GetPlayer(destinationCity.GetOwner());
        const Player::Trade & originPlayerTrade = originOwner.GetTrade();
        const Player::Trade & destinationPlayerTrade = destinationOwner.GetTrade();
        const City::Trade & originCityTrade = pOriginCity->GetTrade();
        const City::Trade & destinationCityTrade = pDestinationCity->GetTrade();
        bool bCityOwnersAllied = destinationOwner.GetDiplomacy().HasAllied(originCity.GetOwner());
        const bool bCityOwnersSuzerain =
            destinationOwner.GetInfluence().GetSuzerain() == originCity.GetOwner() ||
            originOwner.GetInfluence().GetSuzerain() == destinationCity.GetOwner();

        Route * pRoute = nullptr;
        if (includeTempRoute) {
            pRoute = EditRoute(originCity, destinationCity);
            if (!pRoute) pRoute = EditTempRoute(originCity, destinationCity);
            if (!pRoute) {
                pRoute = &CreateTempRoute(originCity, destinationCity, resourceType);
                Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteStarted.Dispatch(
                    originCity, destinationCity);
            }
        }

        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
            if (onlyYield != static_cast<YieldTypes>(-1) && uiYield != static_cast<uint>(onlyYield)) continue;
            YieldTypes yield = static_cast<YieldTypes>(uiYield);
            FixedPoint value(0);
            if (domestic) {
                uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot && pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() == pDestinationCity->GetID() &&
                        pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += destinationPlayerTrade.GetDestinationYieldPerImprovementAtDestination(
                            yield, pDestinationPlot->GetImprovementType());
                    }

                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID() &&
                        pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                        value += destinationPlayerTrade.GetDestinationYieldPerTerrainForDomestic(
                            yield, pOriginPlot->GetTerrainType());
                    }
                }
            } else {
                value += destinationCityTrade.GetFlatYieldBonusFromOthers(yield);
                if (bCityOwnersAllied) {
                    const Player::Trade & originPlayerTrade =
                        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
                    value += originPlayerTrade.GetDestinationYieldForAllyRoute(yield);
                }
                if (bCityOwnersSuzerain) {
                    const Player::Trade & originPlayerTrade =
                        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
                    value += originPlayerTrade.GetDestinationYieldForSuzerainRoute(yield);
                }

                uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot && pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() == pDestinationCity->GetID() &&
                        pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += destinationPlayerTrade.GetDestinationYieldPerImprovementAtDestination(
                            yield, pDestinationPlot->GetImprovementType());
                    }

                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID() &&
                        pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                        value += destinationPlayerTrade.GetDestinationYieldPerTerrainForInternational(
                            yield, pOriginPlot->GetTerrainType());
                    }
                }
            }
            if (pRoute) value += pRoute->GetOriginYieldBonus(yield);
            (*paYields)[uiYield] = value;
        }
    } else {
        paYields->assign(uiYieldCount, FixedPoint(0));
    }
}

// Linux XP2 RVA 0x2c0b460
FixedPoint Manager::CalculateOriginReligiousPressureFromPotentialRoute(Player::CityID originCity,
                                                                        Player::CityID destinationCity,
                                                                        ReligionTypes religion) const {
    FixedPoint value(0);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pDestinationCity || pDestinationCity->GetReligion().GetMajorityReligion() != religion) return value;
    value += FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN());
    if (originCity.GetPlayer() == PlayerTypes::NO_PLAYER) return value;
    const Player::Instance & kRouteOwnerPlayer =
        Context::Globals::GetGame()->GetPlayer(originCity.GetPlayer());
    const int modifier = kRouteOwnerPlayer.GetReligion().GetSpreadTradeRoutePressureOriginModifier();
    value += value * FixedPoint(modifier) / FixedPoint(100);
    return value;
}

// Linux XP2 RVA 0x2c0b570
FixedPoint Manager::CalculateDestinationReligiousPressureFromPotentialRoute(Player::CityID originCity,
                                                                             Player::CityID destinationCity,
                                                                             ReligionTypes religion) const {
    FixedPoint value(0);
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    if (!pOriginCity || pOriginCity->GetReligion().GetMajorityReligion() != religion) return value;
    value += FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION());
    if (originCity.GetPlayer() == PlayerTypes::NO_PLAYER) return value;
    const Player::Instance & kRouteOwnerPlayer =
        Context::Globals::GetGame()->GetPlayer(originCity.GetPlayer());
    const int modifier = kRouteOwnerPlayer.GetReligion().GetSpreadTradeRoutePressureDestinationModifier();
    value += value * FixedPoint(modifier) / FixedPoint(100);
    return value;
}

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

// Linux XP2 RVA 0x2c0c2d0
void Manager::OnCityDestroyed(City::Instance * city) {
    if (city && Context::Globals::GetGame() && !Context::Globals::GetGame()->IsUninitializing()) {
        CityRouteInfoArray removedRoutes;
        m_kGraph.RemoveRoutesByCity(city->GetComponentID(), removedRoutes);
        CleanupRemovedRoutes(removedRoutes, true, RouteEndedReason::CITY_DESTROYED);

        Player::Instance & kCityOwner = Context::Globals::EditPlayer(city->GetOwner());
        const Map::Instance & kMap = Map::GetInstance();
        PlotCoord newTraderLocation;
        newTraderLocation.SetInvalid();
        int closestDistance = 0x7fffffff;
        for (const City::Instance & kCity : kCityOwner.GetCities()) {
            if (kCity.GetComponentID() != city->GetComponentID() && !kCity.IsDelayedDeath()) {
                int distance = kMap.GetPlotDistance(city->GetLocation(), kCity.GetLocation());
                if (distance < closestDistance) {
                    closestDistance = distance;
                    newTraderLocation = kCity.GetLocation();
                }
            }
        }
        if (newTraderLocation.IsValid()) {
            for (Unit::Instance & kUnit : kCityOwner.EditUnits()) {
                if (kUnit.GetLocation() == city->GetLocation()) {
                    const Definition::Unit *const pkUnitInfo = kUnit.GetDefinition();
                    if (pkUnitInfo && pkUnitInfo->IsMakeTradeRoute() &&
                        !kUnit.GetTrade().IsOnActiveRoute()) {
                        Unit::Placement::Set(&kUnit, newTraderLocation, 0, 0);
                        Unit::Operations::Manager::Edit().Clear(&kUnit);
                        kUnit.FinishMoves();
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2c071a0
void Manager::PlunderTrader(Unit::Instance & plunderingUnit, Unit::Instance & traderUnit,
                            PlayerTypes plunderPlayer) {
    Player::Instance & kPlunderPlayer = Context::Globals::GetPlayer(plunderPlayer);
    FixedPoint plunderGold(0);
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_SUMMARY_NO_ROUTE");
    szSummary << kPlunderPlayer.GetCivilizationDescription();

    if (traderUnit.GetTrade().IsOnActiveRoute()) {
        const PlotCoord traderLocation = traderUnit.GetLocation();
        const Player::CityID originCity = traderUnit.GetTrade().GetLastOriginTradeCity();
        const Player::CityID destinationCity = traderUnit.GetTrade().GetLastDestinationTradeCity();
        if (!HasOutgoingRoute(originCity, destinationCity)) return;
        CityRouteInfo removedRoute;
        m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, removedRoute);
        for (const auto * yieldDefinition : Definitions::GetYieldDefinitions()) {
            const YieldTypes yield = static_cast<YieldTypes>(yieldDefinition->GetCollectionIndex());
            const FixedPoint baseValue = removedRoute.m_kRoute.GetOriginYieldAmount(yield) +
                                         removedRoute.m_kRoute.GetDestinationYieldAmount(yield);
            const FixedPoint multiplier(yield == YIELD_GOLD ? 1 :
                Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS());
            plunderGold += baseValue * multiplier;
        }
        plunderGold *= FixedPoint(Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->TRADE_ROUTE_TURN_DURATION_BASE()) / 2);
        CleanupRemovedRoute(removedRoute, false, RouteEndedReason::PLUNDERED);

        const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
        const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
        if (pOriginCity && pDestinationCity) {
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_SUMMARY_ACTIVE_ROUTE");
            szSummary << kPlunderPlayer.GetCivilizationDescription();
            szSummary << pOriginCity->GetName();
            szSummary << pDestinationCity->GetName();
        }
        Reporting::Notification::Send(traderUnit.GetOwner(), Reporting::Notification::Type(0x6aaeb91fu),
                                      traderUnit.GetComponentID(),
                                      traderLocation, szMessage, szSummary);
        Context::Globals::GetGame()->GetSignals().TradeRoutePlundered.Dispatch(
            &plunderingUnit, &traderUnit, traderLocation);
    }

    plunderGold = plunderGold.AsInt() > 50 ? plunderGold.AsInt() : 50;
    FixedPoint plunderYieldModifier(plunderingUnit.GetCombatModifiers().GetPlunderYieldModifier());
    if (plunderYieldModifier > FixedPoint(0)) {
        FixedPoint extraPlunderGold = plunderGold * plunderYieldModifier / FixedPoint(100);
        plunderGold += extraPlunderGold;
    }
    kPlunderPlayer.GrantYield(YIELD_GOLD, FixedPoint(plunderGold.AsInt()));
    if (Context::Globals::ObserverCanSeePlayer(traderUnit.GetOwner()) ||
        Context::Globals::ObserverCanSeePlayer(plunderPlayer)) {
        Localization::String szGold = Localization::Lookup("LOC_KILL_GOLD");
        szGold << plunderGold.AsInt();
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<uint>(YIELD_GOLD)),
                               traderUnit.GetComponentID(), traderUnit.GetLocation(), szGold);
    }
}

// Linux XP2 RVA 0x2c07800
void Manager::RelocateTrader(Unit::Instance * pTraderUnit, PlotCoord preferredLocation) {
    if (!pTraderUnit || pTraderUnit->GetTrade().IsOnActiveRoute()) return;
    Player::Instance & kOwner = Context::Globals::EditPlayer(pTraderUnit->GetOwner());
    const Map::Instance & kMap = Map::GetInstance();
    const PlotCoord originalTraderLocation = pTraderUnit->GetLocation();
    PlotCoord newTraderLocation;
    newTraderLocation.SetInvalid();
    int closestDistance = 0x7fffffff;
    for (const City::Instance & kCity : kOwner.GetCities()) {
        if (kCity.IsDelayedDeath()) continue;
        if (preferredLocation.IsValid() && preferredLocation != originalTraderLocation &&
            preferredLocation == kCity.GetLocation()) {
            newTraderLocation = kCity.GetLocation();
            break;
        }
        const int distance = kMap.GetPlotDistance(originalTraderLocation, kCity.GetLocation());
        if (distance < closestDistance) {
            closestDistance = distance;
            newTraderLocation = kCity.GetLocation();
        }
    }
    if (newTraderLocation.IsValid() && originalTraderLocation != newTraderLocation) {
        Unit::Placement::Set(pTraderUnit, newTraderLocation, 0, 0);
        Unit::Operations::Manager::Edit().Clear(pTraderUnit);
        pTraderUnit->FinishMoves();
    }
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

namespace GameCore::Trade {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c06800
uint Manager::ms_uiComponentID;

} // namespace GameCore::Trade
