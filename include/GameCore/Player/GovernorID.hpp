#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore::Player {

class GovernorID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fdb0
    GovernorID();
    // XP2 declaration 0x243d320
    GovernorID(GameCore::PlayerTypes playerID, unsigned int objectID);
};

} // namespace GameCore::Player
