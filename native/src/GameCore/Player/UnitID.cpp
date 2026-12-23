#include "GameCore/Player/UnitID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20bcfc0
UnitID::UnitID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, UNIT) {}

// Linux XP2 RVA 0x21a7450
UnitID::UnitID() {
    m_eType = UNIT;
}

// Linux XP2 RVA 0x2d48240
void UnitID::Set(const GameCore::Player::ComponentID & source) {
    m_eOwner = static_cast<int16>(source.GetOwner());
    m_nID = source.GetID();
}

} // namespace GameCore::Player
