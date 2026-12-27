#include "FixedPointT.inl"
#include "GameCore/AI/DealItemEval.hpp"
#include "au/GameCore/AI/DealItemEval.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x206f3b0
DealItemEval::DealItemEval() : DealItemIndex(0), DealItemValue(0), NumItems(0) {}

// Linux XP2 RVA 0x206f570
DealItemEval::DealItemEval(int itemIndex, GameCore::FixedPoint val)
    : DealItemIndex(itemIndex), DealItemValue(val), NumItems(1) {}

} // namespace GameCore::AI

namespace GameCore::AI {





} // namespace GameCore::AI
