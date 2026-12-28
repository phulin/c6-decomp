#include "GameCore/WorldBuilder/Map/CommandEditRiver.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandEditRiver.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f4c0
const char * CommandEditRiver::GetName() const {
    return "Edit River";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fc50
bool CommandEditRiver::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f4d0
bool CommandEditRiver::CanRedo() const {
    return IsValidPlot();
}

} // namespace GameCore::WorldBuilder::Map
