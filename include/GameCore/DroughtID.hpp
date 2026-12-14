#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore {

class DroughtID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x27306a0
    DroughtID(unsigned int objectID);
    // XP2 declaration 0x273bb30
    GameCore::DroughtID & operator=(const GameCore::DroughtID &);
    // XP2 declaration 0x273bc30
    DroughtID(const GameCore::DroughtID &);
    // XP2 declaration 0x273c5e0
    DroughtID(GameCore::DroughtID &&);
    // XP2 declaration 0x273c710
    GameCore::DroughtID & operator=(GameCore::DroughtID &&);
    // XP2 declaration 0x2973ff0
    DroughtID();
};

} // namespace GameCore
