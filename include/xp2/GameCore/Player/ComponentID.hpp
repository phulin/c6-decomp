#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ComponentID {
public:
    // XP2 declaration 0x1fcd6d0
    GameCore::Player::ComponentID & operator=(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x1fd0e20
    ComponentID(uint64_t newBits);
    // XP2 declaration 0x1fe21f0
    ComponentID();
    // XP2 declaration 0x1fe4710
    // DWARF: ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType);
    ComponentID(GameCore::PlayerTypes playerID, unsigned int objectID, xp2::Type<"GameCore::Player::ComponentID::Type"> eType);
    // XP2 declaration 0x1ff8e80
    ComponentID(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2697520
    ComponentID(const GameCore::Player::ComponentID * prhs);
    // XP2 declaration 0x2d56260
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    // GameCore::Player::ComponentID::union  /* anonymous */;
    xp2::Type<"const GameCore::Player::ComponentID::IDType"> INVALID_ID;
};

} // namespace xp2::GameCore::Player
