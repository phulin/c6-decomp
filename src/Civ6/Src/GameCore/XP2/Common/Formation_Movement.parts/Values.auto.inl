#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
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
