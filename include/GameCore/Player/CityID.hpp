#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore::Player {

class CityID : public GameCore::Player::ComponentID {
public:
    CityID(GameCore::PlayerTypes playerID, unsigned int objectID);
    CityID(GameCore::Player::CityID &&);
    CityID(const GameCore::Player::CityID &);
    CityID();
    GameCore::Player::CityID & operator=(GameCore::Player::CityID &&);
    GameCore::Player::CityID & operator=(const GameCore::Player::CityID &);
};

} // namespace GameCore::Player
