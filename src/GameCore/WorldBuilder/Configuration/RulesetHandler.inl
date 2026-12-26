#pragma once

#include "GameCore/WorldBuilder/Configuration/RulesetHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dc90
inline RulesetHandler::RulesetHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Configuration
