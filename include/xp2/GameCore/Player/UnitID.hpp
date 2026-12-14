#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Player {

class UnitID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x20bcfc0
    UnitID(GameCore::PlayerTypes playerID, unsigned int objectID);
    // XP2 declaration 0x21a3ba0
    GameCore::Player::UnitID & operator=(GameCore::Player::UnitID &&);
    // XP2 declaration 0x21a7440
    UnitID(GameCore::Player::UnitID &&);
    // XP2 declaration 0x21a7450
    UnitID();
    // XP2 declaration 0x21a7630
    UnitID(const GameCore::Player::UnitID &);
    // XP2 declaration 0x21a7700
    GameCore::Player::UnitID & operator=(const GameCore::Player::UnitID &);
    // XP2 declaration 0x2d48240
    void Set(const GameCore::Player::ComponentID & kSource);
};

} // namespace xp2::GameCore::Player
