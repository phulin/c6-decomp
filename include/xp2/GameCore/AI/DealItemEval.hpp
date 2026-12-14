#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DealItemEval {
public:
    // XP2 declaration 0x2065540
    GameCore::AI::DealItemEval operator+(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x2065600
    bool operator>(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x206f3b0
    DealItemEval();
    // XP2 declaration 0x206f570
    DealItemEval(int itemIndex, GameCore::FixedPoint val);
    // XP2 declaration 0x20835e0
    DealItemEval(GameCore::AI::DealItemEval &&);
    // XP2 declaration 0x2083620
    GameCore::AI::DealItemEval & operator=(const GameCore::AI::DealItemEval &);
    // XP2 declaration 0x2083780
    DealItemEval(const GameCore::AI::DealItemEval &);
    // XP2 declaration 0x20837b0
    GameCore::AI::DealItemEval & operator=(GameCore::AI::DealItemEval &&);
private:
    int DealItemIndex;  // 0x0
    GameCore::FixedPoint DealItemValue;  // 0x4
    unsigned int NumItems;  // 0x8
};

} // namespace xp2::GameCore::AI
