#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/LocalOptions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Trade/TradePathCacheData.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Platform/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "fastdelegate/MakeDelegate.inl"

// Linux XP2 RVA 0x2c10230
uint GameCore::Trade::Movement::GetMaxPathFinders() const {
    return m_uiMaxPathFinders;
}

namespace GameCore::Trade {

Movement Movement::ms_kInstance;

// Linux XP2 RVA 0x2c0f420
Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1) {}

// Linux XP2 RVA 0x2c0f440
Movement::~Movement() = default;

} // namespace GameCore::Trade

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c0f450
void Movement::Initialize(GameCore::Map::Instance * pkParent) {
    m_pkParent = pkParent;
    if (m_kPathFinders.size() > m_uiMaxPathFinders)
        m_kPathFinders.resize(m_uiMaxPathFinders);

    for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end();) {
        auto * pkPathfinder = itr->get();
        if (pkPathfinder->GetWidth() != m_pkParent->GetGridWidth() ||
            pkPathfinder->GetHeight() != m_pkParent->GetGridHeight()) {
            itr = m_kPathFinders.erase(itr);
            itr = m_kPathFinders.begin();
        } else {
            pkPathfinder->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
            pkPathfinder->ForceReset();
            ++itr;
        }
    }

    GameCore::Pathfinder::InitializationParameters kParams;
    kParams.iColumns = m_pkParent->GetGridWidth();
    kParams.iRows = m_pkParent->GetGridHeight();
    kParams.bWrapX = m_pkParent->IsWrapX();
    kParams.bWrapY = m_pkParent->IsWrapY();
    kParams.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDest);
    kParams.DestValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDestValid);
    kParams.HeuristicDelegate = nullptr;
    kParams.CostDelegate = fastdelegate::MakeDelegate(this, &Movement::PathCost);
    kParams.ValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathValid);
    kParams.NotifyChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathAdd);
    kParams.NumExtraChildrenDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeExtraChildrenCount);
    kParams.GetExtraChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeGetExtraChildren);
    kParams.InitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathInitialize);
    kParams.UninitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathUninitialize);

    while (m_kPathFinders.size() < m_uiMaxPathFinders) {
        MovementPathFinderPtr pkPathfinder(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Trade_Movement.cpp",
            0x6a, 0x33, 0) MovementPathFinder());
        pkPathfinder->Initialize(kParams);
        pkPathfinder->SetScratchPointer1(nullptr);
        pkPathfinder->SetScratchPointer2(nullptr);
        m_kPathFinders.push_back(std::move(pkPathfinder));
    }
}

// Linux XP2 RVA 0x2c10190
void Movement::Initialize() {
    const auto & kOptions = GameCore::LocalOptions::GetLocalOptions(0xfbb4e6a9);
    const auto uiMaxThreads = static_cast<uint>(kOptions.GetVariant(0xe09781a7));
    if (uiMaxThreads != 0)
        SetMaxPathFinders(uiMaxThreads);
}

// Linux XP2 RVA 0x2c0ff00
void Movement::PathInitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    auto * pCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    pCacheData->m_ePlayerID = static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer;
    pCacheData->m_pkPlayerVisibility = &m_pkParent->GetPlayerVisibility(pCacheData->m_ePlayerID);
    auto & kPlayer = Context::Globals::GetPlayer(pCacheData->GetOwner());
    pCacheData->m_pkPlayer = &kPlayer;
    pCacheData->m_bIsHuman = kPlayer.IsHuman();

    pCacheData->m_bWaterRouteAllowed = Trade::Manager::Get().IsWaterRouteAllowed(
        static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer);
    pCacheData->m_bLandRouteAllowed = Trade::Manager::Get().IsLandRouteAllowed(
        static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer, pkFinder->GetDestX(), pkFinder->GetDestY());
    pCacheData->m_bOwnerIsMajor = kPlayer.IsMajor();
    if (pCacheData->m_bLandRouteAllowed) {
        pCacheData->m_iBaseRange = kPlayer.GetTrade().GetRouteRange();
        pCacheData->m_iLandRangeRefuel = kPlayer.GetTrade().GetLandRangeRefuel();
    } else {
        pCacheData->m_iBaseRange = 3;
        pCacheData->m_iLandRangeRefuel = 3;
    }
    pCacheData->m_iWaterRangeRefuel = kPlayer.GetTrade().GetWaterRangeRefuel();
    pCacheData->m_iDestinationDistrictRangeRefuel = 3;

    if (Context::Globals::GetMap())
        pCacheData->m_eBestRoute = Context::Globals::GetMap()->GetRouteBuilder().GetBestRoutePossibleInGame();
    else
        pCacheData->m_eBestRoute = static_cast<RouteTypes>(-1);
    pCacheData->m_uiModifiers = static_cast<MovementPathFinder *>(pkFinder)->m_uiModifiers;
    pCacheData->m_pkLastRangeSource = nullptr;
    pCacheData->m_pkLastRangeDest = nullptr;
    pCacheData->m_xLastMovementRange = -1;
    pCacheData->m_bLastMovementRefueled = false;

    const auto & kPlayerDiplomacy = kPlayer.GetDiplomacy();
    for (int iPlayer = 0; iPlayer < 64; ++iPlayer) {
        if (iPlayer == static_cast<int>(kPlayer.GetID()))
            pCacheData->m_abIsAtWarWith[iPlayer] = false;
        else
            pCacheData->m_abIsAtWarWith[iPlayer] = kPlayerDiplomacy.IsAtWarWith(static_cast<PlayerTypes>(iPlayer));
    }
}

// Linux XP2 RVA 0x2c0f910
GameCore::FixedPoint Movement::PathCost(GameCore::Pathfinder::WorkingNode * pkParent,
                                        GameCore::Pathfinder::WorkingNode * pkNode, int data,
                                        const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    const auto * pkFromPlot = m_pkParent->GetPlotUnchecked(pkParent->m_iX, pkParent->m_iY);
    const auto * pkToPlot = m_pkParent->GetPlotUnchecked(pkNode->m_iX, pkNode->m_iY);
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    GameCore::FixedPoint xCost(100);
    CalculateMovementPoints(pkParent, pkNode, pointer, pkFinder);
    if (!pkCacheData->m_bLastMovementRefueled && IsHardDomainTransition(pkFromPlot, pkToPlot)) {
        const GameCore::FixedPoint xTransitionCost(10000);
        xCost += xTransitionCost;
    }

    int iAdditionalCost = 0;
    if (!((pkToPlot->HasCityAttributes() &&
           pkToPlot->GetCityAttributes().AreAllDomainsValid(static_cast<GameCore::DomainMask>(5))) ||
          (pkToPlot->IsMountain() && Map::Route::Manager::Get().GetPortalAtPlot(pkToPlot)) ||
          pkToPlot->IsCity())) {
        if (pkToPlot->IsRoute()) {
            if (pkCacheData->GetBestRoute() != static_cast<RouteTypes>(-1) &&
                pkCacheData->GetBestRoute() == pkToPlot->GetRouteType()) {
                iAdditionalCost = 10;
            } else {
                iAdditionalCost = 50;
            }
        } else if (pkToPlot->IsWater()) {
            iAdditionalCost = 50;
        } else {
            const int iPlotMovementCost = pkToPlot->GetMovementCost();
            if (iPlotMovementCost <= 0)
                return xCost;
            if (iPlotMovementCost == 0x7fffffff)
                return GameCore::FixedPoint(0x7fffffff);
            iAdditionalCost = iPlotMovementCost * 100;
        }
    }
    const GameCore::FixedPoint xAdditionalCost(iAdditionalCost);
    xCost += xAdditionalCost;
    return xCost;
}

// Linux XP2 RVA 0x2c0fb10
int Movement::PathValid(GameCore::Pathfinder::WorkingNode * pkParent,
                        GameCore::Pathfinder::WorkingNode * pkCheckNode, int data,
                        const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    const GameCore::PlotCoord kToLocation(pkCheckNode->m_iX, pkCheckNode->m_iY);
    const auto * pkToPlot = m_pkParent->GetPlotUnchecked(kToLocation);
    auto & kToNodeCacheData = pkCheckNode->m_kCostCacheData;
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    kToNodeCacheData.bPlotVisibleToTeam = true;
    kToNodeCacheData.bIsMountain = pkToPlot->IsMountain();
    kToNodeCacheData.bIsCanyon = pkToPlot->IsImpassable() && !kToNodeCacheData.bIsMountain;
    kToNodeCacheData.bIsWater = pkToPlot->IsWater();
    kToNodeCacheData.bIsRevealedToTeam = pkCacheData->GetPlayerVisibility().IsRevealed(pkToPlot->GetIndex());
    kToNodeCacheData.bContainsVisibleOtherFriendlyTeamCity = false;
    kToNodeCacheData.bContainsVisibleEnemyCity = false;
    kToNodeCacheData.bBlockEntry = false;

    const auto & kToPlotCityAttributes = pkToPlot->GetCityAttributes();
    if (kToPlotCityAttributes.IsCity()) {
        const auto kCityID = kToPlotCityAttributes.GetWorkingCity();
        const auto eCityOwner = kCityID.GetOwner();
        if (eCityOwner != PlayerTypes::NO_PLAYER && eCityOwner != pkCacheData->GetOwner()) {
            if (pkCacheData->m_abIsAtWarWith[static_cast<int>(eCityOwner)])
                kToNodeCacheData.bContainsVisibleEnemyCity = true;
            else
                kToNodeCacheData.bContainsVisibleOtherFriendlyTeamCity = true;
        }
    }
    kToNodeCacheData.bContainsVisibleEnemy = false;
    kToNodeCacheData.bContainsVisibleEnemyDefender = false;

    const auto & kFeature = pkToPlot->GetFeature();
    const auto eFeatureType = kFeature.GetType();
    if (eFeatureType != FeatureTypes::NO_FEATURE) {
        const auto *const pFeatureDef = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeatureType));
        if (pFeatureDef && pFeatureDef->GetDangerValue() > 0 &&
            pkFinder->GetDestX() != kToLocation.x && pkFinder->GetDestY() != kToLocation.y)
            kToNodeCacheData.bBlockEntry = true;
    }

    if (!pkParent)
        return 1;
    if (kToNodeCacheData.bIsCanyon || kToNodeCacheData.bContainsVisibleEnemyCity || kToNodeCacheData.bBlockEntry)
        return 0;
    if (kToNodeCacheData.bIsMountain && !Map::Route::Manager::Get().GetPortalAtPlot(pkToPlot))
        return 0;
    if (!kToNodeCacheData.bIsRevealedToTeam && pkCacheData->GetOwnerIsMajor())
        return 0;
    if (!pkCacheData->IsWaterRouteAllowed() && IsOnlyWaterPlot(pkToPlot))
        return 0;

    const GameCore::PlotCoord kFromLocation(pkParent->m_iX, pkParent->m_iY);
    if (kFromLocation.IsValid()) {
        const auto *const pkFromPlot = m_pkParent->GetPlotUnchecked(kFromLocation);
        if (pkFromPlot && IsHardDomainTransition(pkFromPlot, pkToPlot)) {
            const auto eFromPlotDistrict = pkFromPlot->GetCityAttributes().GetDistrictType();
            const auto eToPlotDistrict = pkToPlot->GetCityAttributes().GetDistrictType();
            if ((static_cast<int>(eFromPlotDistrict) & static_cast<int>(eToPlotDistrict)) == -1)
                return 0;
            const auto *const pkFromPlotDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eFromPlotDistrict));
            const auto *const pkToPlotDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eToPlotDistrict));
            const bool bValidEmbarkTransition =
                (pkFromPlotDistrictInfo && pkFromPlotDistrictInfo->IsTradeEmbark()) ||
                (pkToPlotDistrictInfo && pkToPlotDistrictInfo->IsTradeEmbark());
            if (!bValidEmbarkTransition)
                return 0;
        }
    }

    CalculateMovementPoints(pkParent, pkCheckNode, pointer, pkFinder);
    return !(pkCacheData->m_xLastMovementRange < GameCore::FixedPoint(0));
}

// Linux XP2 RVA 0x2c10740
void Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * pkParent,
                                       GameCore::Pathfinder::WorkingNode * pkNode, const void * pointer,
                                       GameCore::Pathfinder::Instance * pkFinder) {
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    if (pkCacheData->m_pkLastRangeSource == pkParent && pkCacheData->m_pkLastRangeDest == pkNode)
        return;

    GameCore::FixedPoint xMoveRangeAtParent = pkParent
        ? pkParent->m_xData1
        : GameCore::FixedPoint(pkCacheData->m_iBaseRange);
    bool bLastMovementRefueled = false;

    if (pkParent && xMoveRangeAtParent >= GameCore::FixedPoint(0) && pkNode) {
        const GameCore::PlotCoord kFromLocation(pkParent->m_iX, pkParent->m_iY);
        const GameCore::PlotCoord kToLocation(pkNode->m_iX, pkNode->m_iY);
        if (kFromLocation.IsValid() && kToLocation.IsValid()) {
            const auto *const pkFromPlot = m_pkParent->GetPlot(kFromLocation);
            const auto *const pkToPlot = m_pkParent->GetPlot(kToLocation);
            if (IsHardDomainTransition(pkFromPlot, pkToPlot)) {
                if (xMoveRangeAtParent > GameCore::FixedPoint(1))
                    xMoveRangeAtParent = 1;
            }
            if (!pkCacheData->IsLandRouteAllowed() && IsOnlyLandPlot(pkToPlot)) {
                if (xMoveRangeAtParent > GameCore::FixedPoint(1))
                    xMoveRangeAtParent = 1;
            }

            const auto *const pkFromDistrict = City::CManager::GetDistrict(
                pkFromPlot->GetCityAttributes().GetDistrict());
            const auto *const pkDistrictRef = pkFromDistrict
                ? pkFromDistrict->GetDefinition() : nullptr;
            if (pkDistrictRef && pkDistrictRef->IsTradeEmbark()) {
                const auto *const pkCity = pkFromDistrict->GetCity();
                if (pkCity) {
                    const bool bTradingPost = pkCity->GetTrade().HasActiveTradingPost(pkCacheData->m_ePlayerID);
                    const bool bStartCity = pkCity->GetX() == pkFinder->GetStartX() &&
                                            pkCity->GetY() == pkFinder->GetStartY();
                    const bool bEndCity = pkCity->GetX() == pkFinder->GetDestX() &&
                                          pkCity->GetY() == pkFinder->GetDestY();
                    if (bTradingPost || bStartCity) {
                        if (IsOnlyLandPlot(pkToPlot)) {
                            const int iRefuelAmount = pkCacheData->m_iLandRangeRefuel;
                            if (iRefuelAmount > 0) {
                                xMoveRangeAtParent = iRefuelAmount;
                                bLastMovementRefueled = true;
                            }
                        } else if (IsOnlyWaterPlot(pkToPlot)) {
                            const int iRefuelAmount = pkCacheData->m_iWaterRangeRefuel;
                            if (iRefuelAmount > 0) {
                                xMoveRangeAtParent = iRefuelAmount;
                                bLastMovementRefueled = true;
                            }
                        } else {
                            const int iRefuelAmount =
                                pkCacheData->m_iLandRangeRefuel >= pkCacheData->m_iWaterRangeRefuel
                                    ? pkCacheData->m_iLandRangeRefuel
                                    : pkCacheData->m_iWaterRangeRefuel;
                            if (iRefuelAmount > 0) {
                                xMoveRangeAtParent = iRefuelAmount;
                                bLastMovementRefueled = true;
                            }
                        }
                    } else if (bEndCity) {
                        const int iRefuelAmount = pkCacheData->m_iDestinationDistrictRangeRefuel;
                        if (iRefuelAmount > 0) {
                            xMoveRangeAtParent = iRefuelAmount;
                            bLastMovementRefueled = true;
                        }
                    }
                }
            }
        }
    }

    GameCore::FixedPoint xMoveRangeAtNode = pkNode
        ? xMoveRangeAtParent - GameCore::FixedPoint(1)
        : GameCore::FixedPoint(-1);
    pkCacheData->m_pkLastRangeSource = pkParent;
    pkCacheData->m_pkLastRangeDest = pkNode;
    pkCacheData->m_xLastMovementRange = xMoveRangeAtNode;
    pkCacheData->m_bLastMovementRefueled = bLastMovementRefueled;
}

// Linux XP2 RVA 0x2c10500
GameCore::City::Instance * Movement::GetNearestPlayerCity(GameCore::PlayerTypes ePlayer,
                                                          GameCore::PlotCoord kLocation, int iMaxDistance) {
    auto * pkPlayer = Player::Manager::Edit().EditValidPlayer(ePlayer);
    if (!pkPlayer)
        return nullptr;
    const auto & kMap = GameCore::Map::Get();
    auto & playerCities = pkPlayer->EditCities();
    auto city = playerCities.Begin();
    GameCore::City::Instance * pkNearestCity = nullptr;
    if (city != playerCities.End()) {
        int iBestDistance = iMaxDistance + 1;
        do {
            const int iDistance = kMap.GetPlotDistance(city->GetLocation(), kLocation);
            if (iDistance < iBestDistance) {
                const auto kCityID = city->GetComponentID();
                pkNearestCity = GameCore::City::CManager::EditCity(kCityID);
                iBestDistance = iDistance;
            }
            ++city;
        } while (city != playerCities.End());
    }
    return pkNearestCity;
}

// Linux XP2 RVA 0x2c10290
void Movement::MoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kLocation) {
    auto * pMap = Context::Globals::GetMap();
    if (!pMap)
        return;
    const auto * pLocation = pMap->GetPlot(kLocation);
    if (!pLocation)
        return;
    const GameCore::PlotCoord kOrigin(pkFormation->GetLocation());
    if (!pkFormation->CanMove())
        return;

    GameCore::Unit::Placement::Set(pkFormation, kLocation, 2, 0);
    pkFormation->FinishMoves();
    if (Context::Globals::GetParameters()->TRADE_ROUTE_PLACES_ROADS()) {
        auto & pkRouteBuilder = pMap->GetRouteBuilder();
        const auto eRouteType = pkRouteBuilder.GetBestRouteToBuild(
            pLocation, pkFormation->GetOwner(), static_cast<UnitTypes>(-1));
        if (eRouteType != static_cast<RouteTypes>(-1) &&
            pMap->GetRouteBuilder().CanHaveRoute(pLocation, eRouteType)) {
            if (pLocation->GetRouteType() != eRouteType || pLocation->IsRoutePillaged()) {
                auto * pkEditMap = Context::Globals::EditMap();
                auto & pkBuilder = pkEditMap->GetRouteBuilder();
                auto * pkEditMapForPlot = Context::Globals::EditMap();
                auto * pkEditPlot = pkEditMapForPlot->EditPlot(pLocation->GetIndex());
                pkBuilder.SetRouteType(pkEditPlot, eRouteType, pkFormation->GetOwner());
            }
        }
        if (pLocation->IsRoute()) {
            auto & pkBuilder = GameCore::Map::EditInstance().GetRouteBuilder();
            auto nConnectivityMask = pkBuilder.CalculateRouteConnectivity(pLocation, 0x3f);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x7b65ff2e, 0xa5eea1c0), pLocation->GetLocation(),
                nConnectivityMask.GetHighBits(), nConnectivityMask.GetLowBits());
        }
    }

    if (Context::Globals::GetPlayer(pkFormation->GetOwner()).GetTrade().IsGainTilesEnRoute() &&
        pLocation->GetOwner() == PlayerTypes::NO_PLAYER) {
        const int iMaxDistance = Context::Globals::GetPlayer(pkFormation->GetOwner()).GetTrade().GetGainTilesEnRouteRadius();
        auto * pkNearestCity = GetNearestPlayerCity(pkFormation->GetOwner(), kLocation, iMaxDistance);
        if (pkNearestCity)
            pkNearestCity->EditCulture().AnnexPlot(kLocation);
    }
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c100d0
void GameCore::Trade::Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

namespace GameCore::Trade {

// Linux XP2 RVA 0x26677e0
Movement & Movement::GetInstance() {
    return ms_kInstance;
}

// Linux XP2 RVA 0x2bfd3a0
Movement & Movement::Edit() {
    return ms_kInstance;
}

// Linux XP2 RVA 0x2c101d0
void Movement::SetMaxPathFinders(uint uiMaxPathFinders) {
    m_uiMaxPathFinders = std::max(1u, uiMaxPathFinders);
}

// Linux XP2 RVA 0x2c101e0
void Movement::Uninitialize() {
    m_kPathFinders.clear();
}

// Linux XP2 RVA 0x2c10240
MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto finder = m_kPathFinders.begin(); finder != m_kPathFinders.end(); ++finder) {
            auto* pathFinder = finder->get();
            if (pathFinder->TryLock()) return pathFinder;
        }
    }
}

// Linux XP2 RVA 0x2c10620
bool Movement::TestPath(PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    auto* finder = ms_kInstance.AcquirePathFinder();
    if (!finder) return false;
    const bool result = TestPath(finder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
    finder->ReleaseLock();
    return result;
}

// Linux XP2 RVA 0x2c10690
bool Movement::TestPath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    return pkPathFinder && ms_kInstance.GeneratePath(pkPathFinder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
}

// Linux XP2 RVA 0x2c106c0
bool Movement::GeneratePath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    pkPathFinder->m_ePlayer = ePlayer;
    bool result = false;
    if (pkPathFinder) result = pkPathFinder->GeneratePath(kFromLocation.x, kFromLocation.y,
                                                          kToLocation.x, kToLocation.y, uiModifiers, false);
    if (pkPath) Pathfinder::Instance::CopyPath(pkPathFinder->GetLastNode(), *pkPath);
    return result;
}

// Linux XP2 RVA 0x2c0f8c0
int Movement::PathDest(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2c0f900
int Movement::PathDestValid(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
    return 1;
}

// Linux XP2 RVA 0x2c10730
int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, FixedPoint cost) {
    return 100 * m_pkParent->GetPlotDistance(iFromX, iFromY, iToX, iToY);
}

// Linux XP2 RVA 0x2c10b00
bool Movement::IsOnlyWaterPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (!pkPlot->HasCityAttributes()) return pkPlot->IsWater();
    return !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
}

// Linux XP2 RVA 0x2c10b60
bool Movement::IsOnlyLandPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (!pkPlot->HasCityAttributes()) return !pkPlot->IsWater();
    return pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
}

// Linux XP2 RVA 0x2c10aa0
bool Movement::IsHardDomainTransition(const Map::Plot::Instance * pkFromPlot, const Map::Plot::Instance * pkToPlot) {
    if (!pkFromPlot || !pkToPlot) return false;
    if (IsOnlyLandPlot(pkFromPlot) && IsOnlyWaterPlot(pkToPlot)) return true;
    if (IsOnlyWaterPlot(pkFromPlot) && IsOnlyLandPlot(pkToPlot)) return true;
    return false;
}

// Linux XP2 RVA 0x2c100e0
int Movement::PathNodeExtraChildrenCount(Pathfinder::WorkingNode * pkNode, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    return portal ? portal->GetExitCount() : 0;
}

// Linux XP2 RVA 0x2c10110
int Movement::PathNodeGetExtraChildren(Pathfinder::WorkingNode * pkNode, int iIndex, int & x, int & y, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    if (!portal || static_cast<int>(portal->GetExitCount()) <= iIndex) return 0;
    const auto location = portal->GetExitPlotLocation(iIndex);
    x = location.x;
    y = location.y;
    return 1;
}

// Linux XP2 RVA 0x2c0fe60
int Movement::PathAdd(Pathfinder::WorkingNode * pkParent, Pathfinder::WorkingNode * pkNode, int data, const void * pointer, Pathfinder::Instance * pkFinder) {
    if (data == 5) return 1;
    auto* cache = static_cast<TradePathCacheData*>(pkFinder->GetScratchBuffer());
    if (pkParent && pkFinder && pkParent->m_iX == pkFinder->GetStartX() && pkParent->m_iY == pkFinder->GetStartY())
        pkParent->m_xData1 = cache->m_iBaseRange;
    CalculateMovementPoints(pkParent, pkNode, pointer, pkFinder);
    pkNode->m_xData1 = cache->m_xLastMovementRange;
    return 1;
}

} // namespace GameCore::Trade
