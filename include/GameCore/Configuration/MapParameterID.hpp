#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::Configuration {

class MapParameterID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2d5dcb0
    MapParameterID(unsigned int objectID);
};

} // namespace GameCore::Configuration
