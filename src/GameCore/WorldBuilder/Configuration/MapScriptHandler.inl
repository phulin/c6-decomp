#pragma once

#include "GameCore/WorldBuilder/Configuration/MapScriptHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dc70
inline MapScriptHandler::MapScriptHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Configuration
