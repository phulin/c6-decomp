#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class UnitID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x21a7450
    UnitID();
    // XP2 declaration 0x20bcfc0
    UnitID(GameCore::PlayerTypes playerID, uint objectID)
        : ComponentID(playerID, objectID, UNIT) {}
    // XP2 declaration 0x2d48240
    void Set(const GameCore::Player::ComponentID & kSource);
};

} // namespace GameCore::Player
