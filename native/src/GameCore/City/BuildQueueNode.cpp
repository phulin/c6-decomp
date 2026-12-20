#include "GameCore/City/BuildQueueNode.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28606e0
GameCore::OrderTypes BuildQueueNode::GetOrderType() const {
    return eDirective;
}

// Linux XP2 RVA 0x285ed00
BuildQueueNode::BuildQueueNode()
    : eDirective(OrderTypes::NO_ORDER), iFlags(0) {}

} // namespace GameCore::City

// Linux XP2 RVA 0x284d180
bool GameCore::City::BuildQueueNode::Read(::Serialization::IStream &) { return true; }

// Linux XP2 RVA 0x284d190
bool GameCore::City::BuildQueueNode::Write(::Serialization::OStream &) const { return true; }

// Linux XP2 RVA 0x284d200
bool GameCore::City::BuildQueueNode::Write(::Data::TypedVariantMap &) const { return false; }
