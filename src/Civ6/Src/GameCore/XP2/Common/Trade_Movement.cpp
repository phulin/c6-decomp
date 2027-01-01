#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_LocalOptions.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include <algorithm>

#include <utility>

namespace GameCore::Map::Player::Visibility {

 class Instance;

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Pathfinder {

 class WorkingNode;

} // namespace GameCore::Pathfinder

namespace GameCore::Player {

 class Instance;

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Trade {

struct TradePathCacheData {
    GameCore::PlayerTypes m_ePlayerID;
    const GameCore::Player::Instance * m_pkPlayer;
    uint m_uiModifiers;
    const GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;
    bool m_bIsHuman;
    bool m_bWaterRouteAllowed;
    bool m_bLandRouteAllowed;
    bool m_bOwnerIsMajor;
    int m_iBaseRange;
    int m_iLandRangeRefuel;
    int m_iWaterRangeRefuel;
    int m_iDestinationDistrictRangeRefuel;
    GameCore::RouteTypes m_eBestRoute;
    GameCore::Pathfinder::WorkingNode * m_pkLastRangeSource;
    GameCore::Pathfinder::WorkingNode * m_pkLastRangeDest;
    GameCore::FixedPoint m_xLastMovementRange;
    bool m_bLastMovementRefueled;
    bool m_abIsAtWarWith[64];
    // XP2 declaration 0x2c10d40
    GameCore::PlayerTypes GetOwner() const;
    const GameCore::Player::Instance & GetOwnerInstance() const;
    // XP2 declaration 0x2c10d50
    bool GetOwnerIsMajor() const;
    GameCore::PlayerTypes GetPlayer() const;
    const GameCore::Player::Instance & GetPlayerInstance() const;
    bool IsHuman() const;
    // XP2 declaration 0x2c10d60
    bool IsWaterRouteAllowed() const;
    // XP2 declaration 0x2c10da0
    bool IsLandRouteAllowed() const;
    // XP2 declaration 0x2c10d30
    const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility() const;
    // XP2 declaration 0x2c10d20
    GameCore::RouteTypes GetBestRoute() const;
};

} // namespace GameCore::Trade

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

inline GameCore::PlayerTypes GameCore::Trade::TradePathCacheData::GetOwner() const { return m_ePlayerID; }

inline bool GameCore::Trade::TradePathCacheData::GetOwnerIsMajor() const { return m_bOwnerIsMajor; }

inline bool GameCore::Trade::TradePathCacheData::IsWaterRouteAllowed() const { return m_bWaterRouteAllowed; }

inline bool GameCore::Trade::TradePathCacheData::IsLandRouteAllowed() const { return m_bLandRouteAllowed; }

inline GameCore::RouteTypes GameCore::Trade::TradePathCacheData::GetBestRoute() const { return m_eBestRoute; }

namespace GameCore::Trade {

inline const Map::Player::Visibility::Instance & TradePathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}

} // namespace GameCore::Trade

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

namespace GameCore::Trade {

Movement Movement::ms_kInstance;

// Linux XP2 RVA 0x2c0f450
void Movement::Initialize(GameCore::Map::Instance * pkParent) {
    m_pkParent = pkParent;
    if (m_kPathFinders.size() > m_uiMaxPathFinders)
        m_kPathFinders.resize(m_uiMaxPathFinders);

    if (m_kPathFinders.size() > 0) {
        for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end();) {
            if ((*itr)->GetWidth() != m_pkParent->GetGridWidth() ||
                (*itr)->GetHeight() != m_pkParent->GetGridHeight()) {
                itr = m_kPathFinders.erase(itr);
            } else {
                (*itr)->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
                (*itr)->ForceReset();
                ++itr;
            }
        }
    }

    if (m_kPathFinders.size() < m_uiMaxPathFinders) {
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
        kParams.InitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathInitialize);
        kParams.UninitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathUninitialize);
        kParams.NumExtraChildrenDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeExtraChildrenCount);
        kParams.GetExtraChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeGetExtraChildren);

        while (m_kPathFinders.size() < m_uiMaxPathFinders) {
            MovementPathFinderPtr pkPathfinder(new (Platform::GetMemBlockType(),
                C6_GAME_FILE(R"(XP2\Common\Trade_Movement.cpp)", "XP2/Common/Trade_Movement.cpp"),
                0x6a, 0x33, 0) MovementPathFinder());
            pkPathfinder->Initialize(kParams);
            pkPathfinder->SetScratchPointer1(nullptr);
            pkPathfinder->SetScratchPointer2(nullptr);
            m_kPathFinders.push_back(std::move(pkPathfinder));
        }
    }
}

// Linux XP2 RVA 0x2c10190
void Movement::Initialize() {
    const auto & kOptions = GameCore::LocalOptions::GetLocalOptions(0xfbb4e6a9);
    const auto uiMaxThreads = static_cast<uint>(kOptions.GetVariant(0xe09781a7));
    if (uiMaxThreads != 0)
        SetMaxPathFinders(uiMaxThreads);
}

// Linux XP2 RVA 0x2c101e0
void Movement::Uninitialize() {
    m_kPathFinders.clear();
}

// Linux XP2 RVA 0x2c101d0
void Movement::SetMaxPathFinders(uint uiMaxPathFinders) {
    m_uiMaxPathFinders = uiMaxPathFinders > 1 ? uiMaxPathFinders : 1;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c10230
uint GameCore::Trade::Movement::GetMaxPathFinders() const {
    return m_uiMaxPathFinders;
}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c10240
MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto finder = m_kPathFinders.begin(); finder != m_kPathFinders.end(); ++finder) {
            auto* pathFinder = finder->get();
            if (pathFinder->TryLock()) return pathFinder;
        }
    }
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
        const auto eRouteType = pMap->GetRouteBuilder().GetBestRouteToBuild(
            pLocation, pkFormation->GetOwner(), static_cast<UnitTypes>(-1));
        if (eRouteType != static_cast<RouteTypes>(-1) &&
            pMap->GetRouteBuilder().CanHaveRoute(pLocation, eRouteType)) {
            if (pLocation->GetRouteType() != eRouteType || pLocation->IsRoutePillaged()) {
                Context::Globals::EditMap()->GetRouteBuilder().SetRouteType(
                    Context::Globals::EditMap()->EditPlot(pLocation->GetIndex()), eRouteType, pkFormation->GetOwner());
            }
        }
        if (pLocation->IsRoute()) {
            auto nConnectivityMask = GameCore::Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pLocation, 0x3f);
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

// Linux XP2 RVA 0x2c10620
bool Movement::TestPath(PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    auto* finder = ms_kInstance.AcquirePathFinder();
    if (finder) {
        const bool result = TestPath(finder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
        finder->ReleaseLock();
        return result;
    }
    return false;
}

// Linux XP2 RVA 0x2c10690
bool Movement::TestPath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    if (pkPathFinder) return ms_kInstance.GeneratePath(pkPathFinder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
    return false;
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
#ifdef _MSC_VER
    return iToX == pkFinder->GetDestX() && iToY == pkFinder->GetDestY();
#else
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) return 1;
    }
    return 0;
#endif
}

// Linux XP2 RVA 0x2c0f900
int Movement::PathDestValid(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
    return 1;
}

// Linux XP2 RVA 0x2c10730
int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, FixedPoint cost) {
    return 100 * m_pkParent->GetPlotDistance(iFromX, iFromY, iToX, iToY);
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

    if (pkToPlot->HasCityAttributes() &&
        pkToPlot->GetCityAttributes().AreAllDomainsValid(static_cast<GameCore::DomainMask>(5))) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsMountain() && Map::Route::Manager::Get().GetPortalAtPlot(pkToPlot)) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsCity()) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsRoute()) {
        if (pkCacheData->GetBestRoute() != static_cast<RouteTypes>(-1) &&
            pkCacheData->GetBestRoute() == pkToPlot->GetRouteType()) {
            xCost += GameCore::FixedPoint(10);
        } else {
            xCost += GameCore::FixedPoint(50);
        }
    } else if (pkToPlot->IsWater()) {
        xCost += GameCore::FixedPoint(50);
    } else {
        const int iPlotMovementCost = pkToPlot->GetMovementCost();
        if (iPlotMovementCost > 0) {
            if (iPlotMovementCost == 0x7fffffff)
                return GameCore::FixedPoint(0x7fffffff);
            xCost += GameCore::FixedPoint(iPlotMovementCost * 100);
        }
    }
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
        const auto eCityOwner = kToPlotCityAttributes.GetWorkingCity().GetOwner();
        if (eCityOwner != PlayerTypes::NO_PLAYER && pkCacheData->GetOwner() != eCityOwner) {
            if (!pkCacheData->m_abIsAtWarWith[static_cast<int>(eCityOwner)])
                kToNodeCacheData.bContainsVisibleOtherFriendlyTeamCity = true;
            else
                kToNodeCacheData.bContainsVisibleEnemyCity = true;
        }
    }
    kToNodeCacheData.bContainsVisibleEnemy = false;
    kToNodeCacheData.bContainsVisibleEnemyDefender = false;

    const auto eFeatureType = pkToPlot->GetFeature().GetType();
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
            const auto eToPlotDistrict = kToPlotCityAttributes.GetDistrictType();
            if (eFromPlotDistrict == DistrictTypes::NO_DISTRICT && eToPlotDistrict == DistrictTypes::NO_DISTRICT)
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
    if (pkCacheData->m_xLastMovementRange < GameCore::FixedPoint(0)) return false;
    return true;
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
    pCacheData->m_iBaseRange = pCacheData->m_bLandRouteAllowed ? kPlayer.GetTrade().GetRouteRange() : 3;
    pCacheData->m_iLandRangeRefuel = pCacheData->m_bLandRouteAllowed ? kPlayer.GetTrade().GetLandRangeRefuel() : 3;
    pCacheData->m_iWaterRangeRefuel = kPlayer.GetTrade().GetWaterRangeRefuel();
    pCacheData->m_iDestinationDistrictRangeRefuel = 3;
    pCacheData->m_eBestRoute = Context::Globals::GetMap() ? Context::Globals::GetMap()->GetRouteBuilder().GetBestRoutePossibleInGame() : static_cast<RouteTypes>(-1);
    pCacheData->m_uiModifiers = static_cast<MovementPathFinder *>(pkFinder)->m_uiModifiers;
    pCacheData->m_pkLastRangeSource = nullptr;
    pCacheData->m_pkLastRangeDest = nullptr;
    pCacheData->m_xLastMovementRange = -1;
    pCacheData->m_bLastMovementRefueled = false;

    const auto & kPlayerDiplomacy = kPlayer.GetDiplomacy();
    for (int iPlayer = 0; iPlayer < 64; ++iPlayer) {
        if (iPlayer != static_cast<int>(kPlayer.GetID()))
            pCacheData->m_abIsAtWarWith[iPlayer] = kPlayerDiplomacy.IsAtWarWith(static_cast<PlayerTypes>(iPlayer));
        else
            pCacheData->m_abIsAtWarWith[iPlayer] = false;
    }
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c100d0
void GameCore::Trade::Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c10740
void Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * pkParent,
                                       GameCore::Pathfinder::WorkingNode * pkNode, const void * pointer,
                                       GameCore::Pathfinder::Instance * pkFinder) {
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    if (pkCacheData->m_pkLastRangeSource == pkParent && pkCacheData->m_pkLastRangeDest == pkNode)
        return;

    bool bLastMovementRefueled = false;
    GameCore::FixedPoint xMoveRangeAtParent = pkParent
        ? pkParent->m_xData1
        : GameCore::FixedPoint(pkCacheData->m_iBaseRange);
    if (xMoveRangeAtParent >= GameCore::FixedPoint(0) && pkParent && pkNode) {
        const GameCore::PlotCoord kFromLocation(pkParent->m_iX, pkParent->m_iY);
        const GameCore::PlotCoord kToLocation(pkNode->m_iX, pkNode->m_iY);
        if (kFromLocation.IsValid() && kToLocation.IsValid()) {
            const auto *const pkFromPlot = m_pkParent->GetPlot(kFromLocation);
            const auto *const pkToPlot = m_pkParent->GetPlot(kToLocation);
            if (IsHardDomainTransition(pkFromPlot, pkToPlot) && xMoveRangeAtParent > GameCore::FixedPoint(1)) {
                xMoveRangeAtParent = 1;
            } else if (!pkCacheData->IsLandRouteAllowed() && IsOnlyLandPlot(pkToPlot) &&
                       xMoveRangeAtParent > GameCore::FixedPoint(1)) {
                xMoveRangeAtParent = 1;
            }

            int iRefuelAmount = 0;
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
                            iRefuelAmount = pkCacheData->m_iLandRangeRefuel;
                        } else if (IsOnlyWaterPlot(pkToPlot)) {
                            iRefuelAmount = pkCacheData->m_iWaterRangeRefuel;
                        } else {
                            iRefuelAmount = pkCacheData->m_iLandRangeRefuel > pkCacheData->m_iWaterRangeRefuel
                                ? pkCacheData->m_iLandRangeRefuel
                                : pkCacheData->m_iWaterRangeRefuel;
                        }
                    } else if (bEndCity) {
                        iRefuelAmount = pkCacheData->m_iDestinationDistrictRangeRefuel;
                    }
                }
            }
            if (iRefuelAmount > 0) {
                xMoveRangeAtParent = iRefuelAmount;
                bLastMovementRefueled = true;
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

// Linux XP2 RVA 0x2c100e0
int Movement::PathNodeExtraChildrenCount(Pathfinder::WorkingNode * pkNode, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    return portal ? portal->GetExitCount() : 0;
}

// Linux XP2 RVA 0x2c10110
int Movement::PathNodeGetExtraChildren(Pathfinder::WorkingNode * pkNode, int iIndex, int & x, int & y, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    if (!portal || iIndex >= static_cast<int>(portal->GetExitCount())) return 0;
    const auto location = portal->GetExitPlotLocation(iIndex);
    x = location.x;
    y = location.y;
    return 1;
}

// Linux XP2 RVA 0x2c10500
GameCore::City::Instance * Movement::GetNearestPlayerCity(GameCore::PlayerTypes ePlayer,
                                                          GameCore::PlotCoord kLocation, int iMaxDistance) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    if (!player) return nullptr;
    const auto & kMap = GameCore::Map::Get();
    auto & playerCities = player->EditCities();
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

// Linux XP2 RVA 0x2c10b60
bool Movement::IsOnlyLandPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (pkPlot->HasCityAttributes()) return pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
    return !pkPlot->IsWater();
}

// Linux XP2 RVA 0x2c10b00
bool Movement::IsOnlyWaterPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (pkPlot->HasCityAttributes()) return !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
    return pkPlot->IsWater();
}

// Linux XP2 RVA 0x2c10aa0
bool Movement::IsHardDomainTransition(const Map::Plot::Instance * pkFromPlot, const Map::Plot::Instance * pkToPlot) {
    if (!pkFromPlot || !pkToPlot) return false;
    if (IsOnlyLandPlot(pkFromPlot) && IsOnlyWaterPlot(pkToPlot)) return true;
    if (IsOnlyWaterPlot(pkFromPlot) && IsOnlyLandPlot(pkToPlot)) return true;
    return false;
}

Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1) {}

Movement::~Movement() = default;

} // namespace GameCore::Trade
