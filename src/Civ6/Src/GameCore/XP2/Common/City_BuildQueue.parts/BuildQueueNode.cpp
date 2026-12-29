#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/City/BuildQueueNode.cpp.h"

namespace GameCore::City {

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
