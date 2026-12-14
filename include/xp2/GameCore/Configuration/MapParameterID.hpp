#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Configuration {

class MapParameterID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2d5dcb0
    MapParameterID(unsigned int objectID);
};

} // namespace xp2::GameCore::Configuration
