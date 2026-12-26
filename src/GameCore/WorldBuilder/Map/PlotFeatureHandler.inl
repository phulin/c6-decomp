#pragma once

#include "GameCore/WorldBuilder/Map/PlotFeatureHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d61520
inline PlotFeatureHandler::PlotFeatureHandler(ChangedObjects* pkChangedObjects) : PlotValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Map
