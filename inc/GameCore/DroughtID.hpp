#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "uint.hpp"

namespace GameCore {

class DroughtID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2973ff0
    DroughtID();
    // XP2 declaration 0x27306a0
    DroughtID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore
