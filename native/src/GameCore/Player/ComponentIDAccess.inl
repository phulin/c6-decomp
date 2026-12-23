#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe6b70
inline GameCore::PlayerTypes ComponentID::GetOwner() const { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x208e9e0
inline bool ComponentID::IsValid() const {
    return m_eOwner != -1 && m_nID != INVALID_ID;
}

// Linux XP2 RVA 0x1fd1080
inline uint ComponentID::GetID() const { return m_nID; }

// Linux XP2 RVA 0x2166b20
inline GameCore::Player::ComponentID::Type ComponentID::GetType() const {
    return static_cast<Type>(m_eType);
}

} // namespace GameCore::Player
