#pragma once

#include "Libraries.hpp"

namespace GameCore::Formation { class Instance; }
namespace GameCore::Map::Plot { class Instance; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"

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
