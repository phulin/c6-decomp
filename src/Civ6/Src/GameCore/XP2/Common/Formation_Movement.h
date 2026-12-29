#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/Core/Common/Formation_MovementPathFinder.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

namespace GameCore::Formation {

class PathNode : public GameCore::Pathfinder::ResultNode {
public:
    PathNode();
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x2da4de0
    int GetTurn() const;
};

} // namespace GameCore::Formation

namespace GameCore::Formation { class Instance; }
namespace GameCore::Map::Plot { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::Formation::MovementCost {

class Values {
    enum class ZOCValue : int { NeedsCalculation = 0, NotInZOC = 1, InZOC = 2, };
public:
    const GameCore::Formation::Instance * pFormation;
    const GameCore::Map::Plot::Instance * pkFromPlot;
    const GameCore::Map::Plot::Instance * pkToPlot;
    GameCore::FixedPoint xBaseMoves;
    GameCore::FixedPoint xMaxMoves;
    GameCore::FixedPoint xMovesRemaining;
    GameCore::FixedPoint xExitMoves;
    GameCore::Formation::MovementCost::Values::ZOCValue eInZOC;
private:
    GameCore::FixedPoint xHardMinimumCost;
    GameCore::FixedPoint xSoftMaximumCost;
    GameCore::FixedPoint xRegularCost;
    GameCore::FixedPoint xToPlotExitMoves;
public:
    // XP2 declaration 0x2945cc0
    Values();
    // XP2 declaration 0x2945d40
    Values(const GameCore::Formation::Instance * pFormationIn, const GameCore::Map::Plot::Instance * pkFromPlotIn, const GameCore::Map::Plot::Instance * pkToPlotIn, int iBaseMovesIn, GameCore::FixedPoint xMaxMovesIn, GameCore::FixedPoint xMovesRemainingIn, GameCore::FixedPoint xExitMovesIn, GameCore::Formation::MovementCost::Values::ZOCValue eInZOCIn);
    // XP2 declaration 0x2945de0
    GameCore::FixedPoint GetFinalCost() const;
    // XP2 declaration 0x2945e70
    void ChangeRegularCost(GameCore::FixedPoint xValue);
    // XP2 declaration 0x2945e80
    void UpdateHardMinimumCost(GameCore::FixedPoint xMinimumToApply);
    // XP2 declaration 0x2945eb0
    void UpdateSoftMaximumCost(GameCore::FixedPoint xMaximumToApply);
    // XP2 declaration 0x2945ee0
    void ChangeToPlotExitCost(GameCore::FixedPoint xValue);
    // XP2 declaration 0x2945ef0
    GameCore::FixedPoint GetToPlotExitCost() const;
};

} // namespace GameCore::Formation::MovementCost

namespace GameCore::Formation { class Instance; }
namespace GameCore::Formation::MovementCost { class Values; }
namespace GameCore::Formation { class MovementPathFinder; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Formation {

class Movement {
    enum Modifiers { NO_MODIFIERS = 0, MOVE_TERRITORY_NO_UNEXPLORED = 1, MOVE_TERRITORY_NO_ENEMY = 2, MOVE_IGNORE_STACKING = 4, MOVE_NO_DANGER = 8, MOVE_ATTACK = 16, MOVE_DECLARE_WAR = 32, MOVE_MAXIMIZE_EXPLORE = 64, MOVE_STAY_ON_LAND = 128, MOVE_FIRST_MOVE_OF_TURN = 256, MOVE_ANY_ROUTE = 512, MOVE_ROUTE_ALLOW_UNEXPLORED = 1024, MOVE_IGNORE_ZOC = 2048, MOVE_IGNORE_STACKING_AFTER_TURN = 4096, MOVE_MIXED_NAVAL_FORMATION = 8192, MOVE_IGNORE_UNEXPLORED_DESTINATION = 16384, MOVE_NO_WATER_DANGER = 32768, };
    using MovementPathFinderPtr = std::unique_ptr<GameCore::Formation::MovementPathFinder, std::default_delete<GameCore::Formation::MovementPathFinder> >;
    using PathFinderArray = std::vector<std::unique_ptr<GameCore::Formation::MovementPathFinder, std::default_delete<GameCore::Formation::MovementPathFinder> >, std::allocator<std::unique_ptr<GameCore::Formation::MovementPathFinder, std::default_delete<GameCore::Formation::MovementPathFinder> > > >;
protected:
    GameCore::Map::Instance * m_pkParent;
    uint m_uiMaxPathFinders;
    GameCore::Formation::Movement::PathFinderArray m_kPathFinders;
    static GameCore::Formation::Movement ms_kInstance;
public:
    // XP2 declaration 0x2945f10
    Movement();
    // XP2 declaration 0x2945f30
    ~Movement();
    // XP2 declaration 0x2945f40
    void Initialize(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x29475d0
    void Initialize();
    // XP2 declaration 0x2947620
    void Uninitialize();
    // XP2 declaration 0x2947680
    static int MoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    static int MoveTo(GameCore::Formation::Instance *, int, int, uint);
    static int MoveTo(GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, uint);
    // XP2 declaration 0x29482c0
    static int TestMoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    static int TestMoveTo(GameCore::Formation::Instance *, int, int, uint);
    // XP2 declaration 0x21a3bc0
    static int TestMoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkPlot, uint uiModifiers);
    // XP2 declaration 0x2948a30
    static int TestMoveTo(GameCore::Pathfinder::ResultNodeArray * pkOuputPathList, const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    // XP2 declaration 0x26b0db0
    static int TestMoveTo(GameCore::Pathfinder::ResultNodeArray & ouputPathList, const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    // XP2 declaration 0x2948ce0
    static int TestMoveTo(const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers);
    static int TestMoveTo(const GameCore::Formation::Instance *, int, int, uint);
    static int TestMoveTo(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, uint);
    // XP2 declaration 0x2947610
    void SetMaxPathFinders(uint uiMaxPathFinders);
    // XP2 declaration 0x2947670
    uint GetMaxPathFinders() const;
    // XP2 declaration 0x2142ae0
    static GameCore::Formation::Movement & GetInstance();
    // XP2 declaration 0x2946400
    int PathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2946440
    int PathDestValid(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2948fc0
    int PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
    // XP2 declaration 0x2946520
    GameCore::FixedPoint PathCost(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2946a80
    int PathValid(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkCheckNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2945c40
    int PathAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x29455e0
    int PathNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2947210
    void PathInitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2945570
    void CustomMovesRemainingPathInitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2947500
    void PathUninitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2945790
    void CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2947510
    int PathNodeExtraChildrenCount(GameCore::Pathfinder::WorkingNode * pkNode, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2947550
    int PathNodeGetExtraChildren(GameCore::Pathfinder::WorkingNode * pkNode, int iIndex, int & x, int & y, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2945150
    int BreadthFirstPathDest(int iToX, int iToY, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949730
    int BreadthFirstPathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost);
    // XP2 declaration 0x2945160
    int BreadthFirstPathValid(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949050
    static bool ConsumesAllMoves(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x2949840
    static bool CostsOnlyOne(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x2949740
    static bool IsSlowedByZOC(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x29484e0
    static GameCore::FixedPoint MovementCost(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot, int iBaseMoves, GameCore::FixedPoint xMaxMoves, GameCore::FixedPoint xMovesRemaining, uint uiModifiers);
    // XP2 declaration 0x2949170
    static GameCore::FixedPoint MovementCost(GameCore::Formation::MovementCost::Values & kValues, const GameCore::Map::Plot::Instance * pkFinalDestPlot, uint uiModifiers);
    // XP2 declaration 0x2948430
    static GameCore::FixedPoint MovementCostNoZOC(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot, int iBaseMoves, GameCore::FixedPoint xMaxMoves, GameCore::FixedPoint xMovesRemaining, uint uiModifiers);
    // XP2 declaration 0x29487d0
    static bool IsInZOC(const GameCore::Formation::Instance * pkFormation);
    // XP2 declaration 0x2945100
    GameCore::Formation::MovementPathFinder * AcquirePathFinder();
protected:
    // XP2 declaration 0x2949230
    void PathNodeInitializeCache(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkCheckNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949850
    static void ApplyMovementRules(GameCore::Formation::MovementCost::Values & kValues);
    // XP2 declaration 0x2948820
    static bool UpdatePathCache(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kDestLocation, uint uiModifiers);
    // XP2 declaration 0x2948d20
    static bool GeneratePath(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kDestLocation, uint uiModifiers, bool bReuse, int * piPathTurns);
    // XP2 declaration 0x2948b90
    static bool GeneratePath(GameCore::Pathfinder::ResultNodeArray * pkOuputPathList, const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kDestLocation, uint uiModifiers, bool bReuse, int * piPathTurns);
    // XP2 declaration 0x2949060
    static bool IsSlowedByZOC(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x29485a0
    static bool MoveChildren(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kPrevLocation, const GameCore::PlotCoord & kNewLocation, bool bMoveComplete);
public:
    // XP2 declaration 0x2949ce0
    // XP2 declaration 0x294a5c0
    template<class MethodT0>
    int BreadthFirstPlanningPathNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x2949f10
    // XP2 declaration 0x294a7c0
    template<class MethodT0>
    int BreadthFirstPlanningChildNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    // XP2 declaration 0x29498d0
    // XP2 declaration 0x294a2a0
    template<class MethodT0>
    static void BreadthFirstSearch(const GameCore::Formation::Instance * pkFormation, MethodT0 & output, bool bResetMovement, int iNumTurns, uint uiModifiers);
};

inline int PathNode::GetTurn() const {
    return m_iData2;
}
}

namespace GameCore::Formation::MovementCost {
inline Values::Values(const GameCore::Formation::Instance * pFormationIn,
               const GameCore::Map::Plot::Instance * pkFromPlotIn,
               const GameCore::Map::Plot::Instance * pkToPlotIn,
               int iBaseMovesIn,
               GameCore::FixedPoint xMaxMovesIn,
               GameCore::FixedPoint xMovesRemainingIn,
               GameCore::FixedPoint xExitMovesIn,
               GameCore::Formation::MovementCost::Values::ZOCValue eInZOCIn)
    : pFormation(pFormationIn),
      pkFromPlot(pkFromPlotIn),
      pkToPlot(pkToPlotIn),
      xBaseMoves(iBaseMovesIn),
      xMaxMoves(xMaxMovesIn),
      xMovesRemaining(xMovesRemainingIn),
      xExitMoves(xExitMovesIn),
      eInZOC(eInZOCIn),
      xHardMinimumCost(0),
      xSoftMaximumCost(8388607),
      xRegularCost(0),
      xToPlotExitMoves(0) {}
}

namespace GameCore::Formation::MovementCost {
inline Values::Values()
    : pFormation(nullptr),
      pkFromPlot(nullptr),
      pkToPlot(nullptr),
      xBaseMoves(0),
      xMaxMoves(0),
      xMovesRemaining(0),
      xExitMoves(0),
      eInZOC(ZOCValue::NeedsCalculation),
      xHardMinimumCost(0),
      xSoftMaximumCost(8388607),
      xRegularCost(0),
      xToPlotExitMoves(0) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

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

namespace GameCore::Formation {

// Linux XP2 RVA 0x2142ae0
inline Movement & Movement::GetInstance() { return ms_kInstance; }

} // namespace GameCore::Formation
