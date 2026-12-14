#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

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
