#pragma once
#include "GameCore/City/BuildQueueNode.hpp"
namespace GameCore::City {
inline GameCore::OrderTypes BuildQueueNode::GetOrderType() const {
    return eDirective;
}
}
namespace GameCore::City {
inline BuildQueueNode::BuildQueueNode()
    : eDirective(OrderTypes::NO_ORDER), iFlags(0) {}
}
