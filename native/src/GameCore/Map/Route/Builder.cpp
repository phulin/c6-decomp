#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Message/Signal.inl"

#include <array>
#include <cstdint>

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcd420
void Builder::SetRouteType(int iX, int iY, GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    SetRouteType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eResponsiblePlayer);
}

// Linux XP2 RVA 0x2bcd460
void Builder::SetRouteType(GameCore::Map::Plot::Instance* pkPlot,
                           GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    const GameCore::RouteTypes eOldValue = pkPlot->GetRouteType();
    if (eNewValue == eOldValue) return;

    SetRoutePillaged(pkPlot, false);
    if (eOldValue != static_cast<GameCore::RouteTypes>(-1)) {
        auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
        if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            GameCore::Reporting::Event::Type event(0xc197426a);
            const GameCore::PlotCoord location = pkPlot->GetLocation();
            GameCore::Reporting::Event::Send(event, location);
        }
    }

    pkPlot->m_kVariants.m_eRouteType = static_cast<std::int8_t>(eNewValue);
    if (eNewValue == static_cast<GameCore::RouteTypes>(-1)) {
        pkPlot->m_kVariants.m_eRouteEra = -1;
        pkPlot->m_kVariants.m_bRouteIsBridgey = false;
    } else {
        const GameCore::Definition::Route* const pkNewRouteInfo =
            GameCore::Definitions::GetRouteDefinitions().At(
                static_cast<unsigned int>(eNewValue));
        if (!pkNewRouteInfo) return;

        const GameCore::Definition::Era* const pkNewRouteEraInfo =
            pkNewRouteInfo->GetPrereqEraReference();
        GameCore::EraTypes eRouteEra;
        if (pkNewRouteEraInfo)
            eRouteEra = static_cast<GameCore::EraTypes>(
                pkNewRouteEraInfo->GetCollectionIndex());
        else
            eRouteEra = GameCore::Rules::Era::Get().GetFirstEra();
        pkPlot->m_kVariants.m_eRouteEra = static_cast<std::int8_t>(eRouteEra);
        pkPlot->m_kVariants.m_bRouteIsBridgey =
            pkNewRouteInfo->IsSupportsBridges();
        RestoreVisualState(pkPlot, true);
    }

    if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
        if (pkGame) {
            auto& routeChanged = pkGame->GetSignals().OnRouteChanged;
            const GameCore::PlotCoord location = pkPlot->GetLocation();
            routeChanged.Dispatch(location, eNewValue, eResponsiblePlayer);
        }
    }
}

// Linux XP2 RVA 0x2bcd5c0
void Builder::SetRouteType(const GameCore::PlotCoord& kLocation,
                           GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    SetRouteType(Context::Globals::EditMap()->EditPlot(kLocation), eNewValue, eResponsiblePlayer);
}

// Linux XP2 RVA 0x2bcd600
void Builder::SetRoutePillaged(GameCore::Map::Plot::Instance* pkPlot, bool bPillaged) {
    const bool bWasPillaged = pkPlot->IsRoutePillaged();
    if (bWasPillaged != bPillaged) {
        pkPlot->m_kVariants.m_bRoutePillaged = bPillaged;
        RouteConnectivity nConnectivityMask = CalculateRouteConnectivity(pkPlot, 0x3f);
        auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
        if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            GameCore::Reporting::Event::Type event(0x7b65ff2e, 0x51330671);
            GameCore::Reporting::Event::Send(
                event, pkPlot->GetLocation(), nConnectivityMask.GetHighBits(),
                nConnectivityMask.GetLowBits());
        }
    }
}

// Linux XP2 RVA 0x2bcd8d0
void Builder::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    SetRoutePillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged);
}

// Linux XP2 RVA 0x2bcd910
void Builder::SetRoutePillaged(const GameCore::PlotCoord& kLocation, bool bPillaged) {
    SetRoutePillaged(Context::Globals::EditMap()->EditPlot(kLocation), bPillaged);
}

// Linux XP2 RVA 0x2bcd6c0
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance* pkPlot, const bool bFull) {
    const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
    if (eRoute == static_cast<GameCore::RouteTypes>(-1)) return true;

    const uint32 NeighborsToUpdate = bFull ? 0x3f : 0x1c;
    RouteConnectivity nConnectivityMask =
        CalculateRouteConnectivity(pkPlot, NeighborsToUpdate);
    auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        GameCore::Reporting::Event::Type event(0x5d0f4014);
        const GameCore::PlotCoord location = pkPlot->GetLocation();
        GameCore::Reporting::Event::Send(
            event, location, nConnectivityMask.GetHighBits(),
            nConnectivityMask.GetLowBits());
    }

    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    for (GameCore::Player::Instance* pkPlayer : players) {
        const auto& playerVisibility =
            Context::Globals::GetPlayerVisibility(pkPlayer->GetID());
        const GameCore::PlotCoord location = pkPlot->GetLocation();
        if (playerVisibility.IsVisible(location)) {
            kVisManager.SetRevealedRouteType(pkPlayer->GetID(), pkPlot->GetIndex(), eRoute);
        }
    }

    kVisManager.SetRevealedRouteType(static_cast<GameCore::PlayerTypes>(1000),
                                     pkPlot->GetIndex(), eRoute);
    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::PlayerTypes observer = Context::Globals::GetLocalObserver();
        if (kVisManager.GetRevealedRouteType(observer, pkPlot->GetIndex()) == eRoute) {
            GameCore::Reporting::Event::Type event(0x33d8725a);
            const GameCore::PlotCoord location = pkPlot->GetLocation();
            const GameCore::PlayerTypes currentObserver =
                Context::Globals::GetLocalObserver();
            const auto state = kVisManager.GetVisibility(currentObserver).GetRevealedState(
                static_cast<unsigned int>(pkPlot->GetIndex()));
            GameCore::Reporting::Event::Send(event, location, static_cast<int>(state));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2bcd940
GameCore::Map::Route::Connections Builder::CalculateRouteConnectivity(
    const GameCore::Map::Plot::Instance* pkPlot, const uint32 NeighborsToUpdate) {
    RouteConnectivity nRouteConnectivityMask;
    if (!pkPlot) return nRouteConnectivityMask;
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap) return nRouteConnectivityMask;

    GameCore::RouteTypes pNeighboringRoutes[6] = {
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1)
    };
    for (uint32 nDirection = 0; nDirection != 6; ++nDirection) {
        const GameCore::Map::Plot::Instance* pkNeighboringPlot =
            pkMap->GetAdjacentPlot(
                pkPlot->GetLocation(),
                static_cast<GameCore::DirectionTypes>(nDirection));
        if (pkNeighboringPlot)
            pNeighboringRoutes[nDirection] = pkNeighboringPlot->GetRouteType();
    }

    for (uint32 nDirIn = 0; nDirIn < 6; ++nDirIn) {
        if (pNeighboringRoutes[nDirIn] ==
            static_cast<GameCore::RouteTypes>(-1))
            continue;

        bool bTwoEdges = false;
        for (uint32 nDirOut = 0; nDirOut < 6; ++nDirOut) {
            if (nDirIn != nDirOut &&
                pNeighboringRoutes[nDirOut] !=
                    static_cast<GameCore::RouteTypes>(-1)) {
                const GameCore::DirectionTypes eDirIn =
                    static_cast<GameCore::DirectionTypes>(nDirIn);
                const GameCore::DirectionTypes eDirOut =
                    static_cast<GameCore::DirectionTypes>(nDirOut);
                nRouteConnectivityMask.SetConnection(eDirIn, eDirOut);
                bTwoEdges = true;
            }
        }

        const GameCore::Map::Plot::Instance* pkNeighboringPlot =
            pkMap->GetAdjacentPlot(
                pkPlot->GetLocation(),
                static_cast<GameCore::DirectionTypes>(nDirIn));
        if (pkNeighboringPlot &&
            pkNeighboringPlot->GetRouteType() !=
                static_cast<GameCore::RouteTypes>(-1) &&
            (NeighborsToUpdate & (1u << nDirIn))) {
            RouteConnectivity nNeighboringConnectivityMask =
                CalculateRouteConnectivity(pkNeighboringPlot, 0);
            auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
            if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
                GameCore::Reporting::Event::Type event(0x7b65ff2e, 0xa5eea1c0);
                GameCore::Reporting::Event::Send(
                    event, pkNeighboringPlot->GetLocation(),
                    nNeighboringConnectivityMask.GetHighBits(),
                    nNeighboringConnectivityMask.GetLowBits());
            }
        }

        if (bTwoEdges) continue;
        nRouteConnectivityMask.SetBits(
            (std::uint64_t(nDirIn + 1) << 60) & UINT64_C(0x7000000000000000));
        break;
    }
    return nRouteConnectivityMask;
}

// Linux XP2 RVA 0x2bcdb40
bool Builder::CanHaveRoute(const GameCore::PlotCoord& kLocation,
                           GameCore::RouteTypes eRoute) const {
    return CanHaveRoute(Context::Globals::GetMap()->GetPlot(kLocation), eRoute);
}

// Linux XP2 RVA 0x2bcdb70
bool Builder::CanHaveRoute(const GameCore::Map::Plot::Instance* pkPlot,
                           GameCore::RouteTypes eRoute) const {
    if (!pkPlot) return false;
    if (eRoute == static_cast<GameCore::RouteTypes>(-1)) return true;
    if (pkPlot->IsWater()) return false;

    const GameCore::Definition::Route* const pkRouteInfo =
        GameCore::Definitions::GetRouteDefinitions().At(
            static_cast<unsigned int>(eRoute));
    if (!pkRouteInfo) return false;
    if (pkRouteInfo->IsPlacementRequiresRoutePresent() && !pkPlot->IsRoute())
        return false;

    const GameCore::RouteTypes eExistingRoute = pkPlot->GetRouteType();
    if (eExistingRoute != static_cast<GameCore::RouteTypes>(-1)) {
        const GameCore::Definition::Route* const pkExistingRouteInfo =
            GameCore::Definitions::GetRouteDefinitions().At(
                static_cast<unsigned int>(eExistingRoute));
        if (pkExistingRouteInfo &&
            pkExistingRouteInfo->GetPlacementValue() >
                pkRouteInfo->GetPlacementValue())
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bcdc10
GameCore::RouteTypes Builder::GetBestRouteToBuild(
    const GameCore::PlotCoord& kLocation, GameCore::PlayerTypes ePlayer,
    GameCore::UnitTypes eBuildUnit) const {
    return GetBestRouteToBuild(Context::Globals::GetMap()->GetPlot(kLocation),
                               ePlayer, eBuildUnit);
}

// Linux XP2 RVA 0x2bcdc40
GameCore::RouteTypes Builder::GetBestRouteToBuild(
    const GameCore::Map::Plot::Instance* pkPlot, GameCore::PlayerTypes ePlayer,
    GameCore::UnitTypes eBuildUnit) const {
    GameCore::RouteTypes eBestRoute = static_cast<GameCore::RouteTypes>(-1);
    if (!pkPlot || ePlayer == static_cast<GameCore::PlayerTypes>(-1))
        return eBestRoute;

    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    int iBestValue = -1;
    for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
        if (!pkRouteInfo) continue;
        if (iBestValue >= pkRouteInfo->GetPlacementValue()) continue;

        const GameCore::RouteTypes eRoute =
            static_cast<GameCore::RouteTypes>(pkRouteInfo->GetCollectionIndex());
        if (!CanHaveRoute(pkPlot, eRoute)) continue;
        if (pkRouteInfo->IsPlacementRequiresOwnedTile() &&
            pkPlot->GetOwner() != ePlayer)
            continue;

        const GameCore::Definition::Era* const pkPrereqEraInfo =
            pkRouteInfo->GetPrereqEraReference();
        if (pkPrereqEraInfo) {
            const GameCore::EraTypes ePlayerEra = kPlayer.GetEra();
            const GameCore::EraTypes ePrereqEra =
                static_cast<GameCore::EraTypes>(
                    pkPrereqEraInfo->GetCollectionIndex());
            if (ePlayerEra != ePrereqEra &&
                GameCore::Rules::Era::Get().GetMaxEra(ePlayerEra, ePrereqEra) ==
                    ePrereqEra)
                continue;
        }

        const GameCore::Definition::Route_XP2* const pkRouteXP2Info =
            GameCore::Definitions::GetRoute_XP2Definitions().Find(
                pkRouteInfo->GetRouteTypeHash());
        if (pkRouteXP2Info) {
            if (pkRouteXP2Info->IsBuildOnlyWithUnit() &&
                eBuildUnit == static_cast<GameCore::UnitTypes>(-1))
                continue;
            if (pkRouteXP2Info->GetPrereqTechReference()) {
                const GameCore::TechTypes ePrereqTech =
                    static_cast<GameCore::TechTypes>(
                        pkRouteXP2Info->GetPrereqTechReference()->GetCollectionIndex());
                if (!kPlayer.GetTechs().HasTech(ePrereqTech)) continue;
            }
        }

        eBestRoute = eRoute;
        iBestValue = pkRouteInfo->GetPlacementValue();
    }

    const GameCore::PlayerTypes eOwner = pkPlot->GetOwner();
    if (eOwner != static_cast<GameCore::PlayerTypes>(-1)) {
        const GameCore::Player::Instance& kOwner =
            Context::Globals::GetPlayer(eOwner);
        const int iLevelBoost = kOwner.GetTrade().GetImprovedRouteLevel();
        if (iBestValue >= 0 && iLevelBoost > 0) {
            const int iPlacementValueToFind = iBestValue + iLevelBoost;
            for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
                if (!pkRouteInfo) continue;
                const GameCore::Definition::Route_XP2* const pkRouteXP2Info =
                    GameCore::Definitions::GetRoute_XP2Definitions().Find(
                        pkRouteInfo->GetRouteTypeHash());
                if (pkRouteXP2Info && pkRouteXP2Info->IsBuildOnlyWithUnit())
                    continue;
                if (pkRouteInfo->GetPlacementValue() == iPlacementValueToFind)
                    eBestRoute = static_cast<GameCore::RouteTypes>(
                        pkRouteInfo->GetCollectionIndex());
            }
        }
    }
    return eBestRoute;
}

// Linux XP2 RVA 0x2bcdf00
GameCore::RouteTypes Builder::GetBestRoutePossibleInGame() const {
    GameCore::RouteTypes eBestRoute = static_cast<GameCore::RouteTypes>(-1);
    int iBestValue = -1;
    for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
        if (!pkRouteInfo) continue;
        const int iPlacementValue = pkRouteInfo->GetPlacementValue();
        if (iPlacementValue <= iBestValue) continue;
        eBestRoute = static_cast<GameCore::RouteTypes>(
            pkRouteInfo->GetCollectionIndex());
        iBestValue = pkRouteInfo->GetPlacementValue();
    }
    return eBestRoute;
}

// Linux XP2 RVA 0x2bcdf80
void Builder::PlaceRouteForPlayer(GameCore::City::Instance* pkFromCity,
                                  GameCore::City::Instance* pkToCity,
                                  GameCore::PlayerTypes ePlayer) {
    if (!pkFromCity || !pkToCity ||
        ePlayer == static_cast<GameCore::PlayerTypes>(-1))
        return;
    if (pkFromCity->GetLocation() != pkToCity->GetLocation()) {
        const GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
        if (!pkGame) return;

        GameCore::Trade::Manager& kTradeManager = GameCore::Trade::Manager::Edit();
        if (kTradeManager.HasExistingPath(pkFromCity->GetComponentID(),
                                          pkToCity->GetComponentID())) {
            const GameCore::Trade::PlotIndexArray* pkPath =
                kTradeManager.GetExistingPath(pkFromCity->GetComponentID(),
                                              pkToCity->GetComponentID());
            if (pkPath)
                kTradeManager.PlaceRoadAlongPath(*pkPath, ePlayer);
        } else {
            GameCore::Trade::PlotIndexArray kNewPath;
            const bool bFoundNewPath =
                kTradeManager.FindNewPath(pkFromCity->GetComponentID(),
                                          pkToCity->GetComponentID(), kNewPath);
            if (bFoundNewPath) {
                kTradeManager.m_kGraph.AddPathToCity(
                    pkFromCity->GetComponentID(), pkToCity->GetComponentID(), kNewPath);
                kTradeManager.PlaceRoadAlongPath(kNewPath, ePlayer);
            }
        }
    }
}

// Linux XP2 RVA 0x2bce120
void Builder::UpgradePlayerRoutes(GameCore::PlayerTypes ePlayer) {
    GameCore::Map::IInstance* pkMap = Context::Globals::EditMap();
    if (!pkMap) return;
    const int iNumPlots = pkMap->GetPlotCount();
    if (iNumPlots <= 0) return;

    for (int iI = 0; iI < iNumPlots; ++iI) {
        GameCore::Map::Plot::Instance* pkPlot =
            pkMap->EditPlot(iI);
        if (!pkPlot || pkPlot->GetOwner() != ePlayer || !pkPlot->IsRoute())
            continue;

        const GameCore::RouteTypes eNewRoute =
            GetBestRouteToBuild(pkPlot, ePlayer,
                                static_cast<GameCore::UnitTypes>(-1));
        if (eNewRoute == static_cast<GameCore::RouteTypes>(-1) ||
            !CanHaveRoute(pkPlot, eNewRoute))
            continue;

        const GameCore::RouteTypes eOldRoute = pkPlot->GetRouteType();
        const bool bOldRoutePillaged = pkPlot->IsRoutePillaged();
        if (eOldRoute != eNewRoute) {
            SetRouteType(pkPlot, eNewRoute, ePlayer);
            if (bOldRoutePillaged) SetRoutePillaged(pkPlot, true);
        }
    }
}

// Linux XP2 RVA 0x2bce280
bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance* pkPlot) {
    const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
    if (eRoute == static_cast<GameCore::RouteTypes>(-1)) return true;

    auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
    if (kVisManager.AreVisibilityUpdateMessagesDisabled()) return true;
    const GameCore::PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    if (kVisManager.GetRevealedRouteType(ePlayer, pkPlot->GetIndex()) != eRoute)
        return true;

    GameCore::Reporting::Event::Type event(0x33d8725a);
    const GameCore::PlotCoord location = pkPlot->GetLocation();
    const GameCore::PlayerTypes eCurrentPlayer = Context::Globals::GetLocalObserver();
    const auto state = kVisManager.GetVisibility(eCurrentPlayer).GetRevealedState(
        static_cast<unsigned int>(pkPlot->GetIndex()));
    GameCore::Reporting::Event::Send(event, location, static_cast<int>(state));
    return true;
}

// Linux XP2 RVA 0x2bce340
bool Builder::RestoreVisibility() {
    const GameCore::Map::IInstance* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < pkMap->GetPlotCount(); ++iI)
        RestoreVisibility(pkMap->GetPlotUnchecked(iI));
    return true;
}

// Linux XP2 RVA 0x2bce390
bool Builder::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    bool bResult = true;
    if (ePrevPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return RestoreVisibility();

    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::IInstance& kMapInterface = kMap;
    const GameCore::Map::Player::Visibility::Manager& kPlayerVisManager =
        kMap.GetPlayerVisibility();
    const GameCore::PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    if (ePlayer == ePrevPlayer) return bResult;

    const GameCore::Map::Player::Visibility::Instance& kPlayerVis =
        Context::Globals::GetPlayerVisibility(ePlayer);
    const GameCore::Map::Player::Visibility::Instance& kPrevPlayerVis =
        Context::Globals::GetPlayerVisibility(ePrevPlayer);
    for (int iI = 0; iI < kMapInterface.GetPlotCount(); ++iI) {
        const GameCore::Map::Plot::Instance* pkPlot =
            kMapInterface.GetPlotUnchecked(iI);
        const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
        if (eRoute == static_cast<GameCore::RouteTypes>(-1)) continue;

        const bool bPrevCouldSeeRoute =
            kPlayerVisManager.GetRevealedRouteType(ePrevPlayer, iI) == eRoute;
        const auto ePrevRevealedState =
            kPrevPlayerVis.GetRevealedState(static_cast<unsigned int>(iI));
        const bool bCanSeeRoute =
            kPlayerVisManager.GetRevealedRouteType(ePlayer, iI) == eRoute;
        const auto eRevealedState =
            kPlayerVis.GetRevealedState(static_cast<unsigned int>(iI));
        if (ePrevRevealedState != eRevealedState ||
            bPrevCouldSeeRoute != bCanSeeRoute) {
            GameCore::Reporting::Event::Type event(0x33d8725a);
            const GameCore::PlotCoord location = pkPlot->GetLocation();
            GameCore::Reporting::Event::Send(event, location,
                                             static_cast<int>(eRevealedState));
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2bce500
bool Builder::HasTwoCitiesConnectedByRoute(
    const GameCore::PlotCoord kLocation, GameCore::RouteTypes eNeededRouteType,
    GameCore::PlayerTypes eCitiesOwner,
    eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord>& foundCities) const {
    foundCities.first.SetInvalid();
    foundCities.second.SetInvalid();
    const GameCore::Map::Instance* const pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;

    eastl::hash_set<int, eastl::hash<int>, eastl::equal_to<int>,
                    eastl::allocator, false> visited;
    FindTwoCitiesConnectedByRoute(kLocation, eNeededRouteType, eCitiesOwner,
                                  foundCities, visited, pkMap);
    return foundCities.first.IsValid() && foundCities.second.IsValid();
}

// Linux XP2 RVA 0x2bce5f0
bool Builder::FindTwoCitiesConnectedByRoute(
    const GameCore::PlotCoord kLocation, GameCore::RouteTypes eNeededRouteType,
    GameCore::PlayerTypes eCitiesOwner,
    eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord>& foundCities,
    eastl::hash_set<int, eastl::hash<int>, eastl::equal_to<int>,
                    eastl::allocator, false>& visited,
    const GameCore::Map::Instance* pkMap) const {
    if (foundCities.first.IsValid() && foundCities.second.IsValid()) return true;
    if (!pkMap) return false;

    const GameCore::Map::Plot::Instance* const pkPlot = pkMap->GetPlot(kLocation);
    if (!pkPlot) return false;
    if (visited.count(pkPlot->GetIndex())) return false;
    const int iPlotIndex = pkPlot->GetIndex();
    visited.insert(iPlotIndex);

    if (pkPlot->IsCity()) {
        if (pkPlot->GetOwner() == eCitiesOwner) {
            if (!foundCities.first.IsValid()) {
                foundCities.first = kLocation;
            } else if (!foundCities.second.IsValid()) {
                foundCities.second = kLocation;
                return true;
            }
        }
    } else if (pkPlot->GetRouteType() != eNeededRouteType) {
        return false;
    }

    bool bFoundTwoCities = false;
    // Linux XP2 RVA 0x2bce900
    auto visitNeighbor =
        [this, &bFoundTwoCities, eNeededRouteType, eCitiesOwner, &foundCities,
         &visited, pkMap](const GameCore::Map::Plot::Instance* pkNeighboringPlot) {
            if (!pkNeighboringPlot) return;
            if (bFoundTwoCities) return;
            bFoundTwoCities = FindTwoCitiesConnectedByRoute(
                pkNeighboringPlot->GetLocation(), eNeededRouteType, eCitiesOwner,
                foundCities, visited, pkMap);
        };
    pkMap->IterateNeighbors(pkPlot, 1, visitNeighbor);
    return bFoundTwoCities;
}

} // namespace GameCore::Map::Route
