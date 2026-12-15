#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore {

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
    NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID);
};

} // namespace GameCore
