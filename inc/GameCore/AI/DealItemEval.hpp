#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "uint.hpp"

namespace GameCore::AI {

struct DealItemEval {
    int DealItemIndex;
    GameCore::FixedPoint DealItemValue;
    uint NumItems;
    // XP2 declaration 0x206f570
    DealItemEval(int itemIndex, GameCore::FixedPoint val);
    // XP2 declaration 0x206f3b0
    DealItemEval();
    // XP2 declaration 0x2065540
    GameCore::AI::DealItemEval operator+(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x2065600
    bool operator>(const GameCore::AI::DealItemEval & rhs) const;
};

} // namespace GameCore::AI
