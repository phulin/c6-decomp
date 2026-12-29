#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dc70
inline MapScriptHandler::MapScriptHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dc90
inline RulesetHandler::RulesetHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Configuration
