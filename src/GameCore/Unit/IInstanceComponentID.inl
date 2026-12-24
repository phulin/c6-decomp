#pragma once

#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/IInstance.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e82e0
inline GameCore::Player::UnitID IInstance::GetComponentID() const {
    return Player::UnitID(m_eOwner.get(), m_id.get());
}

} // namespace GameCore::Unit
