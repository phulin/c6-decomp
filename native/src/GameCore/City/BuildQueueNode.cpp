#include "GameCore/City/BuildQueueNode.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"

namespace GameCore::Utilities {
const ::Data::TypedVariant * FindVariant(
    const ::Data::TypedVariantKeyedContainer & kParameters, unsigned int uiParamType);
}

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

// Linux XP2 RVA 0x284d1a0
bool GameCore::City::BuildQueueNode::Read(const ::Data::TypedVariantMap & kParameters) {
    GameCore::City::Operations::Build::ClassParameters::Read(kParameters);
    if (const auto *directive = GameCore::Utilities::FindVariant(kParameters, 0x053af4aeu))
        eDirective = static_cast<GameCore::OrderTypes>(directive->GetValue().m_iValue);
    if (const auto *flags = GameCore::Utilities::FindVariant(kParameters, 0xc65a8ea6u))
        iFlags = static_cast<int>(*flags);
    return true;
}

// Linux XP2 RVA 0x284d210
AutoVariableString GameCore::City::BuildQueueNode::toString() const {
    AutoVariableString parameters = GameCore::City::Operations::Build::ClassParameters::toString();
    AutoVariableString result;
    result.reserve(0x100);
    result.sprintf("production type: %d, flags: %d", eDirective, iFlags);
    result += parameters;
    return result;
}
