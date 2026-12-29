#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
namespace GameCore::City {
inline GameCore::OrderTypes BuildQueueNode::GetOrderType() const {
    return eDirective;
}
}
namespace GameCore::City {
inline BuildQueueNode::BuildQueueNode()
    : eDirective(OrderTypes::NO_ORDER), iFlags(0) {}
}
