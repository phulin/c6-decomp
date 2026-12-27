#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class NotificationID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2ab70f0
    NotificationID();
    // XP2 declaration 0x2cd10c0
    NotificationID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Player
