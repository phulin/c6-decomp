#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe21f0
ComponentID::ComponentID()
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}

} // namespace GameCore::Player
