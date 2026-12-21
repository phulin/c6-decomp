#pragma once

#include "GameCore/Game/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x24212c0
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

} // namespace GameCore::Game
