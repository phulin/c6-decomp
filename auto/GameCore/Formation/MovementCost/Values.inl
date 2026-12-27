#pragma once
#include "GameCore/Formation/MovementCost/Values.hpp"
namespace GameCore::Formation::MovementCost {
inline GameCore::FixedPoint Values::GetFinalCost() const {
    GameCore::FixedPoint xCost(xRegularCost);
    if (xCost > xSoftMaximumCost) xCost = xSoftMaximumCost;
    if (xCost < xHardMinimumCost) xCost = xHardMinimumCost;
    if (!(xCost > GameCore::FixedPoint(0))) xCost = 1;
    return xCost;
}
}
namespace GameCore::Formation::MovementCost {
inline void Values::UpdateHardMinimumCost(GameCore::FixedPoint xMinimumToApply) {
    if (xMinimumToApply > xHardMinimumCost) xHardMinimumCost = xMinimumToApply;
}
}
namespace GameCore::Formation::MovementCost {
inline GameCore::FixedPoint Values::GetToPlotExitCost() const {
    return xToPlotExitMoves;
}
}
