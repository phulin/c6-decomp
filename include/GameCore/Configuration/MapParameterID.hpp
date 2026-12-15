#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Configuration {

class MapParameterID : public GameCore::Player::ComponentID {
public:
    MapParameterID(unsigned int objectID);
};

} // namespace GameCore::Configuration
