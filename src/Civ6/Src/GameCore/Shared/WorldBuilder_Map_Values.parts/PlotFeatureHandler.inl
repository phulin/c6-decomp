#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d61520
inline PlotFeatureHandler::PlotFeatureHandler(ChangedObjects* pkChangedObjects) : PlotValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Map
