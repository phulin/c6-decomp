#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "uint.hpp"

namespace GameCore {

class StormID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2973f20
    StormID();
    // XP2 declaration 0x2730490
    StormID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore
