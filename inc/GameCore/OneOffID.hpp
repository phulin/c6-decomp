#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "uint.hpp"

namespace GameCore {

class OneOffID : public GameCore::Player::ComponentID {
public:
    OneOffID();
    // XP2 declaration 0x2973d80
    OneOffID(uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore
