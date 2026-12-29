#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "au/GameCore/Formation/MovementCost/Values.cpp.h"

namespace GameCore::Formation::MovementCost {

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
