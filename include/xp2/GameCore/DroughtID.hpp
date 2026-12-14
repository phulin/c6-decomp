#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore {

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

} // namespace xp2::GameCore
