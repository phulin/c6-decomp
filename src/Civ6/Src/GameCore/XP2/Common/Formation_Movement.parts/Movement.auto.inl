#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Formation_MovementPathFinder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/UnitPathCacheData.hpp"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.parts/Queue.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Reconstruction/inc/GameCore/LocalOptions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
namespace GameCore::Formation {
inline void Movement::ApplyMovementRules(GameCore::Formation::MovementCost::Values & values) {
    auto & rules = Rules::Movement::Get();
    rules.ToPlotCity(values);
    rules.ToPlotTerrain(values);
    rules.ToPlotFeature(values);
    rules.ToPlotImprovement(values);
    rules.AlongRoute(values);
    rules.CrossingRiver(values);
    rules.CrossingPortal(values);
    rules.Embarking(values);
    rules.Disembarking(values);
}
}
namespace GameCore::Formation {
inline void Movement::Uninitialize() {
    m_kPathFinders.clear();
}
}
namespace GameCore::Formation {
inline Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1), m_kPathFinders() {}
}
namespace GameCore::Formation {
inline MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end(); ++itr) {
            auto * pkFinder = itr->get();
            if (pkFinder->TryLock()) return pkFinder;
        }
    }
}
}
namespace GameCore::Formation {
inline int Movement::PathHeuristic(int fromX, int fromY, int toX, int toY, GameCore::FixedPoint cost) {
    GameCore::FixedPoint zero(0);
    int factor = 1000;
    if (cost < zero) {
        factor = 1000;
    } else {
        const int integerCost = cost.AsInt();
        if (integerCost < 1001) factor = integerCost;
    }
    return m_pkParent->GetPlotDistance(fromX, fromY, toX, toY) * factor;
}
}
namespace GameCore::Formation {
inline int Movement::BreadthFirstPathHeuristic(int, int, int, int, GameCore::FixedPoint) { return 0; }
}
namespace GameCore::Formation {
inline void Movement::SetMaxPathFinders(uint maxPathFinders) {
    m_uiMaxPathFinders = maxPathFinders > 1 ? maxPathFinders : 1;
}
}
namespace GameCore::Formation {
inline void Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}
}
inline uint GameCore::Formation::Movement::GetMaxPathFinders() const { return m_uiMaxPathFinders; }
inline bool GameCore::Formation::Movement::ConsumesAllMoves(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }
inline bool GameCore::Formation::Movement::CostsOnlyOne(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }
namespace GameCore::Formation {
inline Movement::~Movement() = default;
}
namespace GameCore::Formation {
inline int Movement::TestMoveTo(Formation::Instance * formation, const Map::Plot::Instance * plot,
                         uint modifiers) {
    if (!plot) return 0;
    return TestMoveTo(formation, plot->GetLocation(), modifiers);
}
}
namespace GameCore::Formation {
inline int Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray & outputPathList,
                         const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    return TestMoveTo(&outputPathList, formation, location, modifiers);
}
}
namespace GameCore::Formation {
inline GameCore::FixedPoint Movement::MovementCost(
    GameCore::Formation::MovementCost::Values & values,
    const Map::Plot::Instance * finalDestination, uint modifiers) {
    if (!(modifiers & 0x800) &&
        (static_cast<int>(values.eInZOC) == 2 ||
         (static_cast<int>(values.eInZOC) == 0 &&
          IsSlowedByZOC(values.pFormation, values.pkFromPlot,
                        values.pkToPlot, finalDestination)))) {
        const auto & movesRemaining = values.xMovesRemaining;
        GameCore::FixedPoint zero(0);
        if (movesRemaining > zero) {
            values.UpdateHardMinimumCost(values.xMovesRemaining);
        } else {
            values.UpdateHardMinimumCost(values.xMaxMoves);
        }
    } else {
        values.UpdateHardMinimumCost(values.xExitMoves);
    }
    ApplyMovementRules(values);
    return values.GetFinalCost();
}
}
