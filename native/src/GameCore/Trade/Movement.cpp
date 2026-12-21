#include "GameCore/AI/ValueManager.hpp"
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
