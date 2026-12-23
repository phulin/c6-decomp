#include "FixedPointT.inl"
#include "GameCore/AI/DealItemEval.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206f3b0
DealItemEval::DealItemEval() : DealItemIndex(0), DealItemValue(0), NumItems(0) {}

// Linux XP2 RVA 0x206f570
DealItemEval::DealItemEval(int itemIndex, GameCore::FixedPoint val)
    : DealItemIndex(itemIndex), DealItemValue(val), NumItems(1) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2065540
GameCore::AI::DealItemEval DealItemEval::operator+(const GameCore::AI::DealItemEval & rhs) const {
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

// Linux XP2 RVA 0x2065600
bool DealItemEval::operator>(const GameCore::AI::DealItemEval & rhs) const {
    if (NumItems >= 3) {
        if (rhs.NumItems < 3) return false;
    } else if (rhs.NumItems >= 3) {
        return true;
    }
    return DealItemValue > rhs.DealItemValue;
}

} // namespace GameCore::AI
