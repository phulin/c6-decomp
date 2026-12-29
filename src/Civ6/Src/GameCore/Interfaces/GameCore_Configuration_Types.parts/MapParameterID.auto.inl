#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_Configuration_Types.h"
namespace GameCore::Configuration {
inline MapParameterID::MapParameterID(uint objectID)
    : ComponentID(static_cast<PlayerTypes>(-1), objectID, MAP_CONFIGURATION) {}
}
