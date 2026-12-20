#include "GameCore/Player/ComponentID.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fd0e20
ComponentID::ComponentID(uint64 newBits)
    : m_eOwner(static_cast<std::int16_t>(newBits)), m_eType(static_cast<std::int16_t>(newBits >> 16)),
      m_nID(static_cast<IDType>(newBits >> 32)) {}

// Linux XP2 RVA 0x1fd0e30
GameCore::PlayerTypes ComponentID::GetPlayer() const { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x1fd1080
uint ComponentID::GetID() const { return m_nID; }

// Linux XP2 RVA 0x1fe21f0
ComponentID::ComponentID()
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}

// Linux XP2 RVA 0x1fe4710
ComponentID::ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType)
    : m_eOwner(static_cast<std::int16_t>(playerID)), m_eType(static_cast<std::int16_t>(eType)), m_nID(objectID) {}

// Linux XP2 RVA 0x1fe5c30
uint64 ComponentID::GetBits() const {
    return (std::uint64_t{m_nID} << 32) | (std::uint32_t{static_cast<std::uint16_t>(m_eType)} << 16)
        | static_cast<std::uint16_t>(m_eOwner);
}

// Linux XP2 RVA 0x1fe6b70
GameCore::PlayerTypes ComponentID::GetOwner() const { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x1ff8e80
ComponentID::ComponentID(const GameCore::Player::ComponentID & rhs)
    : m_eOwner(rhs.m_eOwner), m_eType(rhs.m_eType), m_nID(rhs.m_nID) {}

// Linux XP2 RVA 0x2003840
void ComponentID::Reset() {
    m_eOwner = -1;
    m_nID = INVALID_ID;
}

// Linux XP2 RVA 0x21a37d0
bool ComponentID::IsInvalid() const {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

// Linux XP2 RVA 0x2697520
ComponentID::ComponentID(const GameCore::Player::ComponentID * prhs)
    : ComponentID() {
    if (prhs) {
        m_eOwner = prhs->m_eOwner;
        m_eType = prhs->m_eType;
        m_nID = prhs->m_nID;
    }
}

// Linux XP2 RVA 0x2724910
void ComponentID::SetOwner(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2724930
void ComponentID::SetID(uint value) { m_nID = value; }

// Linux XP2 RVA 0x2724940
void ComponentID::SetType(GameCore::Player::ComponentID::Type kind) { m_eType = static_cast<std::int16_t>(kind); }

// Linux XP2 RVA 0x2724990
void ComponentID::Set(GameCore::PlayerTypes player, uint value) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_nID = value;
}

// Linux XP2 RVA 0x277c7f0
void ComponentID::SetPlayer(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2c9b100
void ComponentID::Set(GameCore::PlayerTypes player, uint value, GameCore::Player::ComponentID::Type kind) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_eType = static_cast<std::int16_t>(kind);
    m_nID = value;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcd6d0
GameCore::Player::ComponentID & ComponentID::operator=(const GameCore::Player::ComponentID & rhs) {
    m_eOwner = rhs.m_eOwner;
    m_nID = rhs.m_nID;
    m_eType = rhs.m_eType;
    return *this;
}

// Linux XP2 RVA 0x1fe2480
bool ComponentID::operator!=(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner != rhs.m_eOwner || m_nID != rhs.m_nID || m_eType != rhs.m_eType;
}

// Linux XP2 RVA 0x2006720
bool ComponentID::operator==(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner == rhs.m_eOwner && m_nID == rhs.m_nID && m_eType == rhs.m_eType;
}

// Linux XP2 RVA 0x242fef0
bool ComponentID::operator<(const GameCore::Player::ComponentID & rhs) const {
    const auto bits = GetBits();
    return bits < rhs.GetBits();
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x208e9e0
bool ComponentID::IsValid() const {
    return m_eOwner != -1 && m_nID != INVALID_ID;
}

// Linux XP2 RVA 0x2166b20
GameCore::Player::ComponentID::Type ComponentID::GetType() const {
    return static_cast<Type>(m_eType);
}

} // namespace GameCore::Player
