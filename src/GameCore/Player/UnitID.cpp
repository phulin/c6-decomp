#include "GameCore/Player/UnitID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20bcfc0
UnitID::UnitID(GameCore::PlayerTypes playerID, unsigned int objectID)
    : ComponentID{static_cast<std::int16_t>(playerID), 1, objectID} {}

// Linux XP2 RVA 0x21a3ba0
UnitID& UnitID::operator=(UnitID&&) = default;

// Linux XP2 RVA 0x21a7440
UnitID::UnitID(UnitID&&) = default;

// Linux XP2 RVA 0x21a7450
UnitID::UnitID() {
    SetType(1);
}

// Linux XP2 RVA 0x21a7630
UnitID::UnitID(const UnitID&) = default;

// Linux XP2 RVA 0x21a7700
UnitID& UnitID::operator=(const UnitID&) = default;

// Linux XP2 RVA 0x2d48240
void UnitID::Set(const GameCore::Player::ComponentID& source) {
    SetOwner(source.GetOwner());
    SetID(source.GetID());
}

} // namespace GameCore::Player
