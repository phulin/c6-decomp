#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore::Player {

class UnitID : public GameCore::Player::ComponentID {
public:
    UnitID(GameCore::PlayerTypes playerID, unsigned int objectID);
    GameCore::Player::UnitID & operator=(GameCore::Player::UnitID &&);
    UnitID(GameCore::Player::UnitID &&);
    UnitID();
    UnitID(const GameCore::Player::UnitID &);
    GameCore::Player::UnitID & operator=(const GameCore::Player::UnitID &);
    void Set(const GameCore::Player::ComponentID & kSource);
};

} // namespace GameCore::Player
