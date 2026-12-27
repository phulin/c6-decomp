#include "FixedPointT.inl"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "au/GameCore/Formation/MovementCost/Values.cpp.h"

namespace GameCore::Formation::MovementCost {

// Linux XP2 RVA 0x2945cc0
Values::Values()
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

// Linux XP2 RVA 0x2945d40
Values::Values(const GameCore::Formation::Instance * pFormationIn,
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



// Linux XP2 RVA 0x2945e70
void Values::ChangeRegularCost(GameCore::FixedPoint xValue) {
    xRegularCost += xValue;
}



// Linux XP2 RVA 0x2945eb0
void Values::UpdateSoftMaximumCost(GameCore::FixedPoint xMaximumToApply) {
    if (xMaximumToApply < xSoftMaximumCost) xSoftMaximumCost = xMaximumToApply;
}

// Linux XP2 RVA 0x2945ee0
void Values::ChangeToPlotExitCost(GameCore::FixedPoint xValue) {
    xToPlotExitMoves += xValue;
}



} // namespace GameCore::Formation::MovementCost
