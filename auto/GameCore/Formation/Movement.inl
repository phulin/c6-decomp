#pragma once
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "Platform/Memory.hpp"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/Formation/MovementPathFinder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/ScratchPointers.inl"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Formation/UnitPathCacheData.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Religion.inl"
#include "GameCore/Utilities/Queue.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/LocalOptions/Functions.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "fastdelegate/FastDelegate4.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/FormationsAccess.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Manager.hpp"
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
