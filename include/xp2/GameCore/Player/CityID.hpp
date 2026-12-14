#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Player {

class CityID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x1fe6b20
    CityID(GameCore::PlayerTypes playerID, unsigned int objectID);
    // XP2 declaration 0x1ff21d0
    CityID(GameCore::Player::CityID &&);
    // XP2 declaration 0x1ff21e0
    CityID(const GameCore::Player::CityID &);
    // XP2 declaration 0x2002820
    CityID();
    // XP2 declaration 0x2002e10
    GameCore::Player::CityID & operator=(GameCore::Player::CityID &&);
    // XP2 declaration 0x20b3ce0
    GameCore::Player::CityID & operator=(const GameCore::Player::CityID &);
};

} // namespace xp2::GameCore::Player
