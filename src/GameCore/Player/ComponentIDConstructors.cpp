#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe21f0
ComponentID::ComponentID()
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}

// Linux XP2 RVA 0x1fe4710
ComponentID::ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType)
    : m_eOwner(static_cast<std::int16_t>(playerID)), m_eType(static_cast<std::int16_t>(eType)), m_nID(objectID) {}

} // namespace GameCore::Player
