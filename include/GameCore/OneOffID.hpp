#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore {

class OneOffID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2973d80
    OneOffID(unsigned int objectID);
    // XP2 declaration 0x29740d0
    OneOffID(const GameCore::OneOffID &);
    // XP2 declaration 0x29756e0
    OneOffID(GameCore::OneOffID &&);
    // XP2 declaration 0x2975810
    GameCore::OneOffID & operator=(GameCore::OneOffID &&);
};

} // namespace GameCore
