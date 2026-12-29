#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d5a620
inline PopulationHandler::PopulationHandler(ChangedObjects* pkChangedObjects) : CityValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::City
