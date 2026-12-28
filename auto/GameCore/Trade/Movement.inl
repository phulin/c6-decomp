#pragma once
#include "GameCore/Trade/Movement.hpp"
namespace GameCore::Trade {
inline Movement & Movement::GetInstance() {
    return ms_kInstance;
}
}
namespace GameCore::Trade {
inline Movement & Movement::Edit() {
    return ms_kInstance;
}
}
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
namespace GameCore::Trade {
inline Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1) {}
}
inline void GameCore::Trade::Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}
namespace GameCore::Trade {
inline void Movement::SetMaxPathFinders(uint uiMaxPathFinders) {
    m_uiMaxPathFinders = std::max(1u, uiMaxPathFinders);
}
}
namespace GameCore::Trade {
inline bool Movement::GeneratePath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    pkPathFinder->m_ePlayer = ePlayer;
    bool result = false;
    if (pkPathFinder) result = pkPathFinder->GeneratePath(kFromLocation.x, kFromLocation.y,
                                                          kToLocation.x, kToLocation.y, uiModifiers, false);
    if (pkPath) Pathfinder::Instance::CopyPath(pkPathFinder->GetLastNode(), *pkPath);
    return result;
}
}
namespace GameCore::Trade {
inline int Movement::PathDestValid(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
    return 1;
}
}
namespace GameCore::Trade {
inline int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, FixedPoint cost) {
    return 100 * m_pkParent->GetPlotDistance(iFromX, iFromY, iToX, iToY);
}
}
namespace GameCore::Trade {
inline Movement::~Movement() = default;
}
