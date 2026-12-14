#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore {

class StormID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2730490
    StormID(unsigned int objectID);
    // XP2 declaration 0x273b510
    GameCore::StormID & operator=(const GameCore::StormID &);
    // XP2 declaration 0x273b610
    StormID(const GameCore::StormID &);
    // XP2 declaration 0x273c1f0
    StormID(GameCore::StormID &&);
    // XP2 declaration 0x273c320
    GameCore::StormID & operator=(GameCore::StormID &&);
    // XP2 declaration 0x2973f20
    StormID();
};

} // namespace xp2::GameCore
