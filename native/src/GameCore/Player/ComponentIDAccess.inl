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

// Linux XP2 RVA 0x1fd0e30
inline GameCore::PlayerTypes ComponentID::GetPlayer() const { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x2724930
inline void ComponentID::SetID(uint value) { m_nID = value; }

// Linux XP2 RVA 0x277c7f0
inline void ComponentID::SetPlayer(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }

} // namespace GameCore::Player
