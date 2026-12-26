#pragma once

#include "GameCore/WorldBuilder/City/PopulationHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d5a620
inline PopulationHandler::PopulationHandler(ChangedObjects* pkChangedObjects) : CityValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::City
