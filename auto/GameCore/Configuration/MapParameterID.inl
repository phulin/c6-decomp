#pragma once
#include "GameCore/Configuration/MapParameterID.hpp"
namespace GameCore::Configuration {
inline MapParameterID::MapParameterID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, MAP_CONFIGURATION) {}
}
