#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Player {

class NotificationID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2722e30
    NotificationID(const GameCore::Player::NotificationID &);
    // XP2 declaration 0x2ab70f0
    NotificationID();
    // XP2 declaration 0x2cd10c0
    NotificationID(GameCore::PlayerTypes playerID, unsigned int objectID);
    // XP2 declaration 0x2d2e8a0
    GameCore::Player::NotificationID & operator=(const GameCore::Player::NotificationID &);
};

} // namespace xp2::GameCore::Player
