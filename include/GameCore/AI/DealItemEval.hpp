#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class DealItemEval {
public:
    // XP2 declaration 0x2065540
    GameCore::AI::DealItemEval operator+(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x2065600
    bool operator>(const GameCore::AI::DealItemEval & rhs) const;
    // Linux XP2 RVA 0x206f3b0
    DealItemEval() = default;
    // Linux XP2 RVA 0x206f570
    DealItemEval(int itemIndex, GameCore::FixedPoint val)
        : DealItemIndex(itemIndex), DealItemValue(val), NumItems(1) {}
    // Linux XP2 RVA 0x20835e0
    DealItemEval(GameCore::AI::DealItemEval &&) noexcept = default;
    // Linux XP2 RVA 0x2083620
    GameCore::AI::DealItemEval & operator=(const GameCore::AI::DealItemEval &) = default;
    // Linux XP2 RVA 0x2083780
    DealItemEval(const GameCore::AI::DealItemEval &) = default;
    // Linux XP2 RVA 0x20837b0
    GameCore::AI::DealItemEval & operator=(GameCore::AI::DealItemEval &&) noexcept = default;

    int DealItemIndex = 0;  // 0x0
    GameCore::FixedPoint DealItemValue{0};  // 0x4
    unsigned int NumItems = 0;  // 0x8
};

static_assert(sizeof(DealItemEval) == 0xc);

} // namespace GameCore::AI
