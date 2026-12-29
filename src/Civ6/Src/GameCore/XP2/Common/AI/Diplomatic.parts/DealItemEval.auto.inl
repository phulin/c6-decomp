#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.hpp"
namespace GameCore::AI {
inline DealItemEval::DealItemEval() : DealItemIndex(0), DealItemValue(0), NumItems(0) {}
}
namespace GameCore::AI {
inline GameCore::AI::DealItemEval DealItemEval::operator+(const GameCore::AI::DealItemEval & rhs) const {
    DealItemEval total;
    if (DealItemValue + rhs.DealItemValue <= FixedPoint{100}) {
        total.DealItemValue = DealItemValue + rhs.DealItemValue;
        total.NumItems = NumItems + rhs.NumItems;
    } else {
        if (DealItemValue > rhs.DealItemValue) {
            total.DealItemValue = DealItemValue;
            total.NumItems = NumItems;
        } else {
            total.DealItemValue = rhs.DealItemValue;
            total.NumItems = rhs.NumItems;
        }
    }
    return total;
}
}
namespace GameCore::AI {
inline bool DealItemEval::operator>(const GameCore::AI::DealItemEval & rhs) const {
    if (NumItems >= 3) {
        if (rhs.NumItems < 3) return false;
    } else if (rhs.NumItems >= 3) {
        return true;
    }
    return DealItemValue > rhs.DealItemValue;
}
}
namespace GameCore::AI {
inline DealItemEval::DealItemEval(int itemIndex, GameCore::FixedPoint val)
    : DealItemIndex(itemIndex), DealItemValue(val), NumItems(1) {}
}
