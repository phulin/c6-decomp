#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline ComponentID::ComponentID(uint64 newBits) : m_bits(newBits) {}
inline uint64 ComponentID::GetBits() const {
    return m_bits;
}
}
namespace GameCore::Player {
inline void ComponentID::SetOwner(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }
}
namespace GameCore::Player {
inline void ComponentID::SetType(GameCore::Player::ComponentID::Type kind) { m_eType = static_cast<std::int16_t>(kind); }
}
namespace GameCore::Player {
inline void ComponentID::Set(GameCore::PlayerTypes player, uint value) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_nID = value;
}
}
namespace GameCore::Player {
inline void ComponentID::Set(GameCore::PlayerTypes player, uint value, GameCore::Player::ComponentID::Type kind) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_eType = static_cast<std::int16_t>(kind);
    m_nID = value;
}
}
namespace GameCore::Player {
inline bool ComponentID::operator<(const GameCore::Player::ComponentID & rhs) const {
    return m_bits < rhs.m_bits;
}
}
namespace GameCore::Player {
inline AutoVariableString ComponentID::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%i:%i:%i", m_eType, m_eOwner, m_nID);
    return text;
}
}
namespace GameCore::Player {
inline ComponentID::ComponentID()
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}
}
