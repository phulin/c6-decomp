#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore {

class NationalParkID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2764800
    GameCore::NationalParkID & operator=(GameCore::NationalParkID &&);
    // XP2 declaration 0x2764b20
    GameCore::NationalParkID & operator=(const GameCore::NationalParkID &);
    // XP2 declaration 0x2764c90
    NationalParkID(const GameCore::NationalParkID &);
    // XP2 declaration 0x2765120
    NationalParkID(GameCore::NationalParkID &&);
    // XP2 declaration 0x2765280
    NationalParkID();
    // XP2 declaration 0x2a08fa0
    NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID);
};

} // namespace xp2::GameCore
