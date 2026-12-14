#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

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
