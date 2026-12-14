#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore {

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

} // namespace xp2::GameCore
