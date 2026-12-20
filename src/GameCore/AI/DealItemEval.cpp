#include "GameCore/AI/DealItemEval.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2065540
DealItemEval DealItemEval::operator+(const DealItemEval& rhs) const {
    DealItemEval total;
    if (DealItemValue + rhs.DealItemValue <= FixedPoint{100}) {
        total.DealItemValue = DealItemValue + rhs.DealItemValue;
        total.NumItems = NumItems + rhs.NumItems;
    } else {
        const auto& best = DealItemValue > rhs.DealItemValue ? *this : rhs;
        total.DealItemValue = best.DealItemValue;
        total.NumItems = best.NumItems;
    }
    return total;
}

// Linux XP2 RVA 0x2065600
bool DealItemEval::operator>(const DealItemEval& rhs) const {
    if ((NumItems < 3) != (rhs.NumItems < 3)) return NumItems < 3;
    return DealItemValue > rhs.DealItemValue;
}

} // namespace GameCore::AI
