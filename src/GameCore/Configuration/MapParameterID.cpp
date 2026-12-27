#include "GameCore/Configuration/MapParameterID.hpp"
#include "au/GameCore/Configuration/MapParameterID.cpp.h"

namespace GameCore::Configuration {

// Linux XP2 RVA 0x2d5dcb0
MapParameterID::MapParameterID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, MAP_CONFIGURATION) {}

} // namespace GameCore::Configuration
