#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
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
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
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
