#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariableString.hpp"

#include <cstring>

namespace GameCore::Player {

// Linux XP2 RVA 0x1fd0e20
ComponentID::ComponentID(uint64 newBits)
{
    std::memcpy(this, &newBits, sizeof(newBits));
}

// Linux XP2 RVA 0x1fe5c30
uint64 ComponentID::GetBits() const {
    return (std::uint64_t{m_nID} << 32) | (std::uint32_t{static_cast<std::uint16_t>(m_eType)} << 16)
        | static_cast<std::uint16_t>(m_eOwner);
}

// Linux XP2 RVA 0x21a37d0
bool ComponentID::IsInvalid() const {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

// Linux XP2 RVA 0x2724910
void ComponentID::SetOwner(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2724940
void ComponentID::SetType(GameCore::Player::ComponentID::Type kind) { m_eType = static_cast<std::int16_t>(kind); }

// Linux XP2 RVA 0x2724990
void ComponentID::Set(GameCore::PlayerTypes player, uint value) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_nID = value;
}

// Linux XP2 RVA 0x2c9b100
void ComponentID::Set(GameCore::PlayerTypes player, uint value, GameCore::Player::ComponentID::Type kind) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_eType = static_cast<std::int16_t>(kind);
    m_nID = value;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x242fef0
bool ComponentID::operator<(const GameCore::Player::ComponentID & rhs) const {
    const auto bits = GetBits();
    return bits < rhs.GetBits();
}

// Linux XP2 RVA 0x2d56260
AutoVariableString ComponentID::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%i:%i:%i", m_eType, m_eOwner, m_nID);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2d555a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ComponentID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
