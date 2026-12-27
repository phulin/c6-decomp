#pragma once
#include "GameCore/Player/ComponentID.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline ComponentID::ComponentID(uint64 newBits)
{
    std::memcpy(this, &newBits, sizeof(newBits));
}
}
namespace GameCore::Player {
inline uint64 ComponentID::GetBits() const {
    return (std::uint64_t{m_nID} << 32) | (std::uint32_t{static_cast<std::uint16_t>(m_eType)} << 16)
        | static_cast<std::uint16_t>(m_eOwner);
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
    const auto bits = GetBits();
    return bits < rhs.GetBits();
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
