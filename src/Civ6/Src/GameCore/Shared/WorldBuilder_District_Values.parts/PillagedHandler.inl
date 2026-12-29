#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_District_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::District {

// Linux XP2 RVA 0x2d5a640
inline PillagedHandler::PillagedHandler(ChangedObjects* pkChangedObjects) : DistrictValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::District
