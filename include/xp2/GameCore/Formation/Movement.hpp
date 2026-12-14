#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Formation {

class Movement {
public:
    // XP2 declaration 0x2142ae0
    static GameCore::Formation::Movement & GetInstance();
    // XP2 declaration 0x2945f30
    ~Movement();
    // XP2 declaration 0x2949050
    static bool ConsumesAllMoves(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x2949840
    static bool CostsOnlyOne(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot);
    // XP2 declaration 0x29498d0
    // DWARF: static void BreadthFirstSearch<GameCore::AI::Planning::Instance>(const GameCore::Formation::Instance * pkFormation, GameCore::AI::Planning::Instance & output, bool bResetMovement, int iNumTurns, uint uiModifiers);
    static void BreadthFirstSearch(const GameCore::Formation::Instance * pkFormation, GameCore::AI::Planning::Instance & output, bool bResetMovement, int iNumTurns, unsigned int uiModifiers, xp2::Specialization<"GameCore::AI::Planning::Instance">);
    // XP2 declaration 0x2949ce0
    // DWARF: int BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    int BreadthFirstPlanningPathNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder, xp2::Specialization<"GameCore::AI::Planning::Instance">);
    // XP2 declaration 0x2949f10
    // DWARF: int BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder);
    int BreadthFirstPlanningChildNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder, xp2::Specialization<"GameCore::AI::Planning::Instance">);
private:
    GameCore::Map::Instance * m_pkParent;  // 0x0
    unsigned int m_uiMaxPathFinders;  // 0x8
    xp2::Type<"GameCore::Formation::Movement::PathFinderArray"> m_kPathFinders;  // 0x10
    xp2::Type<"GameCore::Formation::Movement"> ms_kInstance;
};

} // namespace xp2::GameCore::Formation
