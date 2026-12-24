#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcc140
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::Player
