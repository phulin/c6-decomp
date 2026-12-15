#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

class NotificationID : public GameCore::Player::ComponentID {
public:
    NotificationID(const GameCore::Player::NotificationID &);
    NotificationID();
    NotificationID(GameCore::PlayerTypes playerID, unsigned int objectID);
    GameCore::Player::NotificationID & operator=(const GameCore::Player::NotificationID &);
};

} // namespace GameCore::Player
