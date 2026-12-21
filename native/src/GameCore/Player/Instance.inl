#pragma once

#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2421870
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

} // namespace GameCore::Player
