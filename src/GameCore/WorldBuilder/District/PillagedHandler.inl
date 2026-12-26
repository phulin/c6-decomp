#pragma once

#include "GameCore/WorldBuilder/District/PillagedHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::District {

// Linux XP2 RVA 0x2d5a640
inline PillagedHandler::PillagedHandler(ChangedObjects* pkChangedObjects) : DistrictValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::District
